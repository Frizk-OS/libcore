/*
 * Copyright (C) 2026 The Android Open Source Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef LIBCORE_CXX23_HPP_INCLUDED
#define LIBCORE_CXX23_HPP_INCLUDED

#include <stddef.h>
#include <stdint.h>
#include <string.h>

namespace libcore {

template <class To, class From>
[[nodiscard]] inline To bit_cast_copy(const From& src) noexcept {
    static_assert(sizeof(To) == sizeof(From), "bit_cast_copy size mismatch");
    To dst{};
    memcpy(&dst, &src, sizeof(To));
    return dst;
}

[[nodiscard]] constexpr uint16_t bswap16(uint16_t v) noexcept {
    return __builtin_bswap16(v);
}

[[nodiscard]] constexpr uint32_t bswap32(uint32_t v) noexcept {
    return __builtin_bswap32(v);
}

[[nodiscard]] constexpr uint64_t bswap64(uint64_t v) noexcept {
    return __builtin_bswap64(v);
}

template <class Fn>
class ScopeExit {
public:
    explicit ScopeExit(Fn&& fn) noexcept : mFn(static_cast<Fn&&>(fn)), mActive(true) {}
    ~ScopeExit() noexcept {
        if (mActive) {
            mFn();
        }
    }
    void release() noexcept { mActive = false; }

    ScopeExit(const ScopeExit&) = delete;
    ScopeExit& operator=(const ScopeExit&) = delete;
    ScopeExit(ScopeExit&&) = delete;
    ScopeExit& operator=(ScopeExit&&) = delete;

private:
    Fn mFn;
    bool mActive;
};

template <class Fn>
[[nodiscard]] inline ScopeExit<Fn> make_scope_exit(Fn&& fn) noexcept {
    return ScopeExit<Fn>(static_cast<Fn&&>(fn));
}

}  // namespace libcore

#endif  // LIBCORE_CXX23_HPP_INCLUDED
