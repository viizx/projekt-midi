"""Writes assembly.json: every printed Part in place plus the bought parts at datasheet size.

    python3 assembly.py assembly.json   (build.sh does this)

The bought parts are added as SolidCraft User Parameters (Modify > Change Parameters), so a
measured part only needs its number changed. Sources:
  Pico 2 W     Raspberry Pi Pico 2 W datasheet, fig. 3: 51 x 21 x 1 mm, USB overhang 1.3 mm
  MX switch    Cherry MX2A datasheet: 15.63 x 15.63, 18.5 mm tall, 4 mm travel;
               deskthority cross-mount table: stem 3.7 mm, cross 4 x 1.3 / 1.1 mm
  WH148 pot    KLS4-WH148 datasheet + seller drawing: body 16.3, depth 7.2, M7 bushing,
               L15 shaft measured from the mounting face, knurl 7, terminals 20 + 4.5 mm
  FSR402       Interlink: 18.3 mm disc, 0.46 mm, 56 mm long with the tail
  KY-023       NO DRAWING FOUND: sellers say 34 x 26 mm and 26-32 mm tall. MEASURE yours.
  LiPo         EFASO 603450 listing: 50 x 34 x 6 mm with its protection board
  TP4056       seller listings: 28 x 17.3 mm board, 4.9 mm tall with the USB-C socket
  SS12D00      C&K SS drawing: body 9 x 3.6 x 3.5, lever 1.5 mm, travel 2; clone listing 8.8 x 4.2 x 3.8,
               G5 = lever 5 mm above the cover
"""
import json, sys

if sys.argv[1] == "--check":  # filters `inspect.interference` results read from stdin
    EXPECTED = {("Screw", "Top"): 20, ("Knob", "Pot"): 8}  # self-tapping threads; Knob Cap 5.9 mm hole on a 6 mm knurl (mm3)
    bad = []
    for i in json.load(sys.stdin)[0]["interferences"]:
        pair = tuple(sorted([i["a"].split(" ")[0], i["b"].split(" ")[0]]))
        if i["volume_mm3"] > EXPECTED.get(pair, 0.01):
            bad.append(f"  CLASH {i['a']} x {i['b']}: {i['volume_mm3']:.1f} mm3 at {[round(v, 1) for v in i['center']]}")
    print("\n".join(bad) or "  no clashes")
    sys.exit(1 if bad else 0)

C = []
def cmd(c, **p): C.append({"command": c, "params": p})
def param(name, expr, comment=""):
    cmd("parameters.add", name=name, expression=expr, comment=comment)
def shape(kind, body, base, size, name=None, join=False, axis="Z"):
    p = dict(corner=base, length=size[0], width=size[1], height=size[2]) if kind == "box" else \
        dict(base=base, axis=axis, diameter=size[0], height=size[1])
    if name: p["name"] = name
    if join: p.update(operation="join", targets=[body])
    else: p["body_name"] = body
    cmd("solid.box" if kind == "box" else "solid.cylinder", **p)
def box(body, x, y, z, l, w, h, **k): shape("box", body, [x, y, z], (l, w, h), **k)
def cyl(body, x, y, z, d, h, **k): shape("cyl", body, [x, y, z], (d, h), **k)
def cut(body, x, y, z, l, w, h):
    cmd("solid.box", operation="cut", targets=[body], corner=[x, y, z], length=l, width=w, height=h)
def color(bodies, c): cmd("appearance.assign", bodies=bodies, color=c)
def up(z, layer): return f"{z} + explode * {layer}"

cmd("parameters.add", name="explode", expression="0", unit="none", comment="0 = assembled, 1 = exploded view")
cmd("parameters.add", name="press", expression="0", unit="none", comment="1 = every Key and Button held down")
param("mx_above", "6.6 mm", "MX: plate top to housing top")
param("mx_below", "5 mm", "MX: plate top to housing bottom")
param("mx_stem", "3.7 mm", "MX: cross stem above the housing")
param("mx_travel", "4 mm")
param("pot_d", "16.3 mm", "WH148 body")
param("pot_depth", "7.2 mm", "WH148: mounting face to back")
param("pot_bush", "7 mm", "WH148: M7 bushing length")
param("pot_shaft", "15 mm", "WH148 L15: shaft end above the mounting face")
param("pot_lug", "11.9 mm", "WH148: centre to end of terminal board")
param("nut_t", "2.5 mm", "M7 nut + washer")
param("pico_z", "2 mm", "Pico 2 W foam tape thickness; lifts the USB plug clear of the Base")
param("plug_w", "10.6 mm", "Micro-USB plug moulding; MEASURE your cable")
param("plug_h", "7.6 mm")
param("joy_pcb_t", "1.6 mm")
param("joy_body", "20 mm", "KY-023 gimbal frame footprint. MEASURE")
param("joy_body_h", "11 mm", "KY-023 frame height above the PCB. MEASURE")
param("joy_total", "32 mm", "KY-023 PCB bottom to cap top. MEASURE")
param("joy_cap_d", "24 mm", "KY-023 thumb cap. MEASURE")
param("joy_cap_h", "10 mm")
param("spk_depth", "5 mm", "Speaker frame to back of magnet; check the one you buy")
param("fsr_d", "18.3 mm")
param("lipo_l", "50 mm", "LiPo cell incl. protection board; check the one you buy")
param("lipo_w", "34 mm")
param("lipo_t", "6 mm")
param("chg_l", "28 mm", "TP4056 charger board")
param("chg_w", "17.3 mm")
param("pwr_lever", "5 mm", "SS12D00G5 lever above the switch cover")

L = dict(screw="-40 mm", fsr="30 mm", pad="60 mm", top="110 mm", sw="150 mm", cap="190 mm")
PRESS = "- press * mx_travel"
cmd("solid.remove", bodies=["Fit Test"])
cmd("solid.move", bodies=["Top"], translate=[0, 0, f"explode * {L['top']}"])
cmd("solid.move", bodies=["Pad Sheet"], translate=[0, 0, f"explode * {L['pad']}"])

# --- Switches (fixed housing + diode) and Sliders (moving stem), with their Caps on top
black = [0, 1, 3, 4, 5, 7, 8, 10, 11, 12]
keys = [(f"key_x0 + {i} * key_pitch", "white_y", "Key Cap White", "20 mm") for i in range(15)]
keys += [(f"key_x0 + key_pitch / 2 + {i} * key_pitch", "black_y", "Key Cap Black", "60 mm") for i in black]
keys += [(f"btn_x0 + {i} * btn_pitch", "btn_y0", "Button Cap", "95 mm") for i in range(4)]
sw, sl = [], []
for n, (x, y, cap, cy) in enumerate(keys):
    b, s = f"Switch {n + 1}", f"Slider {n + 1}"; sw.append(b); sl.append(s)
    z = lambda e: up(e, L["sw"])
    box(b, f"{x} - 7 mm", f"{y} - 7 mm", z("case_h - mx_below"), "14 mm", "14 mm", "mx_below")
    box(b, f"{x} - 7.815 mm", f"{y} - 7.815 mm", z("case_h"), "15.63 mm", "15.63 mm", "mx_above", join=True)
    cut(b, f"{x} - 3.6 mm", f"{y} - 3.6 mm", z("case_h - mx_below + 0.5 mm"), "7.2 mm", "7.2 mm", "mx_below + mx_above")
    cyl(b, x, y, z("case_h - mx_below - 3.3 mm"), "4 mm", "3.3 mm", join=True)                    # centre post
    cyl(b, f"{x} - 3.81 mm", f"{y} + 2.54 mm", z("case_h - mx_below - 3.3 mm"), "1.5 mm", "3.3 mm", join=True)  # pins
    cyl(b, f"{x} + 2.54 mm", f"{y} + 5.08 mm", z("case_h - mx_below - 3.3 mm"), "1.5 mm", "3.3 mm", join=True)
    shape("cyl", b, [f"{x} - 3.81 mm", f"{y} + 0.5 mm", z("case_h - mx_below - 4.5 mm")], ("1.85 mm", "3.9 mm"), join=True, axis="Y")  # 1N4148
    sz = lambda e: up(f"{e} {PRESS}", L["sw"])
    box(s, f"{x} - 3.4 mm", f"{y} - 3.4 mm", sz("case_h + mx_above - mx_travel - 0.5 mm"), "6.8 mm", "6.8 mm", "mx_travel + 0.5 mm")
    box(s, f"{x} - 2 mm", f"{y} - 0.65 mm", sz("case_h + mx_above"), "4 mm", "1.3 mm", "mx_stem", join=True)
    box(s, f"{x} - 0.55 mm", f"{y} - 2 mm", sz("case_h + mx_above"), "1.1 mm", "4 mm", "mx_stem", join=True)
    p = dict(bodies=[cap], translate=[f"{x} - cap_x", f"{y} - {cy}", up(f"case_h + mx_above {PRESS}", L["cap"])])
    if n + 1 < len(keys) and keys[n + 1][2] == cap: p.update(copy=True, body_name=f"{cap} {n + 1}")
    cmd("solid.move", **p)

# --- Pots in one row, terminals facing the front (toward the Pads; at the back the last one hits a screw boss)
pots = []
face = "case_h - top_t"
z = lambda e: up(e, L["top"])
for i in range(8):
    x, y = f"knob_x0 + {i} * knob_pitch", "knob_y0"
    b = f"Pot {i + 1}"; pots.append(b)
    cyl(b, x, y, z(f"{face} - pot_depth"), "pot_d", "pot_depth")
    box(b, f"{x} - 6 mm", f"{y} - pot_lug - 4.5 mm", z(f"{face} - pot_depth"), "12 mm", "pot_lug + 4.5 mm - pot_d / 2 + 1 mm", "1.5 mm", join=True)
    cyl(b, x, y, z(face), "7 mm", "pot_bush", join=True)
    cyl(b, x, y, z("case_h"), "11 mm", "nut_t", join=True)
    cyl(b, x, y, z(f"{face} + pot_bush"), "6 mm", "pot_shaft - pot_bush", join=True)
    p = dict(bodies=["Knob Cap"], translate=[f"{x} - cap_x", f"{y} - 130 mm", up(f"{face} + pot_shaft - shaft_depth", L["cap"])])
    if i < 7: p.update(copy=True, body_name=f"Knob Cap {i + 1}")
    cmd("solid.move", **p)

# --- Joystick: PCB hangs from the Top's four posts, cap above the Top
jb = "case_h - top_t - joy_post_l - joy_pcb_t"
z = lambda e: up(e, L["top"])
box("Joystick", "joy_x - 17 mm", "joy_y - 13 mm", z(jb), "34 mm", "26 mm", "joy_pcb_t")
box("Joystick", "joy_x - joy_body / 2", "joy_y - joy_body / 2", z(f"{jb} + joy_pcb_t"), "joy_body", "joy_body", "joy_body_h", join=True)
cyl("Joystick", "joy_x", "joy_y", z(f"{jb} + joy_pcb_t + joy_body_h"), "16 mm", "3 mm", join=True)   # dome
cyl("Joystick", "joy_x", "joy_y", z(f"{jb} + joy_pcb_t + joy_body_h"), "5 mm", "joy_total - joy_pcb_t - joy_body_h - joy_cap_h + 0.1 mm", join=True)
cyl("Joystick", "joy_x", "joy_y", z(f"{jb} + joy_total - joy_cap_h"), "joy_cap_d", "joy_cap_h", join=True)

# --- Built-in Speaker in its ring
cyl("Speaker", "spk_x", "spk_y", up("case_h - top_t - spk_depth", L["top"]), "spk_d", "spk_depth")

# --- FSRs on their posts, tails hanging down beside the post
fsr = []
top = "case_h - top_t - pad_web_t - fsr_t"
for i in range(8):
    b = f"FSR {i + 1}"; fsr.append(b)
    x, y = f"pad_x0 + {i} * pad_pitch", "pad_y0"
    cyl(b, x, y, up(top, L["fsr"]), "fsr_d", "fsr_t")
    box(b, f"{x} - 3.5 mm", f"{y} - fsr_d / 2 - fsr_t", up(f"{top} - 12 mm", L["fsr"]), "7 mm", "fsr_t + 1 mm", "12 mm + fsr_t", join=True)  # tail, bent down

# --- On the Base
px = "case_w - wall_t - 0.3 mm - 1.3 mm - 51 mm"          # USB port 0.3 mm inside the wall
box("Pico 2 W", px, "usb_y - 10.5 mm", "pico_z", "51 mm", "21 mm", "1 mm")
box("Pico 2 W", f"{px} + 51 mm + 1.3 mm - 5.7 mm", "usb_y - 4 mm", "pico_z + 1 mm", "5.7 mm", "8 mm", "2.9 mm", join=True)  # micro USB
box("Pico 2 W", f"{px} + 20 mm", "usb_y - 3.5 mm", "pico_z + 1 mm", "7 mm", "7 mm", "1 mm", join=True)                   # RP2350
box("USB Plug", "case_w - wall_t - 0.3 mm", "usb_y - plug_w / 2", "pico_z + 1 mm + 1.45 mm - plug_h / 2", "18 mm", "plug_w", "plug_h")
box("Perfboard", "12 mm", "4 mm", "1 mm", "70 mm", "50 mm", "1.6 mm")                                     # under the Buttons and low Keys
box("Mux", "20 mm", "30 mm", "5.1 mm", "40.6 mm", "17.8 mm", "1.6 mm")                                    # on 2.5 mm header spacers
box("Mux", "35 mm", "35 mm", "6.7 mm", "10 mm", "8 mm", "1.5 mm", join=True)
for k in range(8):
    shape("cyl", "Resistors", [f"{20 + k * 7} mm", "10 mm", "3.75 mm"], ("2.3 mm", "6.3 mm"), join=k > 0, axis="Y")
box("Amp", "120 mm", "100 mm", "1 mm", "19.4 mm", "17.8 mm", "1.6 mm")                                       # behind the Pots; under the speaker it limits its depth
box("Amp", "120 mm", "110 mm", "2.6 mm", "7.6 mm", "7.6 mm", "7 mm", join=True)                              # screw terminal, behind the Pot bodies

# --- Power Switch, glued into its pocket in the right wall, lever through the slot (shown OFF)
z = lambda e: up(e, L["top"])
cover = "case_w - wall_t + pwr_pocket"
box("Power Switch", f"{cover} - 3.8 mm", "pwr_y - 4.5 mm", z("pwr_z - 2.1 mm"), "3.8 mm", "9 mm", "4.2 mm")
box("Power Switch", cover, "pwr_y - 1.75 mm", z("pwr_z - 0.75 mm"), "pwr_lever", "1.5 mm", "1.5 mm", join=True)
for dy in ("- 2.5 mm", "", "+ 2.5 mm"):
    box("Power Switch", f"{cover} - 6.8 mm", f"pwr_y {dy} - 0.4 mm", z("pwr_z - 0.25 mm"), "3 mm", "0.8 mm", "0.5 mm", join=True)

# --- Battery under the Keys, charger beside it (1 mm foam tape)
box("LiPo", "150 mm", "6 mm", "1 mm", "lipo_l", "lipo_w", "lipo_t")
box("Charger", "205 mm", "28 mm", "1 mm", "chg_l", "chg_w", "1.2 mm")
box("Charger", "204.4 mm", "28 mm + chg_w / 2 - 4.5 mm", "2.2 mm", "7.4 mm", "9 mm", "3.3 mm", join=True)   # USB-C socket
box("Charger", "216 mm", "31 mm", "2.2 mm", "5 mm", "4 mm", "1.5 mm", join=True)                              # TP4056 chip

# --- Screws from below into the Top's bosses
scr = []
for x in ["boss_in", "case_w - boss_in"]:
    for y in ["boss_in", "case_d - boss_in"]:
        b = f"Screw {len(scr) + 1}"; scr.append(b)
        cyl(b, x, y, up("-base_t - 2 mm", L["screw"]), "5.5 mm", "2 mm")
        cyl(b, x, y, up("-base_t", L["screw"]), "3 mm", "8 mm", join=True)

color(["Top", "Base"], "#c9ccd1")                      # light grey slab
color(["Pad Sheet"], "#2b2d31")
color(sw, "#7a1f27"); color(sl, "#e0353f")
color([f"Key Cap White {n + 1}" for n in range(14)] + ["Key Cap White"], "#f2f0ea")
color([f"Key Cap Black {n + 1}" for n in range(15, 24)] + ["Key Cap Black"], "#2b2d31")
color([f"Button Cap {n + 1}" for n in range(25, 28)] + ["Button Cap"], "#2b2d31")
KNOB = ["#2f6fd6", "#2fa84f", "#f0f0f0", "#f26b2a"]  # blue, green, white, orange, twice
for n in range(8): color([f"Knob Cap {n + 1}" if n < 7 else "Knob Cap"], KNOB[n % 4])
color(pots, "#8a8f99"); color(["Joystick"], "#2b6cb0"); color(["Speaker"], "#555a63")
color(fsr, "#c9a227"); color(["Pico 2 W"], "#2f855a"); color(["USB Plug"], "#9aa0a6")
color(["Perfboard"], "#b7894a"); color(["LiPo"], "#8fa3b8"); color(["Charger"], "#1f4e9c"); color(["Power Switch"], "#222428"); color(["Mux", "Amp"], "#6b46c1"); color(["Resistors"], "#4a90d9")
color(scr, "#c0c0c0")
open(sys.argv[1], "w").write('{\n  "commands": [\n' + ",\n".join("    " + json.dumps(c, ensure_ascii=False) for c in C) + "\n  ]\n}\n")
