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

#include <stdint.h>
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

// Resolve and print every pulse parameter. Shared between the site-scoped
// and channel-scoped parameter listings below, since both resolve the same way.
static void Print_pulse_parameters(const QDMI_SCPulse_Interface *pulse,
                                   QDMI_Session session, size_t n_params,
                                   const QDMI_SCPulseParameter *params,
                                   const char *indent) {
  for (size_t i = 0; i < n_params; ++i) {
    size_t name_size = 0;
    pulse->session_query_sc_pulse_parameter_name(session, params[i], 0, NULL,
                                                 &name_size);
    char *name = malloc(name_size);
    pulse->session_query_sc_pulse_parameter_name(session, params[i], name_size,
                                                 name, NULL);

    double p_min = 0;
    double p_max = 0;
    pulse->session_query_sc_pulse_parameter_range_min(session, params[i],
                                                      &p_min);
    pulse->session_query_sc_pulse_parameter_range_max(session, params[i],
                                                      &p_max);

    printf("%sparameter \"%s\": range=[%f, %f]\n", indent, name, p_min, p_max);
    free(name);
  }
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
  // Look up the "sc" module (for qubit/operation handles) and the
  // "sc_pulse" module (for everything pulse-related).
  QDMI_Module sc_m = NULL;
  core->context_query_module_by_id(ctx, "sc", &sc_m);
  const QDMI_SC_Interface *sc = NULL;
  core->context_get_module_interface(ctx, sc_m, (const void **)&sc);

  QDMI_Module pulse_m = NULL;
  core->context_query_module_by_id(ctx, "sc_pulse", &pulse_m);
  const QDMI_SCPulse_Interface *pulse = NULL;
  core->context_get_module_interface(ctx, pulse_m, (const void **)&pulse);
  //===--------------------------------------------------------------------===//

  //===--------------------------------------------------------------------===//
  //                              Listing 3
  //===--------------------------------------------------------------------===//
  // Granularity: does this device expose pulses per site, per channel, or
  // both? Everything channel-related further down is skipped if the device
  // doesn't support it.
  QDMI_SC_Pulse_Granularity granularity;
  pulse->session_query_sc_pulse_granularity(session, &granularity);
  const int has_site = granularity == QDMI_SC_PULSE_GRANULARITY_SITE ||
                       granularity == QDMI_SC_PULSE_GRANULARITY_SITEANDCHANNEL;
  const int has_channel =
      granularity == QDMI_SC_PULSE_GRANULARITY_CHANNEL ||
      granularity == QDMI_SC_PULSE_GRANULARITY_SITEANDCHANNEL;
  printf("pulse granularity: %s%s\n", has_site ? "site " : "",
         has_channel ? "channel" : "");
  //===--------------------------------------------------------------------===//

  //===--------------------------------------------------------------------===//
  //                              Listing 4
  //===--------------------------------------------------------------------===//
  // Site-level pulse properties and parameters, for the device's first
  // qubit.
  size_t n_qubits = 0;
  sc->session_query_sc_qubits(session, 0, NULL, &n_qubits);
  QDMI_SCQubit *qubits = malloc(n_qubits * sizeof(QDMI_SCQubit));
  sc->session_query_sc_qubits(session, n_qubits, qubits, NULL);
  QDMI_SCQubit qubit = qubits[0];

  uint64_t sample_duration = 0;
  uint64_t pi_duration = 0;
  double amp_min = 0;
  double amp_max = 0;
  double carrier_freq = 0;
  pulse->session_query_sc_qubit_pulse_sample_duration(session, qubit,
                                                      &sample_duration);
  pulse->session_query_sc_qubit_pulse_pi_duration(session, qubit, &pi_duration);
  pulse->session_query_sc_qubit_pulse_amplitude_range_min(session, qubit,
                                                          &amp_min);
  pulse->session_query_sc_qubit_pulse_amplitude_range_max(session, qubit,
                                                          &amp_max);
  pulse->session_query_sc_qubit_pulse_carrier_frequency(session, qubit,
                                                        &carrier_freq);
  printf("qubit 0: sample_duration=%llu pi_duration=%llu "
         "amplitude=[%f, %f] carrier_frequency=%f Hz\n",
         (unsigned long long)sample_duration, (unsigned long long)pi_duration,
         amp_min, amp_max, carrier_freq);

  // Whatever extra, device-defined pulse knobs exist at this qubit.
  size_t n_qubit_params = 0;
  pulse->session_query_sc_qubit_pulse_parameters(session, qubit, 0, NULL,
                                                 &n_qubit_params);
  QDMI_SCPulseParameter *qubit_params =
      malloc(n_qubit_params * sizeof(QDMI_SCPulseParameter));
  pulse->session_query_sc_qubit_pulse_parameters(session, qubit, n_qubit_params,
                                                 qubit_params, NULL);
  Print_pulse_parameters(pulse, session, n_qubit_params, qubit_params, "  ");
  free(qubit_params);
  free(qubits);
  //===--------------------------------------------------------------------===//

  //===--------------------------------------------------------------------===//
  //                              Listing 5
  //===--------------------------------------------------------------------===//
  // Operation-level pulse programs: the device's default OpenPulse
  // realization of the first operation, plus every named alternative
  // implementation it offers for that operation on the same qubits (e.g.
  // this device's "rz" offers "gaussian" and "drag_gaussian").

  // Get the first operation and its qubits, then get the operation's parameters
  size_t n_ops = 0;
  sc->session_query_sc_operations(session, 0, NULL, &n_ops);
  QDMI_SCOperation *ops = malloc(n_ops * sizeof(QDMI_SCOperation));
  sc->session_query_sc_operations(session, n_ops, ops, NULL);
  QDMI_SCOperation op = ops[0];

  size_t op_qubit_count = 0;
  sc->session_query_sc_operation_qubit_count(session, op, &op_qubit_count);
  size_t total_op_qubits = 0;
  sc->session_query_sc_operation_qubits(session, op, 0, NULL, &total_op_qubits);
  QDMI_SCQubit *op_qubits = malloc(total_op_qubits * sizeof(QDMI_SCQubit));
  sc->session_query_sc_operation_qubits(session, op, total_op_qubits, op_qubits,
                                        NULL);

  size_t n_op_params = 0;
  sc->session_query_sc_operation_parameter_count(session, op, &n_op_params);
  double *op_params = calloc(n_op_params, sizeof(double)); // all zero

  // By passing `implementation=NULL`, we resolve the device's default pulse
  // program.
  size_t program_size = 0;
  pulse->session_query_sc_operation_pulse_program(
      session, op, op_qubits, /*implementation=*/NULL, op_params, 0, NULL,
      &program_size);
  char *program = malloc(program_size);
  pulse->session_query_sc_operation_pulse_program(
      session, op, op_qubits, /*implementation=*/NULL, op_params, program_size,
      program, NULL);
  printf("default pulse program:\n%s\n", program);
  free(program);

  size_t n_impls = 0;
  pulse->session_query_sc_operation_pulse_implementations(
      session, op, op_qubits, 0, NULL, &n_impls);
  QDMI_SCPulseImplementation *impls =
      malloc(n_impls * sizeof(QDMI_SCPulseImplementation));
  pulse->session_query_sc_operation_pulse_implementations(
      session, op, op_qubits, n_impls, impls, NULL);
  for (size_t i = 0; i < n_impls; ++i) {
    size_t impl_name_size = 0;
    pulse->session_query_sc_pulse_implementation_name(session, impls[i], 0,
                                                      NULL, &impl_name_size);
    char *impl_name = malloc(impl_name_size);
    pulse->session_query_sc_pulse_implementation_name(
        session, impls[i], impl_name_size, impl_name, NULL);

    // This particular implementation's own parameters (e.g.
    // "drag_gaussian"'s beta_drag coefficient).
    size_t n_impl_params = 0;
    pulse->session_query_sc_pulse_implementation_parameters(
        session, impls[i], 0, NULL, &n_impl_params);
    if (n_impl_params > 0) {
      QDMI_SCPulseParameter *impl_params =
          malloc(n_impl_params * sizeof(QDMI_SCPulseParameter));
      pulse->session_query_sc_pulse_implementation_parameters(
          session, impls[i], n_impl_params, impl_params, NULL);
      printf("implementation \"%s\" parameters:\n", impl_name);
      Print_pulse_parameters(pulse, session, n_impl_params, impl_params, "  ");
      free(impl_params);
    }

    size_t impl_program_size = 0;
    pulse->session_query_sc_operation_pulse_program(session, op, op_qubits,
                                                    impls[i], op_params, 0,
                                                    NULL, &impl_program_size);
    char *impl_program = malloc(impl_program_size);
    pulse->session_query_sc_operation_pulse_program(
        session, op, op_qubits, impls[i], op_params, impl_program_size,
        impl_program, NULL);
    printf("implementation \"%s\" program:\n%s\n", impl_name, impl_program);
    free(impl_name);
    free(impl_program);
  }
  free(impls);
  free(op_params);
  free(op_qubits);
  free(ops);
  //===--------------------------------------------------------------------===//

  //===--------------------------------------------------------------------===//
  //                              Listing 6
  //===--------------------------------------------------------------------===//
  // Channel-level properties, only meaningful if the device's granularity
  // includes QDMI_SC_PULSE_GRANULARITY_CHANNEL.
  if (has_channel) {
    size_t n_channels = 0;
    pulse->session_query_sc_pulse_channels(session, 0, NULL, &n_channels);
    QDMI_SCPulseChannel *channels =
        malloc(n_channels * sizeof(QDMI_SCPulseChannel));
    pulse->session_query_sc_pulse_channels(session, n_channels, channels, NULL);

    for (size_t i = 0; i < n_channels; ++i) {
      size_t id_size = 0;
      pulse->session_query_sc_pulse_channel_id(session, channels[i], 0, NULL,
                                               &id_size);
      char *id = malloc(id_size);
      pulse->session_query_sc_pulse_channel_id(session, channels[i], id_size,
                                               id, NULL);

      QDMI_SC_Pulse_Channel_Type type;
      pulse->session_query_sc_pulse_channel_type(session, channels[i], &type);
      const char *type_name = type == QDMI_SC_PULSE_CHANNEL_TYPE_DRIVE ? "drive"
                              : type == QDMI_SC_PULSE_CHANNEL_TYPE_READOUT
                                  ? "readout"
                                  : "custom";

      uint64_t ch_sample_duration = 0;
      uint64_t ch_granularity = 0;
      uint64_t rise_time = 0;
      double ch_amp_min = 0;
      double ch_amp_max = 0;
      double ch_carrier_freq = 0;
      pulse->session_query_sc_pulse_channel_sample_duration(
          session, channels[i], &ch_sample_duration);
      pulse->session_query_sc_pulse_channel_granularity(session, channels[i],
                                                        &ch_granularity);
      pulse->session_query_sc_pulse_channel_amplitude_range_min(
          session, channels[i], &ch_amp_min);
      pulse->session_query_sc_pulse_channel_amplitude_range_max(
          session, channels[i], &ch_amp_max);
      pulse->session_query_sc_pulse_channel_carrier_frequency(
          session, channels[i], &ch_carrier_freq);
      pulse->session_query_sc_pulse_channel_rise_time(session, channels[i],
                                                      &rise_time);

      printf("channel \"%s\" (%s): sample_duration=%llu granularity=%llu "
             "amplitude=[%f, %f] carrier_frequency=%f Hz rise_time=%llu\n",
             id, type_name, (unsigned long long)ch_sample_duration,
             (unsigned long long)ch_granularity, ch_amp_min, ch_amp_max,
             ch_carrier_freq, (unsigned long long)rise_time);

      // the sites this channel can target
      size_t n_ch_qubits = 0;
      pulse->session_query_sc_pulse_channel_qubits(session, channels[i], 0,
                                                   NULL, &n_ch_qubits);
      QDMI_SCQubit *ch_qubits = malloc(n_ch_qubits * sizeof(QDMI_SCQubit));
      pulse->session_query_sc_pulse_channel_qubits(
          session, channels[i], n_ch_qubits, ch_qubits, NULL);
      printf("  targets %zu qubit(s)\n", n_ch_qubits);
      free(ch_qubits);

      // whatever extra, device-defined pulse knobs exist at this channel
      // (e.g. this device's readout channels expose
      // "discrimination_threshold"; drive channels expose nothing extra)
      size_t n_ch_params = 0;
      pulse->session_query_sc_pulse_channel_parameters(session, channels[i], 0,
                                                       NULL, &n_ch_params);
      if (n_ch_params > 0) {
        QDMI_SCPulseParameter *ch_params =
            malloc(n_ch_params * sizeof(QDMI_SCPulseParameter));
        pulse->session_query_sc_pulse_channel_parameters(
            session, channels[i], n_ch_params, ch_params, NULL);
        Print_pulse_parameters(pulse, session, n_ch_params, ch_params, "  ");
        free(ch_params);
      }

      free(id);
    }
    free(channels);
  }
  //===--------------------------------------------------------------------===//

  //===--------------------------------------------------------------------===//
  //                              Listing 7
  //===--------------------------------------------------------------------===//
  // Submitting a purely-pulse job: negotiate the "openpulse" format through
  // the "qpu" module (the same job-lifecycle interface any gate-level client
  // uses -- "sc_pulse" itself never touches jobs), then submit the discovered
  // program as the entire payload. Two submissions: one
  // valid, one deliberately out of range, to show both paths.
  QDMI_Module qpu_m = NULL;
  core->context_query_module_by_id(ctx, "qpu", &qpu_m);
  const QDMI_QPU_Interface *qpu = NULL;
  core->context_get_module_interface(ctx, qpu_m, (const void **)&qpu);

  QDMI_Program_Format openpulse_fmt = NULL;
  if (qpu->session_query_program_format_by_id_and_version(
          session, "openpulse", QDMI_MAKE_VERSION(1, 0, 0), &openpulse_fmt) !=
      QDMI_SUCCESS) {
    printf("device does not support the \"openpulse\" program format\n");
  } else {
    // re-fetch the first operation's default pulse program (Listing 5 already
    // freed its copy)
    size_t n_ops2 = 0;
    sc->session_query_sc_operations(session, 0, NULL, &n_ops2);
    QDMI_SCOperation *ops2 = malloc(n_ops2 * sizeof(QDMI_SCOperation));
    sc->session_query_sc_operations(session, n_ops2, ops2, NULL);
    QDMI_SCOperation op2 = ops2[0];

    size_t total_op2_qubits = 0;
    sc->session_query_sc_operation_qubits(session, op2, 0, NULL,
                                          &total_op2_qubits);
    QDMI_SCQubit *op2_qubits = malloc(total_op2_qubits * sizeof(QDMI_SCQubit));
    sc->session_query_sc_operation_qubits(session, op2, total_op2_qubits,
                                          op2_qubits, NULL);

    size_t n_op2_params = 0;
    sc->session_query_sc_operation_parameter_count(session, op2, &n_op2_params);
    double *op2_params = calloc(n_op2_params, sizeof(double));

    size_t good_program_size = 0;
    pulse->session_query_sc_operation_pulse_program(session, op2, op2_qubits,
                                                    NULL, op2_params, 0, NULL,
                                                    &good_program_size);
    char *good_program = malloc(good_program_size);
    pulse->session_query_sc_operation_pulse_program(
        session, op2, op2_qubits, NULL, op2_params, good_program_size,
        good_program, NULL);

    // -- submission 1: the device's own program, verbatim. Should succeed. --
    const char *good_program_arr[] = {good_program};
    QDMI_Job good_job = NULL;
    qpu->session_create_job(session, Log_callback, "job-ok ", &good_job);
    qpu->job_set_payload_string(good_job, openpulse_fmt, 1, good_program_arr);
    qpu->job_set_shot_count(good_job, 100);
    qpu->job_submit(good_job);
    qpu->job_wait(good_job, /*timeout_s=*/10);
    QDMI_Job_Status good_status;
    qpu->job_check(good_job, &good_status);
    printf("submission 1 (device's own program): %s\n",
           good_status == QDMI_JOB_STATUS_DONE ? "DONE" : "FAILED");
    qpu->job_free(good_job);

    // -- submission 2: same shape, deliberately out-of-range amplitude.
    // Should be rejected -- logged through the job's own Log_callback. --
    const char *bad_program = "cal {\n"
                              "    waveform wf = gaussian(80dt, 40dt, 10dt);\n"
                              "    play(drive($q), wf * 2.5);\n"
                              "}\n";
    const char *bad_program_arr[] = {bad_program};
    QDMI_Job bad_job = NULL;
    qpu->session_create_job(session, Log_callback, "job-bad ", &bad_job);
    qpu->job_set_payload_string(bad_job, openpulse_fmt, 1, bad_program_arr);
    qpu->job_set_shot_count(bad_job, 100);
    qpu->job_submit(bad_job);
    qpu->job_wait(bad_job, /*timeout_s=*/10);
    QDMI_Job_Status bad_status;
    qpu->job_check(bad_job, &bad_status);
    printf("submission 2 (amplitude 2.5, out of range): %s\n",
           bad_status == QDMI_JOB_STATUS_DONE ? "DONE" : "FAILED");
    qpu->job_free(bad_job);

    free(good_program);
    free(op2_params);
    free(op2_qubits);
    free(ops2);
  }
  //===--------------------------------------------------------------------===//

  // free resources
  core->session_free(session);
  lib->context_finalize(ctx);
  DL_CLOSE(dylib);

  return 0;
}

#undef DL_CLOSE
#undef DL_SYM
#undef DL_OPEN
