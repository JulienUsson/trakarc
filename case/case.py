import sys
from pathlib import Path
import cadquery as cq

FACE, WALL, LID = 1.9, 1.2, 1.2
DEV_W, DEV_L, DEV_T, STEP_T, STEP_Y = 24, 48, 13.5, 11.15, 41
END, DEV_Y0 = 48.4, 0.2
SIDE_GAP, FLANGE = 2.15, 0.8
HALF_W = DEV_W / 2 + SIDE_GAP
OUT_W = HALF_W + WALL
LID_Z = FACE + DEV_T + 0.1
HEIGHT = LID_Z + LID
LID_BOTTOM_W, LID_TOP_W, LID_GAP = 13.85, 13.05, 0.15
PLATE_Z, PLATE, LATCH_Y = HEIGHT + 0.15, 1, 39.5
KEY_Y0, KEY_Y1, KEY_Z0, KEY_Z1 = 12.7, 41.7, FACE + 2.6, FACE + 10
BUTTONS = {"B": (15.7, 3.6, 6), "C": (38.5, 5.8, 8.6)}
NUB_GAP, NUB_W = 0.1, 3.4
INDEX, PALM, PAD_L = 2.6, 1.3, 14
HANDS = {"droitier": ("C", "B"), "gaucher": ("B", "C")}
SKIN, FRONT_OUT, FRONT_PAD, FRONT_GAP = 0.6, 2.3, 0, 0.1
FRONT_X, FRONT_Y0, FRONT_Y1 = 6.3, 34.3, 41.1
CLIP_W, CLIP_T, CLIP_GAP, CLIP_END = 14, 2, 4, 41
NECK_Y0, NECK_Y1, FOOT_Y0, FOOT_Y1, FOOT_T = 5, 12, 2.5, 15, 1.05


def block(x0, x1, y0, y1, z0, z1):
    return cq.Workplane("XY").box(x1 - x0, y1 - y0, z1 - z0, centered=False).translate((x0, y0, z0))


def side(sx, x0, x1, *rest):
    return block(*sorted((sx * x0, sx * x1)), *rest)


def window(x0, x1, y0, y1):
    return (cq.Workplane("XY").rect(x1 - x0 + 2 * FACE, y1 - y0 + 2 * FACE).workplane(offset=FACE)
            .rect(x1 - x0, y1 - y0).loft().translate(((x0 + x1) / 2, (y0 + y1) / 2, 0)))


def outline():
    return block(-OUT_W, OUT_W, -WALL, END + WALL, 0, HEIGHT).edges("|Z").fillet(4.4)


def rail(gap, y0, y1):
    b, t = LID_BOTTOM_W + gap, LID_TOP_W + gap
    r = cq.Workplane("XZ").polyline([(-b, LID_Z), (b, LID_Z), (t, HEIGHT), (-t, HEIGHT)]).close().extrude(-(y1 - y0))
    return r.translate((0, y0, 0)).intersect(block(-20, 20, y0, y1 + 9, 0, 30).edges("|Z and <Y").chamfer(3))


def shell():
    s = outline().faces("<Z").edges().chamfer(0.8)
    s = s.cut(block(-HALF_W, HALF_W, 0, END, FACE, LID_Z).edges("|Z").fillet(3.2))
    s = s.cut(rail(LID_GAP, 0, END + WALL + 1))
    s = s.cut(block(-LID_TOP_W - LID_GAP, LID_TOP_W + LID_GAP, 3, END + 5, HEIGHT - 0.01, HEIGHT + 1))
    for sx in (-1, 1):
        for y0, y1 in ((3.5, 10), (44, 45)):
            s = s.union(side(sx, 12.15, HALF_W + 0.3, y0, y1, FACE - 0.3, FACE + 10))
        s = s.cut(side(sx, HALF_W - 0.1, OUT_W + 1, KEY_Y0 - 0.2, KEY_Y1 + 0.2, KEY_Z0 - 0.2, KEY_Z1 + 0.2))
    s = s.cut(window(-7.7, 7.7, 3.4, 29))
    s = s.cut(block(-FRONT_X - 0.25, FRONT_X + 0.25, FRONT_Y0 - 0.25, FRONT_Y1 + 0.25, -1, FACE + 1))
    s = s.cut(block(-FRONT_X - 1.2, FRONT_X + 1.2, FRONT_Y0 - 1.2, FRONT_Y1 + 1.2, SKIN, FACE + 1))
    s = s.cut(block(-6.9, 6.9, END - 0.4, END + WALL + 1, -1, FACE + 11.8))
    return s.cut(block(-4, 4, END + 0.5, END + WALL + 1, LID_Z - 0.7, LID_Z + 1))


def lid():
    s = rail(0, 0.15, END + WALL).intersect(outline())
    s = s.union(block(-LID_TOP_W, LID_TOP_W, 3.5, END + WALL, HEIGHT - 0.1, PLATE_Z + 0.1).intersect(
        outline().translate((0, 0, 1))))
    plate = block(-OUT_W, OUT_W, -WALL, END + WALL, PLATE_Z, PLATE_Z + PLATE).edges("|Z").fillet(4.4)
    s = s.union(plate.faces(">Z").edges().chamfer(0.6))
    s = s.cut(block(-5.7, 5.7, LATCH_Y, END + 5, 0, PLATE_Z))
    for sx in (-1, 1):
        s = s.cut(side(sx, 5, 5.7, LATCH_Y, END + 5, 0, 30))
    return s.union(tooth())


def clip_lid():
    x, g = CLIP_W / 2 + 0.15, 0.15
    s = lid().cut(block(-x, x, NECK_Y0 - g, NECK_Y1 + g, 0, 30))
    return s.cut(block(-x, x, FOOT_Y0 - g, FOOT_Y1 + g, 0, LID_Z + FOOT_T + 0.15))


def clip():
    top, low, high = PLATE_Z + PLATE, LID_Z + 0.05, PLATE_Z + PLATE + CLIP_GAP
    out = high + CLIP_T
    arm = [(NECK_Y0, low), (NECK_Y0, out - 2), (NECK_Y0 + 2, out), (CLIP_END - 6, out), (CLIP_END, out + 2),
           (CLIP_END, high + 2), (CLIP_END - 6, top + 2), (CLIP_END - 9, top + 2), (CLIP_END - 12, high),
           (NECK_Y0 + CLIP_T + 1.5, high), (NECK_Y0 + CLIP_T, high - 1.5), (NECK_Y0 + CLIP_T, top + 1.5),
           (NECK_Y0 + CLIP_T + 1.5, top), (NECK_Y1, top), (NECK_Y1, low)]
    s = cq.Workplane("YZ").polyline(arm).close().extrude(CLIP_W / 2, both=True)
    s = s.faces("<X or >X").edges().chamfer(0.4)
    return s.union(block(-CLIP_W / 2, CLIP_W / 2, FOOT_Y0, FOOT_Y1, low, low + FOOT_T))


def tooth():
    s = block(-4.5, 4.5, END - 1.9, END - 0.15, LID_Z - 0.7, PLATE_Z + 0.1)
    return s.faces("<Z").edges("<Y").chamfer(0.7, 1.2)


def key(button, protrusion):
    y, z0, z1 = BUTTONS[button]
    base, c = HALF_W - 0.05, button == "C"
    bed, top = (KEY_Z1, KEY_Z0 - 0.9) if c else (KEY_Z0, KEY_Z1 + 0.9)
    pad_y = (KEY_Y1 - PAD_L, KEY_Y1) if c else (KEY_Y0, KEY_Y0 + PAD_L)
    s = block(0, WALL + 0.05, KEY_Y0, KEY_Y1, KEY_Z0, KEY_Z1).edges("|X").chamfer(1)
    pad = block(0, WALL + 0.05 + protrusion, *pad_y, KEY_Z0, KEY_Z1).edges("|X").chamfer(1)
    s = s.union(pad.faces(">X").edges().chamfer(0.6))
    s = s.union(block(-FLANGE, 0, KEY_Y0 - 0.9, KEY_Y1 + 0.9, *sorted((bed, top))))
    nub = block(12.1 + NUB_GAP - base, 0.4 - FLANGE, y - NUB_W / 2, y + NUB_W / 2, FACE + z0, FACE + z1)
    s = s.union(nub.faces("<X").edges(">Z" if c else "<Z").chamfer(1))
    y0 = KEY_Y0 - 0.9 if c else KEY_Y1 - 0.6
    s = s.union(block(12.05 - base, -0.4, y0, y0 + 1.5, KEY_Z0, KEY_Z1)).translate((base, 0, 0))
    return s.mirror("YZ") if c else s


def front_key():
    x, pad = FRONT_X + 0.25 - FRONT_GAP, FACE + FRONT_PAD
    y0, y1 = FRONT_Y0 - 0.25 + FRONT_GAP, FRONT_Y1 + 0.25 - FRONT_GAP
    s = block(-x, x, y0, y1, -FRONT_OUT, pad).edges("|Z").fillet(1.5)
    for sx in (-1, 1):
        s = s.cut(cq.Workplane("XZ").polyline([(sx * x, SKIN), (sx * (x - 0.12), -0.1), (sx * (x - 0.12), -9), (sx * 9, -9), (sx * 9, SKIN)])
                  .close().extrude(-60))
    for y, dy in ((y0, 0.3), (y1, -0.12)):
        s = s.cut(cq.Workplane("YZ").polyline([(y, SKIN), (y + dy, -0.8), (y + dy, -9), (y - 9 * dy, -9), (y - 9 * dy, SKIN)])
                  .close().extrude(20, both=True))
    s = s.faces("<Z").edges().chamfer(0.5)
    s = s.cut(cq.Workplane("YZ").polyline([(38.8, -FRONT_OUT), (y1 + 1, -0.4), (y1 + 1, -9), (38.8, -9)]).close()
              .extrude(20, both=True))
    s = s.union(block(-FRONT_X - 0.9, FRONT_X + 0.9, y0, 41.75, SKIN + 0.04, pad))
    s = s.faces(">Z").edges("<Y or <X or >X").chamfer(0.25)
    return s.cut(cq.Workplane("YZ").polyline([(40.2, pad), (y1 + 1, pad - 0.5), (y1 + 1, 9), (40.2, 9)]).close()
                 .extrude(20, both=True))


def stick(pressed=False):
    s = block(-12, 12, DEV_Y0, DEV_Y0 + DEV_L, FACE, FACE + DEV_T).edges("|Z").fillet(3)
    s = s.cut(block(-13, 13, DEV_Y0 + STEP_Y, 60, FACE + STEP_T, 20))
    for sx, n, z0, z1 in ((1, "B", 3, 9.9), (-1, "C", 2.5, 8.8)):
        y = BUTTONS[n][0] + DEV_Y0
        tab = side(sx, 10, 12.1, y - 2, y + 2, FACE + z0, FACE + z1)
        s = s.cut(tab) if pressed else s.union(tab)
    return s.cut(block(-7.4, 7.4, DEV_Y0 + 33.5, DEV_Y0 + 41.7, 0, FACE + 1.5)) if pressed else s


def assembly(hand="droitier"):
    index, palm = HANDS[hand]
    return {"coque": shell(), "dos": lid(), "stick": stick(), "touche_index": key(index, INDEX),
            "touche_paume": key(palm, PALM), "touche_facade": front_key(),
            "prise_usb": block(-6, 6, END, END + 25, FACE - 0.85, FACE + 6.15).edges("|Y").fillet(2.4)}


def pressed(hand):
    solids = assembly(hand)
    solids["stick"] = stick(True)
    for name, n in zip(("touche_index", "touche_paume"), HANDS[hand]):
        sx, pivot = (-1, KEY_Y0) if n == "C" else (1, KEY_Y1)
        solids[name] = solids[name].rotate((sx * 12.05, pivot, 0), (sx * 12.05, pivot, 1), -2.3)
        box = solids[name].intersect(side(sx, 0, 12, BUTTONS[n][0] - 3, BUTTONS[n][0] + 3, 0, 20)).val().BoundingBox()
        print(f"{hand} {name}: enfonce le bouton {n} de {12.1 - min(abs(box.xmin), abs(box.xmax)):.2f} mm")
    foot = (DEV_Y0 + 41.7, FACE)
    solids["touche_facade"] = solids["touche_facade"].rotate((0, *foot), (1, *foot), -6)
    print(f"touche_facade: enfonce le bouton A de {solids['touche_facade'].val().BoundingBox().zmax - FACE:.2f} mm")
    return solids


def check(label, solids):
    names = list(solids)
    for i, a in enumerate(names):
        for b in names[i + 1:]:
            v = sum(s.Volume() for s in solids[a].intersect(solids[b]).solids().vals())
            if v > 0.01:
                print(f"COLLISION {label} {a}/{b}: {v:.2f} mm3")


def main():
    out = Path(sys.argv[1]) if len(sys.argv) > 1 else Path(__file__).parent
    parts = {"coque": shell(), "dos": lid().rotate((0, 0, 0), (0, 1, 0), 180), "touche_facade": front_key().rotate((0, 0, 0), (1, 0, 0), 180),
             "dos_clip": clip_lid().rotate((0, 0, 0), (0, 1, 0), 180), "clip": clip().rotate((0, 0, 0), (0, 1, 0), 90)}
    for hand, (index, palm) in HANDS.items():
        for name, n, protrusion in (("index", index, INDEX), ("paume", palm, PALM)):
            parts[f"touche_{name}_{hand}"] = key(n, protrusion).rotate((0, 0, 0), (1, 0, 0), 0 if n == "B" else 180)
    for n, part in parts.items():
        assert part.val().isValid() and part.solids().size() == 1, n
        part = part.translate((0, 0, -part.val().BoundingBox().zmin))
        for kind in ("stl", "step"):
            (out / kind).mkdir(parents=True, exist_ok=True)
        cq.exporters.export(part, str(out / "stl" / f"{n}.stl"), tolerance=0.05, angularTolerance=0.15)
        cq.exporters.export(part, str(out / "step" / f"{n}.step"))
    for hand in HANDS:
        check(hand, assembly(hand))
        check(f"{hand} enfonce", pressed(hand))
    check("clip", {**assembly(), "dos": clip_lid(), "clip": clip()})
    for y in range(0, 50, 4):
        check(f"dos ouvert de {y} mm", {"coque": shell(), "stick": stick(), "dos": clip_lid().cut(tooth()).translate((0, y, 0)),
                                        "clip": clip().translate((0, y, 0))})
    print(f"termine {2 * OUT_W:.1f} x {END + 2 * WALL:.1f} x {PLATE_Z + PLATE:.1f} mm")


if __name__ == "__main__":
    main()
