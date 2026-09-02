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
/// Defines the @ref superconducting_pulse_interface "superconducting pulse
/// interface".

#pragma once

#include "qdmi/core.h"
#include "qdmi/superconducting.h"
#include "qdmi/superconducting_pulse/constants.h"
#include "qdmi/superconducting_pulse/types.h"

#ifdef __cplusplus
#include <cstddef>
#include <cstdint>
#else
#include <stddef.h>
#include <stdint.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

// NOLINTBEGIN(modernize-use-using)

/// @defgroup superconducting_pulse_interface QDMI Superconducting Pulse
/// Interface
///
/// Describes the functions to be implemented by a superconducting QPU that
/// exposes pulse-level control. This is an optional extension of the @ref
/// superconducting_interface "superconducting interface": a device may
/// implement one without the other.
///
/// A client discovers whether a device supports pulse-level control at all by
/// querying whether it implements this module (see @ref
/// QDMI_context_query_module_by_id); there is no separate "unsupported" value
/// in this interface.
/// @{

/// @defgroup superconducting_pulse_session_interface QDMI Superconducting
/// Pulse Session Interface
///
/// The superconducting pulse session interface adds functions to the session
/// type for querying superconducting-pulse-specific properties.
///
/// @{

/// Query the granularity at which a QPU supports pulse-level control.
///
/// @param[in] session is the session used for the query. Must not be @c NULL.
/// @param[out] value is a pointer to the memory location where the value of
/// the property will be stored. Must not be @c NULL.
///
/// @returns @ref QDMI_SUCCESS if the granularity was successfully retrieved.
/// @returns @ref QDMI_ERROR_INVALIDARGUMENT if @p session or @p value is @c
/// NULL.
/// @returns @ref QDMI_ERROR_BADSTATE if the arguments are valid, and the
/// property cannot be queried in the current state of the session, for
/// example, because the session is not initialized with @ref
/// QDMI_session_initialize.
/// @returns @ref QDMI_ERROR_FATAL if an unexpected error occurred.
typedef int
QDMI_session_query_sc_pulse_granularity(QDMI_Session session,
                                        QDMI_SC_Pulse_Granularity *value);

/// Query a pulse parameter's name.
///
/// The name identifies the parameter, for example, when referenced from an
/// OpenPulse program. This name is a device-defined string rather than a
/// fixed QDMI identifier; see @ref QDMI_SCPulseParameter.
///
/// @param[in] session is the session used for the query. Must not be @c NULL.
/// @param[in] parameter is the pulse parameter to query. Must not be @c NULL.
/// @param[in] size is the number of `char`s that fit into @p value. Must be
/// greater than or equal to the number of `char`s required for the
/// parameter's name, except when @p value is @c NULL, in which case it is
/// ignored.
/// @param[out] value is a pointer to the memory location where the
/// parameter's name will be stored. If this is @c NULL, it is ignored.
/// @param[out] size_ret is the actual number of `char`s of the name being
/// queried, including the terminating null character `'\0'`. If this is @c
/// NULL, it is ignored.
///
/// @returns @ref QDMI_SUCCESS if, when the @p value is not @c NULL or @p
/// size_ret is not @c NULL, the parameter's name or the number of `char`s,
/// respectively, was retrieved successfully.
/// @returns @ref QDMI_ERROR_INVALIDARGUMENT if
/// - @p session or @p parameter is @c NULL, or
/// - @p value is not @c NULL and @p size is less than the number of `char`s
///   required for the parameter's name.
/// @returns @ref QDMI_ERROR_NOTSUPPORTED if the arguments are valid and the
/// QPU does not support querying the parameter's name.
/// @returns @ref QDMI_ERROR_BADSTATE if the arguments are valid and pulse
/// parameters can be queried, but the name cannot be queried in the current
/// state of the session, for example, because the session is not
/// initialized.
/// @returns @ref QDMI_ERROR_FATAL if an unexpected error occurred.
typedef int QDMI_session_query_sc_pulse_parameter_name(
    QDMI_Session session, QDMI_SCPulseParameter parameter, size_t size,
    char *value, size_t *size_ret);

/// Query the minimum value a pulse parameter can take.
///
/// @param[in] session is the session used for the query. Must not be @c NULL.
/// @param[in] parameter is the pulse parameter to query. Must not be @c NULL.
/// @param[out] value is a pointer to the memory location where the minimum
/// value will be stored. Must not be @c NULL.
///
/// @returns @ref QDMI_SUCCESS if the minimum value was successfully
/// retrieved.
/// @returns @ref QDMI_ERROR_INVALIDARGUMENT if @p session, @p parameter, or
/// @p value is @c NULL.
/// @returns @ref QDMI_ERROR_NOTSUPPORTED if the arguments are valid and the
/// QPU does not support querying the parameter's minimum value, for example,
/// because the parameter is unbounded from below.
/// @returns @ref QDMI_ERROR_BADSTATE if the arguments are valid and pulse
/// parameters can be queried, but the minimum value cannot be queried in the
/// current state of the session, for example, because the session is not
/// initialized.
/// @returns @ref QDMI_ERROR_FATAL if an unexpected error occurred.
typedef int QDMI_session_query_sc_pulse_parameter_range_min(
    QDMI_Session session, QDMI_SCPulseParameter parameter, double *value);

/// Query the maximum value a pulse parameter can take.
///
/// @param[in] session is the session used for the query. Must not be @c NULL.
/// @param[in] parameter is the pulse parameter to query. Must not be @c NULL.
/// @param[out] value is a pointer to the memory location where the maximum
/// value will be stored. Must not be @c NULL.
///
/// @returns @ref QDMI_SUCCESS if the maximum value was successfully
/// retrieved.
/// @returns @ref QDMI_ERROR_INVALIDARGUMENT if @p session, @p parameter, or
/// @p value is @c NULL.
/// @returns @ref QDMI_ERROR_NOTSUPPORTED if the arguments are valid and the
/// QPU does not support querying the parameter's maximum value, for example,
/// because the parameter is unbounded from above.
/// @returns @ref QDMI_ERROR_BADSTATE if the arguments are valid and pulse
/// parameters can be queried, but the maximum value cannot be queried in the
/// current state of the session, for example, because the session is not
/// initialized.
/// @returns @ref QDMI_ERROR_FATAL if an unexpected error occurred.
typedef int QDMI_session_query_sc_pulse_parameter_range_max(
    QDMI_Session session, QDMI_SCPulseParameter parameter, double *value);

/// Query a site's pulse sample duration.
///
/// The sample duration is the length of a single sample, the unit of time in
/// which an OpenPulse program targeting this site is quantized. It is
/// returned in units of the scale factor returned by @ref
/// QDMI_session_query_sc_duration_scale_factor, the same convention used for
/// @ref QDMI_session_query_sc_operation_duration.
///
/// @param[in] session is the session used for the query. Must not be @c NULL.
/// @param[in] qubit is the site to query. Must not be @c NULL.
/// @param[out] value is a pointer to the memory location where the sample
/// duration will be stored. Must not be @c NULL.
///
/// @returns @ref QDMI_SUCCESS if the sample duration was successfully
/// retrieved.
/// @returns @ref QDMI_ERROR_INVALIDARGUMENT if @p session, @p qubit, or @p
/// value is @c NULL.
/// @returns @ref QDMI_ERROR_NOTSUPPORTED if the arguments are valid and the
/// QPU does not support querying the site's sample duration.
/// @returns @ref QDMI_ERROR_BADSTATE if the arguments are valid and the
/// sample duration can be queried, but not in the current state of the
/// session, for example, because the session is not initialized.
/// @returns @ref QDMI_ERROR_FATAL if an unexpected error occurred.
typedef int QDMI_session_query_sc_qubit_pulse_sample_duration(
    QDMI_Session session, QDMI_SCQubit qubit, uint64_t *value);

/// Query a site's PI-pulse duration.
///
/// The PI-pulse duration is a calibration-derived reference value tied to the
/// site's Rabi frequency (the time it takes to fully invert the qubit's
/// state). It is returned in units of the scale factor returned by @ref
/// QDMI_session_query_sc_duration_scale_factor, the same convention used for
/// @ref QDMI_session_query_sc_operation_duration.
///
/// @param[in] session is the session used for the query. Must not be @c NULL.
/// @param[in] qubit is the site to query. Must not be @c NULL.
/// @param[out] value is a pointer to the memory location where the PI-pulse
/// duration will be stored. Must not be @c NULL.
///
/// @returns @ref QDMI_SUCCESS if the PI-pulse duration was successfully
/// retrieved.
/// @returns @ref QDMI_ERROR_INVALIDARGUMENT if @p session, @p qubit, or @p
/// value is @c NULL.
/// @returns @ref QDMI_ERROR_NOTSUPPORTED if the arguments are valid and the
/// QPU does not support querying the site's PI-pulse duration.
/// @returns @ref QDMI_ERROR_BADSTATE if the arguments are valid and the
/// PI-pulse duration can be queried, but not in the current state of the
/// session, for example, because the session is not initialized.
/// @returns @ref QDMI_ERROR_FATAL if an unexpected error occurred.
typedef int QDMI_session_query_sc_qubit_pulse_pi_duration(QDMI_Session session,
                                                          QDMI_SCQubit qubit,
                                                          uint64_t *value);

/// Query the minimum amplitude a pulse targeting a site may use.
///
/// @param[in] session is the session used for the query. Must not be @c NULL.
/// @param[in] qubit is the site to query. Must not be @c NULL.
/// @param[out] value is a pointer to the memory location where the minimum
/// amplitude will be stored. Must not be @c NULL.
///
/// @returns @ref QDMI_SUCCESS if the minimum amplitude was successfully
/// retrieved.
/// @returns @ref QDMI_ERROR_INVALIDARGUMENT if @p session, @p qubit, or @p
/// value is @c NULL.
/// @returns @ref QDMI_ERROR_NOTSUPPORTED if the arguments are valid and the
/// QPU does not support querying the site's minimum pulse amplitude.
/// @returns @ref QDMI_ERROR_BADSTATE if the arguments are valid and the
/// minimum amplitude can be queried, but not in the current state of the
/// session, for example, because the session is not initialized.
/// @returns @ref QDMI_ERROR_FATAL if an unexpected error occurred.
typedef int QDMI_session_query_sc_qubit_pulse_amplitude_range_min(
    QDMI_Session session, QDMI_SCQubit qubit, double *value);

/// Query the maximum amplitude a pulse targeting a site may use.
///
/// @param[in] session is the session used for the query. Must not be @c NULL.
/// @param[in] qubit is the site to query. Must not be @c NULL.
/// @param[out] value is a pointer to the memory location where the maximum
/// amplitude will be stored. Must not be @c NULL.
///
/// @returns @ref QDMI_SUCCESS if the maximum amplitude was successfully
/// retrieved.
/// @returns @ref QDMI_ERROR_INVALIDARGUMENT if @p session, @p qubit, or @p
/// value is @c NULL.
/// @returns @ref QDMI_ERROR_NOTSUPPORTED if the arguments are valid and the
/// QPU does not support querying the site's maximum pulse amplitude.
/// @returns @ref QDMI_ERROR_BADSTATE if the arguments are valid and the
/// maximum amplitude can be queried, but not in the current state of the
/// session, for example, because the session is not initialized.
/// @returns @ref QDMI_ERROR_FATAL if an unexpected error occurred.
typedef int QDMI_session_query_sc_qubit_pulse_amplitude_range_max(
    QDMI_Session session, QDMI_SCQubit qubit, double *value);

/// Query a site's carrier frequency, in Hertz.
///
/// The carrier frequency is the qubit's transition frequency; a pulse's
/// envelope must be modulated with this frequency to address the intended
/// qubit.
///
/// @param[in] session is the session used for the query. Must not be @c NULL.
/// @param[in] qubit is the site to query. Must not be @c NULL.
/// @param[out] value is a pointer to the memory location where the carrier
/// frequency will be stored. Must not be @c NULL.
///
/// @returns @ref QDMI_SUCCESS if the carrier frequency was successfully
/// retrieved.
/// @returns @ref QDMI_ERROR_INVALIDARGUMENT if @p session, @p qubit, or @p
/// value is @c NULL.
/// @returns @ref QDMI_ERROR_NOTSUPPORTED if the arguments are valid and the
/// QPU does not support querying the site's carrier frequency.
/// @returns @ref QDMI_ERROR_BADSTATE if the arguments are valid and the
/// carrier frequency can be queried, but not in the current state of the
/// session, for example, because the session is not initialized.
/// @returns @ref QDMI_ERROR_FATAL if an unexpected error occurred.
typedef int QDMI_session_query_sc_qubit_pulse_carrier_frequency(
    QDMI_Session session, QDMI_SCQubit qubit, double *value);

/// Query the pulse parameters available at a given site.
///
/// The returned @ref QDMI_SCPulseParameter "parameters" enumerate whatever
/// pulse-control quantities the device wants to expose at this site by name,
/// typically quantities without a standard equivalent elsewhere in this
/// interface, since the common ones already have their own functions (@ref
/// QDMI_session_query_sc_qubit_pulse_sample_duration, @ref
/// QDMI_session_query_sc_qubit_pulse_pi_duration, @ref
/// QDMI_session_query_sc_qubit_pulse_amplitude_range_min, @ref
/// QDMI_session_query_sc_qubit_pulse_amplitude_range_max, @ref
/// QDMI_session_query_sc_qubit_pulse_carrier_frequency) and do not need to be
/// looked up by name here as well. Each returned handle can be queried
/// further via @ref QDMI_session_query_sc_pulse_parameter_name, @ref
/// QDMI_session_query_sc_pulse_parameter_range_min, and @ref
/// QDMI_session_query_sc_pulse_parameter_range_max.
///
/// @param[in] session is the session used for the query. Must not be @c NULL.
/// @param[in] qubit is the site to query. Must not be @c NULL.
/// @param[in] size is the number of elements of type @ref
/// QDMI_SCPulseParameter that the parameter @p values points to. Must be
/// greater than or equal to the number of pulse parameters available at the
/// site, except when @p values is @c NULL, in which case it is ignored.
/// @param[out] values is a pointer to the memory location where the pulse
/// parameters will be stored. If this is @c NULL, it is ignored.
/// @param[out] size_ret is the actual number of elements of type @ref
/// QDMI_SCPulseParameter being queried. If this is @c NULL, it is ignored.
///
/// @returns @ref QDMI_SUCCESS if, when the @p values is not @c NULL, the
/// pulse parameters were retrieved successfully.
/// @returns @ref QDMI_ERROR_INVALIDARGUMENT if
/// - @p session or @p qubit is @c NULL, or
/// - @p values is not @c NULL and @p size is less than the number of pulse
///   parameters available at the site.
/// @returns @ref QDMI_ERROR_NOTSUPPORTED if the arguments are valid and the
/// QPU does not expose any additional pulse parameters at this site.
/// @returns @ref QDMI_ERROR_BADSTATE if the arguments are valid and querying
/// pulse parameters is supported, but they cannot be queried in the current
/// state of the session, for example, because the session is not
/// initialized.
/// @returns @ref QDMI_ERROR_FATAL if an unexpected error occurred.
typedef int QDMI_session_query_sc_qubit_pulse_parameters(
    QDMI_Session session, QDMI_SCQubit qubit, size_t size,
    QDMI_SCPulseParameter *values, size_t *size_ret);

/// Query the pulse implementations available for an operation.
///
/// A QPU may offer more than one named, alternative pulse-level realization
/// for the same operation on the same tuple of qubits, for example,
/// differently shaped pulses that all realize the same gate. Each returned
/// @ref QDMI_SCPulseImplementation "implementation" can be resolved to its
/// device-defined name via @ref
/// QDMI_session_query_sc_pulse_implementation_name and passed to @ref
/// QDMI_session_query_sc_operation_pulse_program to obtain that specific
/// implementation's OpenPulse program.
///
/// @param[in] session is the session used for the query. Must not be @c NULL.
/// @param[in] operation is the operation to query. Must not be @c NULL.
/// @param[in] qubits is a pointer to an array of @ref QDMI_SCQubit "qubits"
/// that the operation is applied to. The qubits must match one of the tuples
/// returned by @ref QDMI_session_query_sc_operation_qubits for the
/// operation.
/// @param[in] size is the number of elements of type @ref
/// QDMI_SCPulseImplementation that the parameter @p values points to. Must be
/// greater than or equal to the number of pulse implementations available for
/// the operation, except when @p values is @c NULL, in which case it is
/// ignored.
/// @param[out] values is a pointer to the memory location where the pulse
/// implementations will be stored. If this is @c NULL, it is ignored.
/// @param[out] size_ret is the actual number of elements of type @ref
/// QDMI_SCPulseImplementation being queried. If this is @c NULL, it is
/// ignored.
///
/// @returns @ref QDMI_SUCCESS if, when the @p values is not @c NULL, the
/// pulse implementations were retrieved successfully.
/// @returns @ref QDMI_ERROR_INVALIDARGUMENT if
/// - @p session or @p operation is @c NULL,
/// - @p qubits does not match one of the tuples returned by @ref
///   QDMI_session_query_sc_operation_qubits for the operation, or
/// - @p values is not @c NULL and @p size is less than the number of pulse
///   implementations available for the operation.
/// @returns @ref QDMI_ERROR_NOTSUPPORTED if the arguments are valid and the
/// QPU does not offer more than one pulse implementation for this operation.
/// @returns @ref QDMI_ERROR_BADSTATE if the arguments are valid and pulse
/// implementations can be queried, but not in the current state of the
/// session, for example, because the session is not initialized.
/// @returns @ref QDMI_ERROR_FATAL if an unexpected error occurred.
typedef int QDMI_session_query_sc_operation_pulse_implementations(
    QDMI_Session session, QDMI_SCOperation operation,
    const QDMI_SCQubit *qubits, size_t size, QDMI_SCPulseImplementation *values,
    size_t *size_ret);

/// Query a pulse implementation's name.
///
/// The name identifies the implementation, as a device-defined string rather
/// than a fixed QDMI identifier; it is the value to pass as the
/// @p implementation argument of @ref
/// QDMI_session_query_sc_operation_pulse_program.
///
/// @param[in] session is the session used for the query. Must not be @c NULL.
/// @param[in] implementation is the pulse implementation to query. Must not
/// be @c NULL.
/// @param[in] size is the number of `char`s that fit into @p value. Must be
/// greater than or equal to the number of `char`s required for the
/// implementation's name, except when @p value is @c NULL, in which case it
/// is ignored.
/// @param[out] value is a pointer to the memory location where the
/// implementation's name will be stored. If this is @c NULL, it is ignored.
/// @param[out] size_ret is the actual number of `char`s of the name being
/// queried, including the terminating null character `'\0'`. If this is @c
/// NULL, it is ignored.
///
/// @returns @ref QDMI_SUCCESS if, when the @p value is not @c NULL or @p
/// size_ret is not @c NULL, the implementation's name or the number of
/// `char`s, respectively, was retrieved successfully.
/// @returns @ref QDMI_ERROR_INVALIDARGUMENT if
/// - @p session or @p implementation is @c NULL, or
/// - @p value is not @c NULL and @p size is less than the number of `char`s
///   required for the implementation's name.
/// @returns @ref QDMI_ERROR_BADSTATE if the arguments are valid and pulse
/// implementations can be queried, but the name cannot be queried in the
/// current state of the session, for example, because the session is not
/// initialized.
/// @returns @ref QDMI_ERROR_FATAL if an unexpected error occurred.
typedef int QDMI_session_query_sc_pulse_implementation_name(
    QDMI_Session session, QDMI_SCPulseImplementation implementation,
    size_t size, char *value, size_t *size_ret);

/// Query the pulse parameters associated with a specific pulse implementation.
///
/// Same role as @ref QDMI_session_query_sc_qubit_pulse_parameters, but scoped
/// to one specific @ref QDMI_SCPulseImplementation "implementation" of an
/// operation instead of a site: enumerates whatever pulse-control quantities
/// that implementation's waveform depends on.
///
/// @param[in] session is the session used for the query. Must not be @c NULL.
/// @param[in] implementation is the pulse implementation to query. Must not
/// be @c NULL.
/// @param[in] size is the number of elements of type @ref QDMI_SCPulseParameter
/// that fit into @p values. Must be greater than or equal to the number of
/// parameters required for the implementation, except when @p values is @c
/// NULL, in which case it is ignored.
/// @param[out] values is a pointer to the memory location where the pulse
/// parameters will be stored. If this is @c NULL, it is ignored.
/// @param[out] size_ret is the actual number of elements of type @ref
/// QDMI_SCPulseParameter in the pulse implementation being queried. If this is
/// @c NULL, it is ignored.
///
/// @returns @ref QDMI_SUCCESS if, when the @p values is not @c NULL, the
/// pulse parameters were retrieved successfully.
/// @returns @ref QDMI_ERROR_INVALIDARGUMENT if
/// - @p session or @p implementation is @c NULL, or
/// - @p values is not @c NULL and @p size is less than the number of pulse
///   parameters associated with the implementation.
/// @returns @ref QDMI_ERROR_NOTSUPPORTED if the arguments are valid and the
/// QPU does not expose any additional pulse parameters for this
/// implementation.
/// @returns @ref QDMI_ERROR_BADSTATE if the arguments are valid and querying
/// pulse parameters is supported, but they cannot be queried in the current
/// state of the session, for example, because the session is not
/// initialized.
/// @returns @ref QDMI_ERROR_FATAL if an unexpected error occurred.
typedef int QDMI_session_query_sc_pulse_implementation_parameters(
    QDMI_Session session, QDMI_SCPulseImplementation implementation,
    size_t size, QDMI_SCPulseParameter *values, size_t *size_ret);

/// Query an operation's pulse-level implementation, as an OpenPulse program.
///
/// This is the pulse-level realization of the operation on the given qubits
/// with the given parameter values, expressed directly as an OpenPulse
/// program, and is queried the same way as any other per-operation fact,
/// such as @ref QDMI_session_query_sc_operation_duration.
///
/// Not every operation has one. A QPU typically only calibrates pulses for
/// its native operations; anything else (for example, a composite gate that
/// a compiler decomposes into native operations before it ever reaches the
/// device) may have no pulse-level realization the device can report,
/// independent of whether the operation itself is otherwise fully supported.
///
/// @param[in] session is the session used for the query. Must not be @c NULL.
/// @param[in] operation is the operation to query. Must not be @c NULL.
/// @param[in] qubits is a pointer to an array of @ref QDMI_SCQubit "qubits"
/// that the operation is applied to. The qubits must match one of the tuples
/// returned by @ref QDMI_session_query_sc_operation_qubits for the
/// operation.
/// @param[in] implementation selects which of the operation's pulse
/// implementations to query. If this is @c NULL, the device's default
/// implementation is queried; otherwise, it must be one of the handles
/// returned by @ref QDMI_session_query_sc_operation_pulse_implementations for
/// the operation and qubits.
/// @param[in] params is a pointer to an array of parameter values for the
/// operation. The parameters must be in the same order as defined by the QPU
/// implementation for the operation.
/// @param[in] size is the number of `char`s that fit into @p value. Must be
/// greater than or equal to the number of `char`s required for the OpenPulse
/// program, except when @p value is @c NULL, in which case it is ignored.
/// @param[out] value is a pointer to the memory location where the OpenPulse
/// program will be stored. If this is @c NULL, it is ignored.
/// @param[out] size_ret is the actual number of `char`s of the OpenPulse
/// program being queried, including the terminating null character `'\0'`.
/// If this is @c NULL, it is ignored.
///
/// @returns @ref QDMI_SUCCESS if, when the @p value is not @c NULL or @p
/// size_ret is not @c NULL, the OpenPulse program or the number of `char`s,
/// respectively, was retrieved successfully.
/// @returns @ref QDMI_ERROR_INVALIDARGUMENT if
/// - @p session or @p operation is @c NULL,
/// - @p qubits does not match one of the tuples returned by @ref
///   QDMI_session_query_sc_operation_qubits for the operation,
/// - @p implementation is not @c NULL and does not match one of the handles
///   returned by @ref QDMI_session_query_sc_operation_pulse_implementations
///   for the operation and qubits,
/// - @p params does not match the expected parameters for the operation, or
/// - @p value is not @c NULL and @p size is less than the number of `char`s
///   required for the OpenPulse program.
/// @returns @ref QDMI_ERROR_NOTSUPPORTED if the arguments are valid and the
/// QPU does not report a pulse-level implementation for this operation, for
/// example, because the operation is not one of the QPU's native operations
/// and is only ever realized as a sequence of other, native operations.
/// @returns @ref QDMI_ERROR_BADSTATE if the arguments are valid and pulse
/// implementations can be queried, but not in the current state of the
/// session, for example, because the session is not initialized.
/// @returns @ref QDMI_ERROR_FATAL if an unexpected error occurred.
typedef int QDMI_session_query_sc_operation_pulse_program(
    QDMI_Session session, QDMI_SCOperation operation,
    const QDMI_SCQubit *qubits, QDMI_SCPulseImplementation implementation,
    const double *params, size_t size, char *value, size_t *size_ret);

/// Query a list of @ref QDMI_SCPulseChannel "pulse channels" available on the
/// QPU.
///
/// Only meaningful for QPUs whose pulse granularity includes @ref
/// QDMI_SC_PULSE_GRANULARITY_CHANNEL; see @ref
/// QDMI_session_query_sc_pulse_granularity.
///
/// @param[in] session is the session used for the query. Must not be @c NULL.
/// @param[in] size is the number of elements of type @ref
/// QDMI_SCPulseChannel that the parameter @p values points to. Must be
/// greater than or equal to the number of pulse channels, except when @p
/// values is @c NULL, in which case it is ignored.
/// @param[out] values is a pointer to the memory location where the pulse
/// channels will be stored. If this is @c NULL, it is ignored.
/// @param[out] size_ret is the actual number of elements of type @ref
/// QDMI_SCPulseChannel being queried. If this is @c NULL, it is ignored.
///
/// @returns @ref QDMI_SUCCESS if, when the @p values is not @c NULL, the
/// pulse channels were retrieved successfully.
/// @returns @ref QDMI_ERROR_INVALIDARGUMENT if
/// - @p session is @c NULL, or
/// - @p values is not @c NULL and @p size is less than the number of pulse
///   channels.
/// @returns @ref QDMI_ERROR_NOTSUPPORTED if the arguments are valid and the
/// QPU does not support pulse targeting at the channel granularity.
/// @returns @ref QDMI_ERROR_BADSTATE if the arguments are valid and pulse
/// channels can be queried, but not in the current state of the session, for
/// example, because the session is not initialized.
/// @returns @ref QDMI_ERROR_FATAL if an unexpected error occurred.
typedef int QDMI_session_query_sc_pulse_channels(QDMI_Session session,
                                                 size_t size,
                                                 QDMI_SCPulseChannel *values,
                                                 size_t *size_ret);

/// Query a pulse channel's identifier.
///
/// The identifier corresponds to the `port` name a client would reference
/// when writing an OpenPulse program that targets this channel.
///
/// @param[in] session is the session used for the query. Must not be @c NULL.
/// @param[in] channel is the pulse channel to query. Must not be @c NULL.
/// @param[in] size is the number of `char`s that fit into @p value. Must be
/// greater than or equal to the number of `char`s required for the
/// identifier, except when @p value is @c NULL, in which case it is ignored.
/// @param[out] value is a pointer to the memory location where the
/// identifier will be stored. If this is @c NULL, it is ignored.
/// @param[out] size_ret is the actual number of `char`s of the identifier
/// being queried, including the terminating null character `'\0'`. If this
/// is @c NULL, it is ignored.
///
/// @returns @ref QDMI_SUCCESS if, when the @p value is not @c NULL or @p
/// size_ret is not @c NULL, the identifier or the number of `char`s,
/// respectively, was retrieved successfully.
/// @returns @ref QDMI_ERROR_INVALIDARGUMENT if
/// - @p session or @p channel is @c NULL, or
/// - @p value is not @c NULL and @p size is less than the number of `char`s
///   required for the identifier.
/// @returns @ref QDMI_ERROR_BADSTATE if the arguments are valid and pulse
/// channels can be queried, but the identifier cannot be queried in the
/// current state of the session, for example, because the session is not
/// initialized.
/// @returns @ref QDMI_ERROR_FATAL if an unexpected error occurred.
typedef int QDMI_session_query_sc_pulse_channel_id(QDMI_Session session,
                                                   QDMI_SCPulseChannel channel,
                                                   size_t size, char *value,
                                                   size_t *size_ret);

/// Query a pulse channel's type.
///
/// @param[in] session is the session used for the query. Must not be @c NULL.
/// @param[in] channel is the pulse channel to query. Must not be @c NULL.
/// @param[out] value is a pointer to the memory location where the channel's
/// type will be stored. Must not be @c NULL.
///
/// @returns @ref QDMI_SUCCESS if the channel's type was successfully
/// retrieved.
/// @returns @ref QDMI_ERROR_INVALIDARGUMENT if @p session, @p channel, or @p
/// value is @c NULL.
/// @returns @ref QDMI_ERROR_BADSTATE if the arguments are valid and pulse
/// channels can be queried, but the type cannot be queried in the current
/// state of the session, for example, because the session is not
/// initialized.
/// @returns @ref QDMI_ERROR_FATAL if an unexpected error occurred.
typedef int
QDMI_session_query_sc_pulse_channel_type(QDMI_Session session,
                                         QDMI_SCPulseChannel channel,
                                         QDMI_SC_Pulse_Channel_Type *value);

/// Query the sites a pulse channel can target.
///
/// @param[in] session is the session used for the query. Must not be @c NULL.
/// @param[in] channel is the pulse channel to query. Must not be @c NULL.
/// @param[in] size is the number of elements of type @ref QDMI_SCQubit that
/// the parameter @p values points to. Must be greater than or equal to the
/// number of sites the channel can target, except when @p values is @c NULL,
/// in which case it is ignored.
/// @param[out] values is a pointer to the memory location where the sites
/// will be stored. If this is @c NULL, it is ignored.
/// @param[out] size_ret is the actual number of elements of type @ref
/// QDMI_SCQubit being queried. If this is @c NULL, it is ignored.
///
/// @returns @ref QDMI_SUCCESS if, when the @p values is not @c NULL, the
/// sites were retrieved successfully.
/// @returns @ref QDMI_ERROR_INVALIDARGUMENT if
/// - @p session or @p channel is @c NULL, or
/// - @p values is not @c NULL and @p size is less than the number of sites
///   the channel can target.
/// @returns @ref QDMI_ERROR_BADSTATE if the arguments are valid and pulse
/// channels can be queried, but the targetable sites cannot be queried in the
/// current state of the session, for example, because the session is not
/// initialized.
/// @returns @ref QDMI_ERROR_FATAL if an unexpected error occurred.
typedef int QDMI_session_query_sc_pulse_channel_qubits(
    QDMI_Session session, QDMI_SCPulseChannel channel, size_t size,
    QDMI_SCQubit *values, size_t *size_ret);

/// Query a pulse channel's sample duration.
///
/// Returned in units of the scale factor returned by @ref
/// QDMI_session_query_sc_duration_scale_factor, the same convention used for
/// @ref QDMI_session_query_sc_qubit_pulse_sample_duration.
///
/// @param[in] session is the session used for the query. Must not be @c NULL.
/// @param[in] channel is the pulse channel to query. Must not be @c NULL.
/// @param[out] value is a pointer to the memory location where the sample
/// duration will be stored. Must not be @c NULL.
///
/// @returns @ref QDMI_SUCCESS if the sample duration was successfully
/// retrieved.
/// @returns @ref QDMI_ERROR_INVALIDARGUMENT if @p session, @p channel, or @p
/// value is @c NULL.
/// @returns @ref QDMI_ERROR_NOTSUPPORTED if the arguments are valid and the
/// QPU does not support querying the channel's sample duration.
/// @returns @ref QDMI_ERROR_BADSTATE if the arguments are valid and the
/// sample duration can be queried, but not in the current state of the
/// session, for example, because the session is not initialized.
/// @returns @ref QDMI_ERROR_FATAL if an unexpected error occurred.
typedef int QDMI_session_query_sc_pulse_channel_sample_duration(
    QDMI_Session session, QDMI_SCPulseChannel channel, uint64_t *value);

/// Query a pulse channel's granularity.
///
/// The granularity is the minimum number of samples a pulse targeting this
/// channel must consist of, expressed as a plain sample count (not a
/// duration; multiply by the channel's sample duration to obtain a physical
/// time).
///
/// @param[in] session is the session used for the query. Must not be @c NULL.
/// @param[in] channel is the pulse channel to query. Must not be @c NULL.
/// @param[out] value is a pointer to the memory location where the
/// granularity will be stored. Must not be @c NULL.
///
/// @returns @ref QDMI_SUCCESS if the granularity was successfully retrieved.
/// @returns @ref QDMI_ERROR_INVALIDARGUMENT if @p session, @p channel, or @p
/// value is @c NULL.
/// @returns @ref QDMI_ERROR_NOTSUPPORTED if the arguments are valid and the
/// QPU does not support querying the channel's granularity.
/// @returns @ref QDMI_ERROR_BADSTATE if the arguments are valid and the
/// granularity can be queried, but not in the current state of the session,
/// for example, because the session is not initialized.
/// @returns @ref QDMI_ERROR_FATAL if an unexpected error occurred.
typedef int QDMI_session_query_sc_pulse_channel_granularity(
    QDMI_Session session, QDMI_SCPulseChannel channel, uint64_t *value);

/// Query the minimum amplitude a pulse targeting a channel may use.
///
/// @param[in] session is the session used for the query. Must not be @c NULL.
/// @param[in] channel is the pulse channel to query. Must not be @c NULL.
/// @param[out] value is a pointer to the memory location where the minimum
/// amplitude will be stored. Must not be @c NULL.
///
/// @returns @ref QDMI_SUCCESS if the minimum amplitude was successfully
/// retrieved.
/// @returns @ref QDMI_ERROR_INVALIDARGUMENT if @p session, @p channel, or @p
/// value is @c NULL.
/// @returns @ref QDMI_ERROR_NOTSUPPORTED if the arguments are valid and the
/// QPU does not support querying the channel's minimum pulse amplitude.
/// @returns @ref QDMI_ERROR_BADSTATE if the arguments are valid and the
/// minimum amplitude can be queried, but not in the current state of the
/// session, for example, because the session is not initialized.
/// @returns @ref QDMI_ERROR_FATAL if an unexpected error occurred.
typedef int QDMI_session_query_sc_pulse_channel_amplitude_range_min(
    QDMI_Session session, QDMI_SCPulseChannel channel, double *value);

/// Query the maximum amplitude a pulse targeting a channel may use.
///
/// @param[in] session is the session used for the query. Must not be @c NULL.
/// @param[in] channel is the pulse channel to query. Must not be @c NULL.
/// @param[out] value is a pointer to the memory location where the maximum
/// amplitude will be stored. Must not be @c NULL.
///
/// @returns @ref QDMI_SUCCESS if the maximum amplitude was successfully
/// retrieved.
/// @returns @ref QDMI_ERROR_INVALIDARGUMENT if @p session, @p channel, or @p
/// value is @c NULL.
/// @returns @ref QDMI_ERROR_NOTSUPPORTED if the arguments are valid and the
/// QPU does not support querying the channel's maximum pulse amplitude.
/// @returns @ref QDMI_ERROR_BADSTATE if the arguments are valid and the
/// maximum amplitude can be queried, but not in the current state of the
/// session, for example, because the session is not initialized.
/// @returns @ref QDMI_ERROR_FATAL if an unexpected error occurred.
typedef int QDMI_session_query_sc_pulse_channel_amplitude_range_max(
    QDMI_Session session, QDMI_SCPulseChannel channel, double *value);

/// Query a pulse channel's carrier frequency, in Hertz.
///
/// @param[in] session is the session used for the query. Must not be @c NULL.
/// @param[in] channel is the pulse channel to query. Must not be @c NULL.
/// @param[out] value is a pointer to the memory location where the carrier
/// frequency will be stored. Must not be @c NULL.
///
/// @returns @ref QDMI_SUCCESS if the carrier frequency was successfully
/// retrieved.
/// @returns @ref QDMI_ERROR_INVALIDARGUMENT if @p session, @p channel, or @p
/// value is @c NULL.
/// @returns @ref QDMI_ERROR_NOTSUPPORTED if the arguments are valid and the
/// QPU does not support querying the channel's carrier frequency, for
/// example, because the channel is a readout channel without a well-defined
/// carrier.
/// @returns @ref QDMI_ERROR_BADSTATE if the arguments are valid and the
/// carrier frequency can be queried, but not in the current state of the
/// session, for example, because the session is not initialized.
/// @returns @ref QDMI_ERROR_FATAL if an unexpected error occurred.
typedef int QDMI_session_query_sc_pulse_channel_carrier_frequency(
    QDMI_Session session, QDMI_SCPulseChannel channel, double *value);

/// Query a pulse channel's rise time.
///
/// The rise time is the time the channel's hardware requires to go from
/// minimal to maximal amplitude. Returned in units of the scale factor
/// returned by @ref QDMI_session_query_sc_duration_scale_factor.
///
/// @param[in] session is the session used for the query. Must not be @c NULL.
/// @param[in] channel is the pulse channel to query. Must not be @c NULL.
/// @param[out] value is a pointer to the memory location where the rise time
/// will be stored. Must not be @c NULL.
///
/// @returns @ref QDMI_SUCCESS if the rise time was successfully retrieved.
/// @returns @ref QDMI_ERROR_INVALIDARGUMENT if @p session, @p channel, or @p
/// value is @c NULL.
/// @returns @ref QDMI_ERROR_NOTSUPPORTED if the arguments are valid and the
/// QPU does not support querying the channel's rise time.
/// @returns @ref QDMI_ERROR_BADSTATE if the arguments are valid and the rise
/// time can be queried, but not in the current state of the session, for
/// example, because the session is not initialized.
/// @returns @ref QDMI_ERROR_FATAL if an unexpected error occurred.
typedef int QDMI_session_query_sc_pulse_channel_rise_time(
    QDMI_Session session, QDMI_SCPulseChannel channel, uint64_t *value);

/// Query the pulse parameters available at a given channel.
///
/// Same role as @ref QDMI_session_query_sc_qubit_pulse_parameters, scoped to
/// a channel instead of a site: enumerates whatever additional pulse-control
/// quantities the device wants to expose at this channel by name, since the
/// common ones already have their own functions.
///
/// @param[in] session is the session used for the query. Must not be @c NULL.
/// @param[in] channel is the pulse channel to query. Must not be @c NULL.
/// @param[in] size is the number of elements of type @ref
/// QDMI_SCPulseParameter that the parameter @p values points to. Must be
/// greater than or equal to the number of pulse parameters available at the
/// channel, except when @p values is @c NULL, in which case it is ignored.
/// @param[out] values is a pointer to the memory location where the pulse
/// parameters will be stored. If this is @c NULL, it is ignored.
/// @param[out] size_ret is the actual number of elements of type @ref
/// QDMI_SCPulseParameter being queried. If this is @c NULL, it is ignored.
///
/// @returns @ref QDMI_SUCCESS if, when the @p values is not @c NULL, the
/// pulse parameters were retrieved successfully.
/// @returns @ref QDMI_ERROR_INVALIDARGUMENT if
/// - @p session or @p channel is @c NULL, or
/// - @p values is not @c NULL and @p size is less than the number of pulse
///   parameters available at the channel.
/// @returns @ref QDMI_ERROR_NOTSUPPORTED if the arguments are valid and the
/// QPU does not expose any additional pulse parameters at this channel.
/// @returns @ref QDMI_ERROR_BADSTATE if the arguments are valid and querying
/// pulse parameters is supported, but they cannot be queried in the current
/// state of the session, for example, because the session is not
/// initialized.
/// @returns @ref QDMI_ERROR_FATAL if an unexpected error occurred.
typedef int QDMI_session_query_sc_pulse_channel_parameters(
    QDMI_Session session, QDMI_SCPulseChannel channel, size_t size,
    QDMI_SCPulseParameter *values, size_t *size_ret);

/** @} */ // end of superconducting_pulse_session_interface

struct QDMI_SCPulse_Interface_impl_d {
  /// @see QDMI_session_query_sc_pulse_granularity
  QDMI_session_query_sc_pulse_granularity *session_query_sc_pulse_granularity{};
  /// @see QDMI_session_query_sc_pulse_parameter_name
  QDMI_session_query_sc_pulse_parameter_name
      *session_query_sc_pulse_parameter_name{};
  /// @see QDMI_session_query_sc_pulse_parameter_range_min
  QDMI_session_query_sc_pulse_parameter_range_min
      *session_query_sc_pulse_parameter_range_min{};
  /// @see QDMI_session_query_sc_pulse_parameter_range_max
  QDMI_session_query_sc_pulse_parameter_range_max
      *session_query_sc_pulse_parameter_range_max{};
  /// @see QDMI_session_query_sc_qubit_pulse_sample_duration
  QDMI_session_query_sc_qubit_pulse_sample_duration
      *session_query_sc_qubit_pulse_sample_duration{};
  /// @see QDMI_session_query_sc_qubit_pulse_pi_duration
  QDMI_session_query_sc_qubit_pulse_pi_duration
      *session_query_sc_qubit_pulse_pi_duration{};
  /// @see QDMI_session_query_sc_qubit_pulse_amplitude_range_min
  QDMI_session_query_sc_qubit_pulse_amplitude_range_min
      *session_query_sc_qubit_pulse_amplitude_range_min{};
  /// @see QDMI_session_query_sc_qubit_pulse_amplitude_range_max
  QDMI_session_query_sc_qubit_pulse_amplitude_range_max
      *session_query_sc_qubit_pulse_amplitude_range_max{};
  /// @see QDMI_session_query_sc_qubit_pulse_carrier_frequency
  QDMI_session_query_sc_qubit_pulse_carrier_frequency
      *session_query_sc_qubit_pulse_carrier_frequency{};
  /// @see QDMI_session_query_sc_qubit_pulse_parameters
  QDMI_session_query_sc_qubit_pulse_parameters
      *session_query_sc_qubit_pulse_parameters{};
  /// @see QDMI_session_query_sc_operation_pulse_implementations
  QDMI_session_query_sc_operation_pulse_implementations
      *session_query_sc_operation_pulse_implementations{};
  /// @see QDMI_session_query_sc_pulse_implementation_name
  QDMI_session_query_sc_pulse_implementation_name
      *session_query_sc_pulse_implementation_name{};
  /// @see QDMI_session_query_sc_pulse_implementation_parameters
  QDMI_session_query_sc_pulse_implementation_parameters
      *session_query_sc_pulse_implementation_parameters{};
  /// @see QDMI_session_query_sc_operation_pulse_program
  QDMI_session_query_sc_operation_pulse_program
      *session_query_sc_operation_pulse_program{};
  /// @see QDMI_session_query_sc_pulse_channels
  QDMI_session_query_sc_pulse_channels *session_query_sc_pulse_channels{};
  /// @see QDMI_session_query_sc_pulse_channel_id
  QDMI_session_query_sc_pulse_channel_id *session_query_sc_pulse_channel_id{};
  /// @see QDMI_session_query_sc_pulse_channel_type
  QDMI_session_query_sc_pulse_channel_type
      *session_query_sc_pulse_channel_type{};
  /// @see QDMI_session_query_sc_pulse_channel_qubits
  QDMI_session_query_sc_pulse_channel_qubits
      *session_query_sc_pulse_channel_qubits{};
  /// @see QDMI_session_query_sc_pulse_channel_sample_duration
  QDMI_session_query_sc_pulse_channel_sample_duration
      *session_query_sc_pulse_channel_sample_duration{};
  /// @see QDMI_session_query_sc_pulse_channel_granularity
  QDMI_session_query_sc_pulse_channel_granularity
      *session_query_sc_pulse_channel_granularity{};
  /// @see QDMI_session_query_sc_pulse_channel_amplitude_range_min
  QDMI_session_query_sc_pulse_channel_amplitude_range_min
      *session_query_sc_pulse_channel_amplitude_range_min{};
  /// @see QDMI_session_query_sc_pulse_channel_amplitude_range_max
  QDMI_session_query_sc_pulse_channel_amplitude_range_max
      *session_query_sc_pulse_channel_amplitude_range_max{};
  /// @see QDMI_session_query_sc_pulse_channel_carrier_frequency
  QDMI_session_query_sc_pulse_channel_carrier_frequency
      *session_query_sc_pulse_channel_carrier_frequency{};
  /// @see QDMI_session_query_sc_pulse_channel_rise_time
  QDMI_session_query_sc_pulse_channel_rise_time
      *session_query_sc_pulse_channel_rise_time{};
  /// @see QDMI_session_query_sc_pulse_channel_parameters
  QDMI_session_query_sc_pulse_channel_parameters
      *session_query_sc_pulse_channel_parameters{};
};

/** @} */ // end of superconducting_pulse_interface

// NOLINTEND(modernize-use-using)

#ifdef __cplusplus
} // extern "C"
#endif
