#!/usr/bin/env python3
"""Meson helper replacing JavaLibrary.mk and Docs.mk using modern JDK tools."""

import argparse
import os
import shutil
import subprocess
import sys
import zipfile
from pathlib import Path


def collect_java_files(source_root: Path, rel_dirs: list[str]) -> list[Path]:
    files: list[Path] = []
    for rel in rel_dirs:
        d = source_root / rel
        if d.is_dir():
            for p in sorted(d.rglob("*.java")):
                if not p.name.startswith("."):
                    files.append(p)
    return files


def collect_doc_files(source_root: Path) -> list[Path]:
    files: list[Path] = []
    dalvik_sys = source_root / "dalvik/src/main/java/dalvik/system"
    if dalvik_sys.is_dir():
        for p in sorted(dalvik_sys.glob("*.java")):
            if not p.name.startswith("."):
                files.append(p)
    doc_dirs = [
        "dalvik/src/main/java/dalvik/annotation",
        "dalvik/src/main/java/dalvik/bytecode",
        "json/src/main/java",
        "libdvm/src/main/java/dalvik",
        "libdvm/src/main/java/java",
        "luni/src/main/java/java",
        "luni/src/main/java/javax",
        "luni/src/main/java/org/xml/sax",
        "luni/src/main/java/org/w3c",
        "xml/src/main/java/org/xmlpull/v1",
    ]
    files.extend(collect_java_files(source_root, doc_dirs))
    return files


def write_depfile(depfile: str | None, target: str, deps: list[Path]) -> None:
    if not depfile:
        return
    Path(depfile).parent.mkdir(parents=True, exist_ok=True)
    escaped_target = target.replace(" ", "\\ ")
    escaped_deps = " \\\n  ".join(str(p).replace(" ", "\\ ") for p in deps)
    with open(depfile, "w", encoding="utf-8") as fh:
        fh.write(f"{escaped_target}: {escaped_deps}\n")


def cmd_compile(args: argparse.Namespace) -> int:
    source_root = Path(args.source_root)
    classes_dir = Path(args.classes_dir)
    if classes_dir.exists():
        shutil.rmtree(classes_dir)
    classes_dir.mkdir(parents=True, exist_ok=True)

    java_files = collect_java_files(source_root, args.src_dir)
    if not java_files:
        sys.stderr.write(f"No Java sources found in {args.src_dir}\n")
        return 1

    work_dir = classes_dir.parent
    args_file = work_dir / f"{Path(args.output).stem}.javac.args"
    args_file.write_text("\n".join(str(p) for p in java_files), encoding="utf-8")

    cmd = [args.javac, "-Xlint:none", "-encoding", "UTF-8"]
    if args.release:
        cmd.extend(["--release", args.release])

    if args.mode == "core":
        patch_paths = [
            str(source_root / d) for d in args.src_dir if (source_root / d).is_dir()
        ]
        cmd.extend(["--limit-modules", "java.base"])
        cmd.extend(["--patch-module", f"java.base={os.pathsep.join(patch_paths)}"])
    elif args.patch_core_dir:
        core_classes = Path(args.patch_core_dir)
        cmd.extend(["--limit-modules", "java.base"])
        cmd.extend(["--patch-module", f"java.base={core_classes}"])
        if args.exports_file and Path(args.exports_file).is_file():
            for pkg in Path(args.exports_file).read_text(encoding="utf-8").splitlines():
                pkg = pkg.strip()
                if pkg:
                    cmd.extend(["--add-exports", f"java.base/{pkg}=ALL-UNNAMED"])

    if args.classpath:
        cp_entries = [p for p in args.classpath if p]
        if cp_entries:
            cmd.extend(["-classpath", os.pathsep.join(cp_entries)])

    cmd.extend(["-d", str(classes_dir), f"@{args_file}"])

    res = subprocess.run(cmd, check=False)
    if res.returncode != 0:
        return res.returncode

    # Write package list for downstream --add-exports if building patched java.base
    if args.exports_file and args.mode == "core":
        pkgs = sorted(
            {
                ".".join(cf.parent.relative_to(classes_dir).parts)
                for cf in classes_dir.rglob("*.class")
                if cf.parent.relative_to(classes_dir).parts
            }
        )
        Path(args.exports_file).write_text("\n".join(pkgs) + "\n", encoding="utf-8")

    # Copy non-.java resources (equivalent to LOCAL_JAVA_RESOURCE_DIRS)
    copied_resources: list[Path] = []
    for rel in args.resource_dir:
        res_dir = source_root / rel
        if not res_dir.is_dir():
            continue
        for item in res_dir.rglob("*"):
            if item.is_file() and item.suffix != ".java":
                target = classes_dir / item.relative_to(res_dir)
                target.parent.mkdir(parents=True, exist_ok=True)
                shutil.copy2(item, target)
                copied_resources.append(item)

    # Equivalent to JavaLibrary.mk lines 174-182: generated test#.properties
    if args.gen_hash_prop:
        prop_file = classes_dir / "org/apache/harmony/luni/tests/java/lang/test#.properties"
        prop_file.parent.mkdir(parents=True, exist_ok=True)
        prop_file.write_text("Hello, world!\n", encoding="utf-8")

    out_jar = Path(args.output)
    out_jar.parent.mkdir(parents=True, exist_ok=True)
    jar_res = subprocess.run(
        [args.jar, "--create", "--file", str(out_jar), "-C", str(classes_dir), "."],
        check=False,
    )
    if jar_res.returncode != 0:
        return jar_res.returncode

    if args.stamp:
        Path(args.stamp).write_text("ok\n", encoding="utf-8")

    write_depfile(args.depfile, args.output, java_files + copied_resources)
    return 0


def cmd_docs(args: argparse.Namespace) -> int:
    source_root = Path(args.source_root)
    doc_files = collect_doc_files(source_root)
    out_dir = Path(args.output_dir)
    if out_dir.exists():
        shutil.rmtree(out_dir)
    out_dir.mkdir(parents=True, exist_ok=True)

    patch_dirs = [
        "dalvik/src/main/java",
        "dex/src/main/java",
        "json/src/main/java",
        "luni/src/main/java",
        "xml/src/main/java",
        "libdvm/src/main/java",
    ]
    patch = os.pathsep.join(str(source_root / d) for d in patch_dirs if (source_root / d).is_dir())
    args_file = out_dir.parent / "libcore_docs.javadoc.args"
    args_file.write_text("\n".join(str(p) for p in doc_files), encoding="utf-8")

    cmd = [
        args.javadoc,
        "--limit-modules",
        "java.base",
        "--patch-module",
        f"java.base={patch}",
        "-encoding",
        "UTF-8",
        "-tag",
        "hide:a:Hidden:",
        "-Xdoclint:none",
        "-quiet",
        "-d",
        str(out_dir),
        f"@{args_file}",
    ]
    res = subprocess.run(cmd, check=False)
    if res.returncode != 0:
        return res.returncode

    Path(args.stamp).write_text("ok\n", encoding="utf-8")
    write_depfile(args.depfile, args.stamp, doc_files)
    return 0


def cmd_verify(args: argparse.Namespace) -> int:
    checks = {
        args.dex_jar: ["com/android/dex/Dex.class"],
        args.core_jar: [
            "java/lang/Object.class",
            "java/util/EnumMap.class",
            "org/apache/harmony/luni/tests/java/lang/test#.properties",
        ],
        args.conscrypt_jar: [
            "org/conscrypt/NativeCrypto.class",
            "org/conscrypt/OpenSSLContextImpl.class",
        ],
    }
    for jar_path, required_entries in checks.items():
        if not jar_path:
            continue
        p = Path(jar_path)
        if not p.is_file():
            sys.stderr.write(f"Missing jar archive: {jar_path}\n")
            return 1
        with zipfile.ZipFile(p, "r") as zf:
            names = set(zf.namelist())
            for req in required_entries:
                if req not in names:
                    sys.stderr.write(f"Missing entry '{req}' in {jar_path}\n")
                    return 1
        print(f"Verified {p.name}: {len(names)} entries OK")
    return 0


def main() -> int:
    parser = argparse.ArgumentParser()
    sub = parser.add_subparsers(dest="subcmd", required=True)

    p_compile = sub.add_parser("compile")
    p_compile.add_argument("--javac", required=True)
    p_compile.add_argument("--jar", required=True)
    p_compile.add_argument("--source-root", required=True)
    p_compile.add_argument("--mode", choices=["dex", "core", "lib"], required=True)
    p_compile.add_argument("--src-dir", nargs="+", required=True)
    p_compile.add_argument("--resource-dir", nargs="*", default=[])
    p_compile.add_argument("--classpath", nargs="*", default=[])
    p_compile.add_argument("--patch-core-dir", default="")
    p_compile.add_argument("--exports-file", default="")
    p_compile.add_argument("--classes-dir", required=True)
    p_compile.add_argument("--output", required=True)
    p_compile.add_argument("--stamp", default="")
    p_compile.add_argument("--depfile", default="")
    p_compile.add_argument("--release", default="")
    p_compile.add_argument("--gen-hash-prop", action="store_true")

    p_docs = sub.add_parser("docs")
    p_docs.add_argument("--javadoc", required=True)
    p_docs.add_argument("--source-root", required=True)
    p_docs.add_argument("--output-dir", required=True)
    p_docs.add_argument("--stamp", required=True)
    p_docs.add_argument("--depfile", default="")

    p_verify = sub.add_parser("verify")
    p_verify.add_argument("--dex-jar", default="")
    p_verify.add_argument("--core-jar", default="")
    p_verify.add_argument("--conscrypt-jar", default="")

    args = parser.parse_args()
    if args.subcmd == "compile":
        return cmd_compile(args)
    if args.subcmd == "docs":
        return cmd_docs(args)
    if args.subcmd == "verify":
        return cmd_verify(args)
    return 1


if __name__ == "__main__":
    raise SystemExit(main())
