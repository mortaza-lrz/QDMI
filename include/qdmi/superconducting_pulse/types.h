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

// Forward-declare opaque handles to prevent exposing internal structs

/// A handle for a pulse parameter.
///
/// An opaque pointer to an implementation of the QDMI pulse parameter
/// concept. A pulse parameter is a named, ranged pulse-control quantity a
/// device exposes by name, for example, a proprietary calibration knob.
/// Quantities that most superconducting QPUs share (sample duration,
/// PI-pulse duration, amplitude range, carrier frequency) are additionally
/// exposed as their own typed query functions (see, for example, @ref
/// QDMI_session_query_sc_qubit_pulse_sample_duration) so that a client does
/// not have to resolve a name string to use them. Each implementation of the
/// @ref superconducting_pulse_interface
/// "superconducting pulse interface" defines the actual implementation of
/// the concept.
typedef struct QDMI_SCPulseParameter_impl_d *QDMI_SCPulseParameter;

/// A handle for a pulse implementation.
///
/// An opaque pointer to an implementation of the QDMI pulse implementation
/// concept. A pulse implementation is one of possibly several named,
/// alternative pulse-level realizations a device offers for an operation on a
/// given tuple of qubits, for example, differently shaped pulses that all
/// realize the same gate. It is queried via @ref
/// QDMI_session_query_sc_operation_pulse_implementations and resolved to its
/// device-defined name via @ref
/// QDMI_session_query_sc_pulse_implementation_name; the name can then be
/// passed to @ref QDMI_session_query_sc_operation_pulse_program to obtain
/// that specific implementation's OpenPulse program instead of the device's
/// default one. Each implementation of the @ref superconducting_pulse_interface
/// "superconducting pulse interface" defines the actual implementation of the
/// concept.
typedef struct QDMI_SCPulseImplementation_impl_d *QDMI_SCPulseImplementation;

/// A handle for a pulse channel.
///
/// An opaque pointer to an implementation of the QDMI pulse channel concept.
/// A pulse channel is a physical channel a pulse can be targeted at, for
/// example, a qubit's drive or readout line, corresponding to a `port` in an
/// OpenPulse program. This is only meaningful for QPUs whose pulse
/// granularity includes @ref QDMI_SC_PULSE_GRANULARITY_CHANNEL; see @ref
/// QDMI_session_query_sc_pulse_granularity. Each implementation of the @ref
/// superconducting_pulse_interface "superconducting pulse interface" defines
/// the actual implementation of the concept.
typedef struct QDMI_SCPulseChannel_impl_d *QDMI_SCPulseChannel;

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
