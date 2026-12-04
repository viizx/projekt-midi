// Synth engine: 8 polyphonic Voices (oscillator -> filter -> envelope) + 8-sound drum Kit.
// Plain C++ with no Arduino dependencies, so test/synth_test.cpp can run it on a computer.
#pragma once
#include <math.h>
#include <stdint.h>

namespace synth {

constexpr int kVoices = 8;
constexpr int kKit = 8;
constexpr float kPi = 3.14159265f;

// Patch values, each 0..1, set straight from the 8 Knobs.
enum Knob { WAVE, CUTOFF, RESONANCE, ATTACK, DECAY, SUSTAIN, RELEASE, VOLUME };

struct Voice {
  uint8_t note = 0;
  bool gate = false;    // key held
  float vel = 0, phase = 0, inc = 0;
  float env = 0;
  int stage = 0;        // 0 idle, 1 attack, 2 decay/sustain, 3 release
  uint32_t age = 0;     // for voice stealing
  float ic1 = 0, ic2 = 0;  // filter state
};

struct Drum {
  float env = 0, decay = 0, phase = 0, freq = 0, fEnd = 0, fDecay = 0, tone = 0, noise = 0, vel = 0, prev = 0;
  bool hp = false;
};

// One preset per Pad: start Hz, end Hz, pitch fall time (s), amp decay (s), tone mix, noise mix, high-pass noise.
struct DrumPreset { float f0, f1, fall, decay, tone, noise; bool hp; };
constexpr DrumPreset kPresets[kKit] = {
    {150, 45, 0.05f, 0.40f, 1.0f, 0.00f, false},   // kick
    {220, 180, 0.03f, 0.18f, 0.4f, 0.70f, false},  // snare
    {0, 0, 1, 0.05f, 0.0f, 0.60f, true},           // closed hat
    {0, 0, 1, 0.35f, 0.0f, 0.50f, true},           // open hat
    {0, 0, 1, 0.12f, 0.0f, 0.90f, false},          // clap
    {120, 80, 0.10f, 0.30f, 1.0f, 0.05f, false},   // low tom
    {200, 140, 0.10f, 0.25f, 1.0f, 0.05f, false},  // high tom
    {800, 800, 1, 0.08f, 0.8f, 0.00f, false},      // cowbell-ish blip
};

class Engine {
 public:
  explicit Engine(float sampleRate) : sr_(sampleRate) {
    const float defaults[8] = {0.0f, 0.6f, 0.2f, 0.0f, 0.3f, 0.7f, 0.3f, 0.7f};
    for (int i = 0; i < 8; i++) knob_[i] = defaults[i];
  }

  void setKnob(int i, float v) { knob_[i] = v < 0 ? 0 : v > 1 ? 1 : v; }
  void setPitchBend(float semitones) { bend_ = powf(2.0f, semitones / 12.0f); }
  void setSustain(bool on) {
    sustain_ = on;
    if (!on)
      for (Voice& v : voice_)
        if (!v.gate && v.stage && v.stage < 3) v.stage = 3;
  }

  void noteOn(uint8_t note, uint8_t vel) {
    Voice* v = &voice_[0];
    for (Voice& c : voice_) {  // reuse same note, else idle voice, else oldest
      if (c.stage && c.note == note) { v = &c; break; }
      if (!c.stage && v->stage) v = &c;
      else if (c.stage && v->stage && c.age < v->age) v = &c;
    }
    v->note = note;
    v->vel = vel / 127.0f;
    v->gate = true;
    v->stage = 1;
    v->age = ++clock_;
    v->inc = 440.0f * powf(2.0f, (note - 69) / 12.0f) / sr_;
  }

  void noteOff(uint8_t note) {
    for (Voice& v : voice_)
      if (v.gate && v.note == note) {
        v.gate = false;
        if (!sustain_) v.stage = 3;
      }
  }

  void drum(int pad, uint8_t vel) {
    const DrumPreset& p = kPresets[pad % kKit];
    Drum& d = drum_[pad % kKit];
    d.env = 1;
    d.vel = vel / 127.0f;
    d.decay = timeCoef(p.decay);
    d.fDecay = timeCoef(p.fall);
    d.freq = p.f0;
    d.fEnd = p.f1;
    d.tone = p.tone;
    d.noise = p.noise;
    d.hp = p.hp;
    d.phase = 0;
  }

  int activeVoices() const {
    int n = 0;
    for (const Voice& v : voice_) n += v.stage != 0;
    return n;
  }

  // Interleaved stereo int16, mono content in both channels.
  void render(int16_t* lr, int frames) {
    // Per-block values from the Patch.
    const int wave = (int)(knob_[WAVE] * 3.99f);  // saw, square, triangle, sine
    const float fc = 60.0f * powf(150.0f, knob_[CUTOFF]);  // 60 Hz .. 9 kHz
    const float g = tanf(kPi * fminf(fc, sr_ * 0.45f) / sr_);
    const float k = 2.0f - 1.9f * knob_[RESONANCE];
    const float a1 = 1 / (1 + g * (g + k)), a2 = g * a1, a3 = g * a2;
    const float att = 1.0f / (sr_ * (0.002f + 2.0f * knob_[ATTACK] * knob_[ATTACK]));
    const float dec = timeCoef(0.02f + 2.0f * knob_[DECAY] * knob_[DECAY]);
    const float rel = timeCoef(0.02f + 3.0f * knob_[RELEASE] * knob_[RELEASE]);
    const float sus = knob_[SUSTAIN];
    const float vol = knob_[VOLUME] * knob_[VOLUME];

    for (int i = 0; i < frames; i++) {
      float mix = 0;
      for (Voice& v : voice_) {
        if (!v.stage) continue;
        if (v.stage == 1) { v.env += att; if (v.env >= 1) { v.env = 1; v.stage = 2; } }
        else if (v.stage == 2) v.env = sus + (v.env - sus) * dec;
        else { v.env *= rel; if (v.env < 1e-4f) { v.stage = 0; v.env = 0; continue; } }

        const float inc = v.inc * bend_;
        v.phase += inc;
        if (v.phase >= 1) v.phase -= 1;
        float x;
        switch (wave) {
          case 0: x = 2 * v.phase - 1 - blep(v.phase, inc); break;
          case 1: x = (v.phase < 0.5f ? 1.0f : -1.0f) + blep(v.phase, inc) - blep(fmodf(v.phase + 0.5f, 1), inc); break;
          case 2: x = 4 * fabsf(v.phase - 0.5f) - 1; break;
          default: x = sinf(2 * kPi * v.phase);
        }
        // Zero-delay-feedback state variable low-pass: stable at any cutoff.
        const float v3 = x - v.ic2, v1 = a1 * v.ic1 + a2 * v3, v2 = v.ic2 + a2 * v.ic1 + a3 * v3;
        v.ic1 = 2 * v1 - v.ic1;
        v.ic2 = 2 * v2 - v.ic2;
        mix += v2 * v.env * v.vel;
      }
      mix *= 0.25f;  // headroom for 8 voices

      for (Drum& d : drum_) {
        if (d.env < 1e-4f) continue;
        d.freq = d.fEnd + (d.freq - d.fEnd) * d.fDecay;
        d.phase += d.freq / sr_;
        if (d.phase >= 1) d.phase -= 1;
        float n = noise();
        if (d.hp) { const float h = n - d.prev; d.prev = n; n = h; }
        mix += (d.tone * sinf(2 * kPi * d.phase) + d.noise * n) * d.env * d.vel * 0.5f;
        d.env *= d.decay;
      }

      float s = tanhf(mix * vol * 1.5f);  // soft clip instead of wrapping
      int16_t o = (int16_t)(s * 32000);
      lr[2 * i] = lr[2 * i + 1] = o;
    }
  }

 private:
  // Per-sample multiplier that decays to -60 dB in `seconds`.
  float timeCoef(float seconds) const { return expf(-6.9f / (seconds * sr_)); }

  // PolyBLEP: removes most aliasing from saw and square edges.
  static float blep(float t, float dt) {
    if (t < dt) { t /= dt; return t + t - t * t - 1; }
    if (t > 1 - dt) { t = (t - 1) / dt; return t * t + t + t + 1; }
    return 0;
  }

  float noise() {
    seed_ = seed_ * 1664525u + 1013904223u;
    return (int32_t)seed_ / 2147483648.0f;
  }

  float sr_;
  float knob_[8];
  float bend_ = 1;
  bool sustain_ = false;
  uint32_t clock_ = 0, seed_ = 22222;
  Voice voice_[kVoices];
  Drum drum_[kKit];
};

}  // namespace synth
