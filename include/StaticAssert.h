/*
 * Copyright (C) 2010 The Android Open Source Project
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

#ifndef STATIC_ASSERT_H_included
#define STATIC_ASSERT_H_included

/* C23 / C++23 static_assert wrapper preserving legacy STATIC_ASSERT(exp, id) call sites. */
#define STATIC_ASSERT(exp, msg) static_assert((exp), #msg)

#endif  // STATIC_ASSERT_H_included
