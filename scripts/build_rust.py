#!/usr/bin/env python3
"""Helper invoked by Meson custom_target to build rust/libcore_rust.a via Cargo."""

import argparse
import os
import shutil
import subprocess
import sys


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--cargo", required=True)
    parser.add_argument("--manifest", required=True)
    parser.add_argument("--target-dir", required=True)
    parser.add_argument("--output", required=True)
    parser.add_argument("--stamp", default="")
    parser.add_argument("--rust-target", default="")
    args = parser.parse_args()

    cmd = [
        args.cargo,
        "build",
        "--release",
        "--offline",
        "--manifest-path",
        args.manifest,
        "--target-dir",
        args.target_dir,
    ]
    if args.rust_target:
        cmd.extend(["--target", args.rust_target])

    res = subprocess.run(cmd, check=False)
    if res.returncode != 0:
        return res.returncode

    if args.rust_target:
        built = os.path.join(args.target_dir, args.rust_target, "release", "liblibcore_rust.a")
    else:
        built = os.path.join(args.target_dir, "release", "liblibcore_rust.a")

    if not os.path.isfile(built):
        sys.stderr.write(f"Expected Rust staticlib not found: {built}\n")
        return 1

    os.makedirs(os.path.dirname(os.path.abspath(args.output)), exist_ok=True)
    shutil.copy2(built, args.output)

    if args.stamp:
        with open(args.stamp, "w", encoding="utf-8") as fh:
            fh.write("/* Auto-generated stamp for libcore_rust.a build ordering */\n")

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
