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
/// Defines common constants and enums as part of the @ref
/// superconducting_pulse_interface "superconducting pulse interface".

#ifndef QDMI_SUPERCONDUCTING_PULSE_CONSTANTS_H
#define QDMI_SUPERCONDUCTING_PULSE_CONSTANTS_H

#ifdef __cplusplus
extern "C" {
#endif

// The following clang-tidy warnings cannot be addressed because this header is
// used from both C and C++ code.
// NOLINTBEGIN(cppcoreguidelines-use-enum-class, performance-enum-size,
// modernize-use-using)

/**
 * @brief Enum of the granularities at which a QPU may expose pulse-level
 * control.
 * @details A QPU implementing the @ref superconducting_pulse_interface
 * "superconducting pulse interface" supports pulse-level control by
 * definition; this enum only distinguishes at which granularity pulses can be
 * targeted. The two granularities are not mutually exclusive.
 */
typedef enum QDMI_SC_PULSE_GRANULARITY_T {
  /// Pulses can be targeted at the granularity of a site (for example, a
  /// qubit).
  QDMI_SC_PULSE_GRANULARITY_SITE = 0,
  /// Pulses can be targeted at the granularity of an individual channel (for
  /// example, a drive or readout channel), a finer-grained abstraction than
  /// a site.
  QDMI_SC_PULSE_GRANULARITY_CHANNEL = 1,
  /// Pulses can be targeted at both the site and the channel granularity.
  QDMI_SC_PULSE_GRANULARITY_SITEANDCHANNEL = 2,
} QDMI_SC_Pulse_Granularity;

/**
 * @brief Enum of the kinds of pulse channel a @ref QDMI_SCPulseChannel can
 * be.
 * @details Corresponds to the kinds of `port` an OpenPulse program can
 * reference, for example, a channel used to drive a qubit or to read out
 * its state.
 */
typedef enum QDMI_SC_PULSE_CHANNEL_TYPE_T {
  /// A channel used to drive a qubit, for example, to apply single- or
  /// two-qubit gates.
  QDMI_SC_PULSE_CHANNEL_TYPE_DRIVE = 0,
  /// A channel used to read out a qubit's state.
  QDMI_SC_PULSE_CHANNEL_TYPE_READOUT = 1,
  /// The channel serves a purpose not covered by the other values of this
  /// enum.
  QDMI_SC_PULSE_CHANNEL_TYPE_CUSTOM = 2,
} QDMI_SC_Pulse_Channel_Type;

// NOLINTEND(cppcoreguidelines-use-enum-class, performance-enum-size,
// modernize-use-using)

#ifdef __cplusplus
} // extern "C"
#endif

#endif // QDMI_SUPERCONDUCTING_PULSE_CONSTANTS_H
