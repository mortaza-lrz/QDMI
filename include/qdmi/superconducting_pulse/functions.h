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
#include "qdmi/superconducting_pulse/constants.h"
#include "qdmi/superconducting_pulse/types.h"

#ifdef __cplusplus
#include <cstddef>
#else
#include <stddef.h>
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
};

/** @} */ // end of superconducting_pulse_interface

// NOLINTEND(modernize-use-using)

#ifdef __cplusplus
} // extern "C"
#endif
