// PROJEKT-MIDI firmware for Raspberry Pi Pico 2 W (arduino-pico core).
// Reads Keys, Buttons, Pads, Knobs and Joystick; plays the Synth on the Built-in Speaker
// (or a Bluetooth Speaker once paired); sends everything as USB MIDI to a Host.
//
// Arduino IDE settings (Tools menu):
//   Board: Raspberry Pi Pico 2 W
//   USB Stack: Adafruit TinyUSB
//   IP/Bluetooth Stack: IPv4 + Bluetooth
// Libraries: "MIDI Library" by Francois Best (Library Manager). BluetoothAudio and Adafruit TinyUSB ship with the core.

#include <Adafruit_TinyUSB.h>
#include <BluetoothAudio.h>
#include <I2S.h>
#include <MIDI.h>
#include "synth.h"

// ---------- Pins (the wiring guide in README.md follows this table) ----------
const uint8_t ROW_PINS[5] = {0, 1, 2, 3, 4};      // matrix rows, driven LOW one at a time
const uint8_t COL_PINS[6] = {5, 6, 7, 8, 9, 10};  // matrix columns, INPUT_PULLUP; diodes point row-ward
const uint8_t MUX_SEL[4] = {12, 13, 14, 15};      // 74HC4067 S0..S3
const uint8_t MUX_SIG = 26;                       // 74HC4067 SIG -> ADC0
const uint8_t JOY_X = 27, JOY_Y = 28;             // ADC1, ADC2
const uint8_t I2S_BCLK = 16, I2S_DATA = 18;       // MAX98357A Amp (+ optional PCM5102A Line Out); LRCK is BCLK+1 = GP17
const uint8_t AMP_SD = 19;                        // Amp SD pin: LOW mutes the Built-in Speaker

// Matrix slots: 0..24 are Keys low C to high C, then the four Buttons.
enum { OCT_DOWN = 25, OCT_UP = 26, SUSTAIN_BTN = 27, PAIR_BTN = 28, N_SWITCHES = 30 };

// ---------- Settings and calibration knobs ----------
constexpr int kSampleRate = 44100;
constexpr uint8_t kKeyChannel = 1, kPadChannel = 10;
constexpr uint8_t kBaseNote = 48;      // lowest Key = C3 at Octave Shift 0
constexpr uint8_t kKeyVelocity = 100;  // MX Switches cannot sense Velocity
constexpr uint8_t kPadNotes[8] = {36, 38, 42, 46, 39, 45, 50, 56};  // General MIDI drums, matches the Kit order
constexpr uint8_t kKnobCC[8] = {70, 71, 72, 73, 74, 75, 76, 77};
constexpr uint32_t kDebounceMs = 5;
constexpr int kPadOn = 150, kPadOff = 80, kPadMax = 3000;  // FSR thresholds on the 0..4095 ADC scale
constexpr uint32_t kPadPeakUs = 3000;  // how long to look for the peak of a hit
constexpr int kKnobHysteresis = 24;    // ADC steps a Knob must move before a new CC goes out
constexpr int kJoyDeadzone = 80;
constexpr float kBendRange = 2.0f;     // semitones

Adafruit_USBD_MIDI usbMidi;
MIDI_CREATE_INSTANCE(Adafruit_USBD_MIDI, usbMidi, MIDI);
A2DPSource a2dp;
I2S i2s(OUTPUT);
synth::Engine engine(kSampleRate);

bool switchDown[N_SWITCHES];
uint32_t switchAt[N_SWITCHES];
int8_t octave = 0;
uint8_t keyNote[25];  // note each Key started with, so Octave Shift mid-hold releases the right one

enum PadState : uint8_t { IDLE, RISING, HELD };
PadState padState[8];
int padPeak[8];
uint32_t padStart[8];

int knobFiltered[8], knobSent[8];
int joyCenterX, joyCenterY, lastBend = 0, lastMod = 0;

int readMux(uint8_t ch) {
  for (int b = 0; b < 4; b++) digitalWrite(MUX_SEL[b], (ch >> b) & 1);
  delayMicroseconds(5);  // let the mux output settle
  return analogRead(MUX_SIG);
}

void pressSwitch(int i, bool down) {
  if (i < 25) {
    if (down) {
      keyNote[i] = constrain(kBaseNote + octave * 12 + i, 0, 127);
      engine.noteOn(keyNote[i], kKeyVelocity);
      MIDI.sendNoteOn(keyNote[i], kKeyVelocity, kKeyChannel);
    } else {
      engine.noteOff(keyNote[i]);
      MIDI.sendNoteOff(keyNote[i], 0, kKeyChannel);
    }
    return;
  }
  if (i == SUSTAIN_BTN) {
    engine.setSustain(down);
    MIDI.sendControlChange(64, down ? 127 : 0, kKeyChannel);
  }
  if (!down) return;
  if (i == OCT_DOWN && octave > -3) octave--;
  if (i == OCT_UP && octave < 3) octave++;
  if (i == PAIR_BTN) {  // forget the old Speaker and pair with the first one found
    a2dp.disconnect();
    a2dp.clearPairing();
    a2dp.connect();
  }
}

void scanMatrix() {
  uint32_t now = millis();
  for (int r = 0; r < 5; r++) {
    digitalWrite(ROW_PINS[r], LOW);
    delayMicroseconds(3);
    for (int c = 0; c < 6; c++) {
      int i = r * 6 + c;
      bool down = digitalRead(COL_PINS[c]) == LOW;
      if (down != switchDown[i] && now - switchAt[i] >= kDebounceMs) {
        switchDown[i] = down;
        switchAt[i] = now;
        pressSwitch(i, down);
      }
    }
    digitalWrite(ROW_PINS[r], HIGH);
  }
}

void scanPads() {
  for (int p = 0; p < 8; p++) {
    int v = readMux(p);
    switch (padState[p]) {
      case IDLE:
        if (v > kPadOn) { padState[p] = RISING; padPeak[p] = v; padStart[p] = micros(); }
        break;
      case RISING:
        padPeak[p] = max(padPeak[p], v);
        if (micros() - padStart[p] >= kPadPeakUs) {
          uint8_t vel = constrain(map(padPeak[p], kPadOn, kPadMax, 1, 127), 1, 127);
          engine.drum(p, vel);
          MIDI.sendNoteOn(kPadNotes[p], vel, kPadChannel);
          padState[p] = HELD;
        }
        break;
      case HELD:
        if (v < kPadOff) { MIDI.sendNoteOff(kPadNotes[p], 0, kPadChannel); padState[p] = IDLE; }
        break;
    }
  }
}

void scanKnobs(bool force) {
  for (int k = 0; k < 8; k++) {
    knobFiltered[k] += (readMux(8 + k) - knobFiltered[k]) / 4;
    if (force || abs(knobFiltered[k] - knobSent[k]) > kKnobHysteresis) {
      knobSent[k] = knobFiltered[k];
      engine.setKnob(k, knobFiltered[k] / 4095.0f);
      if (!force) MIDI.sendControlChange(kKnobCC[k], knobFiltered[k] >> 5, kKeyChannel);
    }
  }
}

void scanJoystick() {
  int dx = analogRead(JOY_X) - joyCenterX, dy = analogRead(JOY_Y) - joyCenterY;
  if (abs(dx) < kJoyDeadzone) dx = 0;
  if (dy < kJoyDeadzone) dy = 0;  // only up adds Modulation
  int bend = constrain(dx * 4, -8192, 8191);
  int mod = constrain(dy / 16, 0, 127);
  if (abs(bend - lastBend) > 64 || (bend == 0) != (lastBend == 0)) {
    lastBend = bend;
    engine.setPitchBend(bend / 8192.0f * kBendRange);
    MIDI.sendPitchBend(bend, kKeyChannel);
  }
  if (mod != lastMod) { lastMod = mod; MIDI.sendControlChange(1, mod, kKeyChannel); }
}

// The I2S clock (Amp / Line Out) paces the audio; Bluetooth gets a copy when it has room.
// ponytail: the two clocks drift, so Bluetooth drops a block now and then; resample if that's audible.
void pumpAudio() {
  static int16_t block[64 * 2];
  while (i2s.availableForWrite() >= (int)sizeof(block)) {
    engine.render(block, 64);
    i2s.write((const uint8_t*)block, sizeof(block));
    if (a2dp.availableForWrite() >= (int)sizeof(block)) a2dp.write((const uint8_t*)block, sizeof(block));
  }
}

// Mute the Built-in Speaker while a Bluetooth Speaker is connected, so you don't hear the sound twice.
void onSpeakerConnect(void*, bool connected) { digitalWrite(AMP_SD, connected ? LOW : HIGH); }

void setup() {
  usbMidi.setStringDescriptor("PROJEKT-MIDI");
  MIDI.begin(MIDI_CHANNEL_OMNI);
  MIDI.turnThruOff();

  for (uint8_t p : ROW_PINS) { pinMode(p, OUTPUT); digitalWrite(p, HIGH); }
  for (uint8_t p : COL_PINS) pinMode(p, INPUT_PULLUP);
  for (uint8_t p : MUX_SEL) pinMode(p, OUTPUT);
  analogReadResolution(12);

  joyCenterX = analogRead(JOY_X);  // do not touch the Joystick while powering on
  joyCenterY = analogRead(JOY_Y);
  for (int k = 0; k < 8; k++) knobFiltered[k] = readMux(8 + k);
  scanKnobs(true);  // start with the Patch the Knobs are set to

  pinMode(AMP_SD, OUTPUT);
  digitalWrite(AMP_SD, HIGH);  // Built-in Speaker on
  i2s.setBCLK(I2S_BCLK);
  i2s.setDATA(I2S_DATA);
  i2s.setBitsPerSample(16);
  i2s.begin(kSampleRate);
  a2dp.onConnect(onSpeakerConnect);
  a2dp.begin();  // press the Pair Button to connect a Speaker; connect() scans, so it is not called here
}

void loop() {
#ifdef TINYUSB_NEED_POLLING_TASK
  TinyUSBDevice.task();
#endif
  scanMatrix();
  scanPads();
  scanKnobs(false);
  scanJoystick();
  pumpAudio();
}
