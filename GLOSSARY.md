# PROJEKT-MIDI

A small, 3D-printed MIDI Synth styled after the Teenage Engineering OP-1 (keys, a row of pads, a row of knobs, no screen). It plays its own sound through its Built-in Speaker or a Bluetooth Speaker, and also sends MIDI to a Host. This glossary sets the shared language for its design, fabrication and behaviour.

## The instrument

**Instrument**:
The complete thing this project builds: Enclosure, Controls and electronics together. It is a Synth that also sends MIDI.
_Avoid_: device, box, unit, gadget, controller

**Synth**:
An instrument that generates audio itself.
_Avoid_: controller, keyboard

**Built-in Speaker**:
The 40 mm speaker inside the Enclosure. It plays with no delay and goes quiet while a Bluetooth Speaker is connected.
_Avoid_: internal speaker, onboard speaker, speaker (on its own)

**Amp**:
The small amplifier board that drives the Built-in Speaker.
_Avoid_: amplifier module, driver, DAC

**Battery**:
The rechargeable cell inside the Enclosure that powers the Instrument without a cable. It charges whenever USB is plugged in.
_Avoid_: LiPo (that's the cell type), accu, power bank

**Power Switch**:
The slide switch on the right side that connects the Battery. With USB plugged in the Instrument runs whether it's on or off.
_Avoid_: on/off button, Button (Buttons are the four Controls)

**Bluetooth Speaker**:
An external wireless speaker or headphones the Instrument can send its audio to.
_Avoid_: output, sink, headset, speaker (on its own)

**Pairing**:
Connecting the Instrument to a Bluetooth Speaker for the first time.
_Avoid_: bonding, linking, connecting

**Line Out**:
The optional 3.5 mm wired audio output, for headphones or an external amplifier.
_Avoid_: aux, headphone out, jack

**Host**:
Whatever receives the Instrument's MIDI messages over USB: a computer, tablet or other MIDI device.
_Avoid_: PC, computer, DAW (the DAW is software running on a Host)

## Sound

**Voice**:
One currently sounding Note inside the Synth. The Synth can play several Voices at once.
_Avoid_: channel, oscillator, polyphony

**Patch**:
The current sound settings of the Synth, as set by the Knobs.
_Avoid_: preset, program, sound

**Kit**:
The set of eight drum sounds played by the Pads.
_Avoid_: drum set, sample pack, bank

## Controls

**Control**:
Any physical element the player touches.
_Avoid_: input, widget

**Key**:
A piano-style Control that plays a Note while held.
_Avoid_: button, note button

**Keybed**:
All 25 Keys together: two octaves plus the top C.
_Avoid_: keyboard (ambiguous with a computer keyboard)

**Pad**:
A soft, square, finger-drummed Control that plays a Kit sound with Velocity.
_Avoid_: drum, trigger, button

**Knob**:
A rotary Control that sets one Patch value and sends a CC.
_Avoid_: dial, rotary, pot (the Pot is the electrical part under it)

**Joystick**:
A two-axis Control: left/right is Pitch Bend, up is Modulation.
_Avoid_: thumbstick, stick

**Button**:
A Control for a function rather than a Note: Octave Down, Octave Up, Sustain and Pair.
_Avoid_: key, pad

## MIDI language

**Note**:
A musical event with a pitch number that starts when a Key or Pad is pressed and ends when it is released.
_Avoid_: tone, sound

**Velocity**:
How hard a Key or Pad was struck, carried with the Note.
_Avoid_: force, pressure, strength

**CC**:
A Control Change message carrying a continuous value, sent by Knobs and the Joystick.
_Avoid_: parameter, automation

**Channel**:
One of the 16 MIDI channels a message is addressed to. Keys use channel 1 and Pads use channel 10.
_Avoid_: track, port

**Octave Shift**:
Moving the Keybed's pitch range up or down by whole octaves.
_Avoid_: transpose (which moves by semitones)

**Sustain**:
Holding Notes after their Keys are released, for as long as the Sustain Button is held.
_Avoid_: hold, pedal, latch

## Physical build

**Enclosure**:
The full printed body of the Instrument: Top plus Base.
_Avoid_: case, housing, box, shell

**Top**:
The upper printed Part of the Enclosure: the top surface with openings for every Control, plus the side walls. It also acts as the plate that Switches clip into.
_Avoid_: faceplate, top plate, lid, panel ("plate" means the printer's build plate)

**Base**:
The flat bottom Part of the Enclosure that the electronics sit on.
_Avoid_: bottom plate, tray

**Pad Sheet**:
The single soft (TPU) Part that holds all eight Pads, sitting under the Top.
_Avoid_: pad rubber, pad grid

**Cap**:
The printed piece the player actually touches on a Key, Button or Knob.
_Avoid_: keycap (unless specifically on a Key), cover, top

**Switch**:
The mechanical keyboard switch (MX-style) under a Key or Button Cap that detects a press.
_Avoid_: button (a Button is the whole Control, not its switch)

**Pot**:
The potentiometer under a Knob Cap.
_Avoid_: knob, dial

**FSR**:
The pressure sensor under each Pad that measures how hard it is hit.
_Avoid_: piezo, pressure pad

**Part**:
One separately printed piece.
_Avoid_: print, piece, model (a model is the CAD design, not the printed object)
