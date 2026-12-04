// Runs the synth engine on a computer: checks it behaves and writes demo.wav to listen to.
// clang++ -std=c++17 -O2 -I firmware/midisynth firmware/test/synth_test.cpp -o /tmp/synth_test && /tmp/synth_test
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <vector>
#include "synth.h"

static const int SR = 44100;

static float rms(const std::vector<int16_t>& b, int from, int to) {
  double s = 0;
  for (int i = from * 2; i < to * 2; i++) s += (double)b[i] * b[i];
  return (float)sqrt(s / ((to - from) * 2));
}

int main(int argc, char** argv) {
  synth::Engine e(SR);
  std::vector<int16_t> out;
  auto run = [&](float seconds) {
    size_t n = (size_t)(seconds * SR), at = out.size() / 2;
    out.resize(out.size() + n * 2);
    for (size_t i = 0; i < n; i += 64) e.render(&out[(at + i) * 2], (int)std::min<size_t>(64, n - i));
  };

  // 1. Silence before anything is played.
  run(0.1f);
  assert(rms(out, 0, SR / 10) == 0);

  // 2. A held note sounds, and stops after release.
  e.noteOn(60, 100);
  run(0.5f);
  int start = SR / 10;
  assert(rms(out, start, start + SR / 2) > 1000);
  e.noteOff(60);
  run(1.5f);  // default release is short
  int end = out.size() / 2;
  assert(rms(out, end - SR / 10, end) < 5);
  assert(e.activeVoices() == 0);

  // 3. Sustain keeps a released note alive until sustain is let go.
  e.setSustain(true);
  e.noteOn(64, 100);
  run(0.1f);
  e.noteOff(64);
  run(0.5f);
  assert(e.activeVoices() == 1);
  e.setSustain(false);
  run(1.5f);
  assert(e.activeVoices() == 0);

  // 4. More notes than Voices steals the oldest instead of crashing or going silent.
  for (int n = 0; n < 12; n++) e.noteOn(48 + n, 90);
  run(0.3f);
  assert(e.activeVoices() == synth::kVoices);
  for (int n = 0; n < 12; n++) e.noteOff(48 + n);
  run(1.5f);

  // 5. Every Kit sound makes noise and dies away.
  for (int p = 0; p < synth::kKit; p++) {
    int at = out.size() / 2;
    e.drum(p, 120);
    run(0.6f);
    assert(rms(out, at, at + SR / 20) > 300);
  }
  end = out.size() / 2;
  assert(rms(out, end - SR / 20, end) < 5);

  // 6. Demo: each waveform plays an arpeggio with a beat.
  const int arp[] = {60, 64, 67, 72, 67, 64};
  for (int w = 0; w < 4; w++) {
    e.setKnob(synth::WAVE, w / 3.0f);
    e.setKnob(synth::CUTOFF, 0.45f + 0.15f * w);
    for (int i = 0; i < 6; i++) {
      if (i % 2 == 0) e.drum(0, 110);
      else e.drum(2, 90);
      e.noteOn(arp[i], 100);
      run(0.18f);
      e.noteOff(arp[i]);
      run(0.07f);
    }
  }
  run(1.0f);

  // Write a 16-bit stereo WAV.
  const char* path = argc > 1 ? argv[1] : "demo.wav";
  FILE* f = fopen(path, "wb");
  uint32_t data = out.size() * 2, riff = 36 + data, fmt = 16, rate = SR, byteRate = SR * 4;
  uint16_t pcm = 1, ch = 2, align = 4, bits = 16;
  fwrite("RIFF", 1, 4, f); fwrite(&riff, 4, 1, f); fwrite("WAVEfmt ", 1, 8, f);
  fwrite(&fmt, 4, 1, f); fwrite(&pcm, 2, 1, f); fwrite(&ch, 2, 1, f); fwrite(&rate, 4, 1, f);
  fwrite(&byteRate, 4, 1, f); fwrite(&align, 2, 1, f); fwrite(&bits, 2, 1, f);
  fwrite("data", 1, 4, f); fwrite(&data, 4, 1, f); fwrite(out.data(), 2, out.size(), f);
  fclose(f);
  printf("all checks passed, wrote %s (%.1f s)\n", path, out.size() / 2.0 / SR);
}
