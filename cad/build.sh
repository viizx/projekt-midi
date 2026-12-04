#!/bin/sh
# Rebuilds the SolidCraft design from midi-synth.json and exports one STL per printed Part.
# Override any parameter: ./build.sh --param key_pitch=17mm
set -e
cd "$(dirname "$0")"
C=/Applications/SolidCraft.app/Contents/MacOS/solidcraft-cli
mkdir -p out
$C run midi-synth.json --save out/midi-synth.sc --quiet "$@"
for b in "Top" "Base" "Pad Sheet" "Key Cap White" "Key Cap Black" "Button Cap" "Knob Cap" "Fit Test"; do
  f="out/$(echo "$b" | tr ' A-Z' '-a-z').stl"
  printf '{"commands":[{"command":"file.export","params":{"path":"%s","bodies":["%s"],"quality":"fine"}}]}' "$PWD/$f" "$b" \
    | $C run - --in out/midi-synth.sc --quiet
  echo "wrote $f"
done
$C snapshot --in out/midi-synth.sc --out out/iso.png --view iso --width 1400 --height 900 --no-grid >/dev/null
