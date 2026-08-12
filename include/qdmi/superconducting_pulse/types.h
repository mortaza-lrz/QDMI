/*
 * Copyright (c) 2024 - 2026 QDMI Maintainers
 * All rights reserved.
 *
 * Licensed under the Apache License v2.0 with LLVM Exceptions (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * https://llvm.org/LICENSE.txt
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS, WITHOUT
 * WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied. See the
 * License for the specific language governing permissions and limitations under
 * the License.
 *
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */

/// @file
/// Defines types used across the @ref superconducting_pulse_interface
/// "superconducting pulse interface".

#pragma once

#ifdef __cplusplus
extern "C" {
#endif

// NOLINTBEGIN(modernize-use-using)

/// The function table of the @ref superconducting_pulse_interface
/// "superconducting pulse interface".
///
/// A struct with function pointers to the functions of the @ref
/// superconducting_pulse_interface "superconducting pulse interface". Each
/// device implementing the superconducting pulse interface defines the actual
/// implementation of the struct. A device may implement the @ref
/// superconducting_interface "superconducting interface" without
/// implementing this interface; pulse-level control is optional.
///
/// @note The struct is defined in the @ref superconducting_pulse/functions.h
/// header.
typedef struct QDMI_SCPulse_Interface_impl_d QDMI_SCPulse_Interface;

// NOLINTEND(modernize-use-using)

#ifdef __cplusplus
} // extern "C"
#endif
