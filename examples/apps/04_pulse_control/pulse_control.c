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

#include "qdmi/core.h"
#include "qdmi/qpu.h"
#include "qdmi/superconducting.h"
#include "qdmi/superconducting_pulse.h"

#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <dlfcn.h>
#endif // _WIN32

#ifdef _WIN32
#define DL_OPEN(lib) LoadLibraryA((lib))
#define DL_SYM(lib, sym)                                                       \
  reinterpret_cast<void *>(GetProcAddress(static_cast<HMODULE>((lib)), (sym)))
#define DL_CLOSE(lib) FreeLibrary(static_cast<HMODULE>((lib)))
#else
#define DL_OPEN(lib, flags) dlopen((lib), (flags))
#define DL_SYM(lib, sym) dlsym((lib), (sym))
#define DL_CLOSE(lib) dlclose((lib))
#endif

#define ANSI_RED "\x1b[0;31m"
#define ANSI_GREEN "\x1b[0;32m"
#define ANSI_RESET "\x1b[0m"

// use `static` to enforce internal linkage
static void Log_callback(const QDMI_Log_Level level, const char *message,
                         void *user_data) {
  printf("[%s] ", (char *)user_data);
  switch (level) {
  case QDMI_LOG_LEVEL_ERROR:
    printf("[" ANSI_RED "error" ANSI_RESET "]");
    break;
  case QDMI_LOG_LEVEL_INFO:
    printf("[" ANSI_GREEN "info" ANSI_RESET "]");
    break;
  default:
    break;
  }
  printf(" %s\n", message);
}

int main(void) {
  //===--------------------------------------------------------------------===//
  //                 Listing 1 (identical to 1_bootstrapping.c)
  //===--------------------------------------------------------------------===//
  // dynamically load the shared library
  void *dylib = DL_OPEN(QDMI_DYLIB, RTLD_NOW | RTLD_LOCAL);
  QDMI_initialize_t *init_fn =
      (QDMI_initialize_t *)DL_SYM(dylib, "Q_QDMI_initialize");

  // initialize the library
  QDMI_Context ctx = NULL;
  const QDMI_Library *lib = NULL;
  init_fn(QDMI_VERSION, Log_callback, "qdmi   ", &ctx, &lib);

  // get the core interface function table
  const QDMI_Core_Interface *core = NULL;
  lib->get_interface(&core);

  // open and authenticate a session
  QDMI_Session session = NULL;
  core->context_allocate_session(ctx, Log_callback, "session", &session);
  core->session_set_token(session, "abc...");
  core->session_initialize(session);
  //===--------------------------------------------------------------------===//

  //===--------------------------------------------------------------------===//
  //                              Listing 2
  //===--------------------------------------------------------------------===//
  // Three modules for this workflow: "sc" for qubit/operation handles,
  // "sc_pulse" for the pulse program itself, "qpu" for actually submitting
  // it as a job. A real client should check each lookup for failure --
  // skipped here for brevity, matching the other examples in this directory.
  QDMI_Module sc_m = NULL;
  core->context_query_module_by_id(ctx, "sc", &sc_m);
  const QDMI_SC_Interface *sc = NULL;
  core->context_get_module_interface(ctx, sc_m, (const void **)&sc);

  QDMI_Module pulse_m = NULL;
  core->context_query_module_by_id(ctx, "sc_pulse", &pulse_m);
  const QDMI_SCPulse_Interface *pulse = NULL;
  core->context_get_module_interface(ctx, pulse_m, (const void **)&pulse);

  QDMI_Module qpu_m = NULL;
  core->context_query_module_by_id(ctx, "qpu", &qpu_m);
  const QDMI_QPU_Interface *qpu = NULL;
  core->context_get_module_interface(ctx, qpu_m, (const void **)&qpu);
  //===--------------------------------------------------------------------===//

  //===--------------------------------------------------------------------===//
  //                              Listing 3
  //===--------------------------------------------------------------------===//
  // Granularity: does this device expose pulses per site, per channel, or
  // both?
  QDMI_SC_Pulse_Granularity granularity;
  pulse->session_query_sc_pulse_granularity(session, &granularity);
  printf("pulse granularity: %d\n", (int)granularity);
  //===--------------------------------------------------------------------===//

  //===--------------------------------------------------------------------===//
  //                              Listing 4
  //===--------------------------------------------------------------------===//
  // Resolve the first operation's default pulse-level realization -- this is
  // the payload we're about to submit as a job.
  size_t n_ops = 0;
  sc->session_query_sc_operations(session, 0, NULL, &n_ops);
  QDMI_SCOperation *ops = malloc(n_ops * sizeof(QDMI_SCOperation));
  sc->session_query_sc_operations(session, n_ops, ops, NULL);
  QDMI_SCOperation op = ops[0];

  size_t total_op_qubits = 0;
  sc->session_query_sc_operation_qubits(session, op, 0, NULL, &total_op_qubits);
  QDMI_SCQubit *op_qubits = malloc(total_op_qubits * sizeof(QDMI_SCQubit));
  sc->session_query_sc_operation_qubits(session, op, total_op_qubits, op_qubits,
                                        NULL);

  size_t n_op_params = 0;
  sc->session_query_sc_operation_parameter_count(session, op, &n_op_params);
  double *op_params = calloc(n_op_params, sizeof(double)); // all zero

  size_t program_size = 0;
  pulse->session_query_sc_operation_pulse_program(
      session, op, op_qubits, /*implementation=*/NULL, op_params, 0, NULL,
      &program_size);
  char *program = malloc(program_size);
  pulse->session_query_sc_operation_pulse_program(
      session, op, op_qubits, /*implementation=*/NULL, op_params, program_size,
      program, NULL);
  printf("resolved pulse program:\n%s\n", program);
  //===--------------------------------------------------------------------===//

  //===--------------------------------------------------------------------===//
  //                              Listing 5
  //===--------------------------------------------------------------------===//
  // Submit it. Negotiate the "openpulse" format the same way 2_job_lifecycle
  // negotiates "qasm", then run the resolved program as-is (should succeed).
  QDMI_Program_Format openpulse_fmt = NULL;
  if (qpu->session_query_program_format_by_id_and_version(
          session, "openpulse", QDMI_MAKE_VERSION(1, 0, 0), &openpulse_fmt) !=
      QDMI_SUCCESS) {
    printf("device does not support the \"openpulse\" program format\n");
  } else {
    const char *program_arr[] = {program};
    QDMI_Job job = NULL;
    qpu->session_create_job(session, Log_callback, "job    ", &job);
    qpu->job_set_payload_string(job, openpulse_fmt, 1, program_arr);
    qpu->job_set_shot_count(job, 100);
    qpu->job_submit(job);
    qpu->job_wait(job, 10);
    QDMI_Job_Status status;
    qpu->job_check(job, &status);
    printf("submission (resolved program): %s\n",
           status == QDMI_JOB_STATUS_DONE ? "DONE" : "FAILED");
    qpu->job_free(job);
  }
  //===--------------------------------------------------------------------===//

  // free resources
  free(program);
  free(op_params);
  free(op_qubits);
  free(ops);
  core->session_free(session);
  lib->context_finalize(ctx);
  DL_CLOSE(dylib);

  return 0;
}

#undef DL_CLOSE
#undef DL_SYM
#undef DL_OPEN
