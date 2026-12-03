/*
 * Copyright (C) 2009 The Android Open Source Project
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

#ifndef LOCAL_ARRAY_H_included
#define LOCAL_ARRAY_H_included

#include <cstddef>
#include <new>

/**
 * A fixed-size array with a size hint. That number of bytes will be allocated
 * on the stack, and used if possible, but if more bytes are requested at
 * construction time, a buffer will be allocated on the heap (and deallocated
 * by the destructor).
 */
template <size_t STACK_BYTE_COUNT>
class LocalArray {
public:
    explicit LocalArray(size_t desiredByteCount) : mSize(desiredByteCount) {
        if (desiredByteCount > STACK_BYTE_COUNT) {
            mPtr = new char[mSize];
        } else {
            mPtr = mOnStackBuffer;
        }
    }

    ~LocalArray() {
        if (mPtr != mOnStackBuffer) {
            delete[] mPtr;
        }
    }

    [[nodiscard]] constexpr size_t size() const noexcept { return mSize; }
    [[nodiscard]] constexpr bool empty() const noexcept { return mSize == 0; }
    [[nodiscard]] constexpr char* data() noexcept { return mPtr; }
    [[nodiscard]] constexpr const char* data() const noexcept { return mPtr; }

    [[nodiscard]] char& operator[](size_t n) noexcept { return mPtr[n]; }
    [[nodiscard]] const char& operator[](size_t n) const noexcept { return mPtr[n]; }

    LocalArray(const LocalArray&) = delete;
    LocalArray& operator=(const LocalArray&) = delete;
    LocalArray(LocalArray&&) = delete;
    LocalArray& operator=(LocalArray&&) = delete;

private:
    char mOnStackBuffer[STACK_BYTE_COUNT]{};
    char* mPtr = nullptr;
    size_t mSize = 0;
};

#endif  // LOCAL_ARRAY_H_included
