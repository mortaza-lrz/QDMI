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

/** @} */ // end of superconducting_pulse_session_interface

struct QDMI_SCPulse_Interface_impl_d {
  /// @see QDMI_session_query_sc_pulse_granularity
  QDMI_session_query_sc_pulse_granularity *session_query_sc_pulse_granularity{};
};

/** @} */ // end of superconducting_pulse_interface

// NOLINTEND(modernize-use-using)

#ifdef __cplusplus
} // extern "C"
#endif
