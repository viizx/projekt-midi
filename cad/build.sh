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

# Assembly: assembly.json places every Part and stand-ins for the bought parts on top of the design
python3 assembly.py assembly.json
$C run assembly.json --in out/midi-synth.sc --save out/assembly.sc --quiet "$@"
for press in 0 1; do  # fit check, keys up and keys held down
  echo "fit check, press=$press:"
  echo '{"commands":[{"command":"inspect.interference","params":{}}]}' \
    | $C run - --in out/assembly.sc --param press=$press --results 2>/dev/null | python3 assembly.py --check || fit_failed=1
done
n() { p=$1; shift; for i in "$@"; do printf '"%s%s",' "$p" "$i"; done; }
CAPS="$(n 'Key Cap White ' 1 2 3 4 5 6 7 8 9 10 11 12 13 14)$(n 'Key Cap Black ' 16 17 18 19 20 21 22 23 24)$(n 'Button Cap ' 26 27 28)$(n 'Knob Cap ' 1 2 3 4 5 6 7)\"Key Cap White\",\"Key Cap Black\",\"Button Cap\",\"Knob Cap\","
ONTOP="$(n 'Slider ' 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20 21 22 23 24 25 26 27 28 29)$(n 'Switch ' 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20 21 22 23 24 25 26 27 28 29)$(n 'Pot ' 1 2 3 4 5 6 7 8)\"Joystick\",\"Speaker\",\"Power Switch\","
ONBASE="$(n 'FSR ' 1 2 3 4 5 6 7 8)\"Pico 2 W\",\"USB Plug\",\"Perfboard\",\"Mux\",\"Resistors\",\"Amp\",\"LiPo\",\"Charger\","
SCREWS="$(n 'Screw ' 1 2 3 4)"
step() { # step NAME "BODIES TO HIDE," [snapshot options]
  out=$1; hide=$2; shift 2
  printf '{"commands":[{"command":"solid.remove","params":{"bodies":[%s]}}]}' "${hide%,}" > out/.step.json
  [ -n "$hide" ] || echo '{"commands":[]}' > out/.step.json
  $C snapshot out/.step.json --in out/assembly.sc --out "out/$out.png" --width 1400 --height 1000 --no-grid --no-axes "$@" >/dev/null
  sips -c 660 980 "out/$out.png" >/dev/null
  echo "wrote out/$out.png"
}
step step-1-base "\"Top\",\"Pad Sheet\",$ONTOP$CAPS$SCREWS" --view iso
step step-2-pad-sheet "\"Top\",$ONTOP$CAPS$SCREWS" --view iso
step step-3-top-underside "\"Base\",\"Pad Sheet\",$ONBASE$CAPS$SCREWS" --camera '{"target":[125,62,20],"yaw":0.8,"pitch":-0.75,"distance":480}'
step step-4-assembled "" --view iso
rm out/.step.json
$C snapshot --in out/assembly.sc --out out/section.png --section y=62,flip --camera '{"target":[125,62,14],"yaw":0,"pitch":0.15,"distance":200}' --width 1400 --height 600 --no-grid --no-axes >/dev/null
sips -c 400 1150 out/section.png >/dev/null
echo "wrote out/section.png"
$C snapshot --in out/assembly.sc --out out/right-side.png --camera '{"target":[250,70,8],"yaw":-0.3,"pitch":0.2,"distance":110}' --width 1000 --height 500 --no-grid --no-axes >/dev/null
echo "wrote out/right-side.png"
$C snapshot assembly.json --in out/midi-synth.sc --param explode=1 --out out/exploded.png --view iso --width 1400 --height 1400 --no-grid --no-axes --body Top:opacity=0.3 >/dev/null
sips -c 1200 960 out/exploded.png >/dev/null
echo "wrote out/exploded.png"
[ -z "$fit_failed" ] || { echo "parts clash, see above"; exit 1; }
