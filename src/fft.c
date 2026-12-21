/* Copyright 2018 The TensorFlow Authors. All Rights Reserved.
Modifications copyright 2024 Kevin Ahrendt.

Licensed under the Apache License, Version 2.0 (the "License");
you may not use this file except in compliance with the License.
You may obtain a copy of the License at

    http://www.apache.org/licenses/LICENSE-2.0

Unless required by applicable law or agreed to in writing, software
distributed under the License is distributed on an "AS IS" BASIS,
WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
See the License for the specific language governing permissions and
limitations under the License.
==============================================================================*/
#include "fft.h"

#include "kiss_fftr.h"

#ifdef ESP_MSF_USE_ESP_DSP
#include "dsps_fft2r.h"
#endif

void FftCompute(struct FftState *state, const int16_t *input, int input_scale_shift) {
  const size_t input_size = state->input_size;
  const size_t fft_size = state->fft_size;

  int16_t *fft_input = state->input;
  // First, scale the input by the given shift.
  size_t i;
  for (i = 0; i < input_size; ++i) {
    fft_input[i] = (int16_t) ((uint16_t) (input[i]) << input_scale_shift);
  }
  // Zero out whatever else remains in the top part of the input.
  for (; i < fft_size; ++i) {
    fft_input[i] = 0;
  }

#ifdef ESP_MSF_USE_ESP_DSP
  if (state->use_esp_dsp) {
    // Same algorithm as kiss_fftr(): an fft_size/2-point complex FFT of the packed real signal followed by a split
    // step. Only the complex FFT moves to the ESP-DSP assembly (fixed-point, scaled by 1/N like kissfft); the split
    // reuses kissfft's twiddles and rounding so the output stays the same.
    dsps_fft2r_sc16(fft_input, (int) (fft_size / 2));
    dsps_bit_rev_sc16_ansi(fft_input, (int) (fft_size / 2));
    kiss_fftr_split((kiss_fftr_cfg) (state->scratch), (const kiss_fft_cpx *) fft_input, (kiss_fft_cpx *) (state->output));
    return;
  }
#endif

  // Apply the FFT.
  kiss_fftr((kiss_fftr_cfg) (state->scratch), state->input, (kiss_fft_cpx *) (state->output));
}

// void FftInit(struct FftState *state) {
//   // All the initialization is done in FftPopulateState()
// }

void FftReset(struct FftState *state) {
  memset(state->input, 0, state->fft_size * sizeof(*state->input));
  memset(state->output, 0, (state->fft_size / 2 + 1) * sizeof(*state->output));
}
