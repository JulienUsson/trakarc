import sys
from pathlib import Path
import cadquery as cq

FACE, WALL = 1.2, 1.2
DEV_W, DEV_L, DEV_T, STEP_T, STEP_Y = 24, 48, 13.5, 11.15, 41
END, DEV_Y0 = 48.4, 0.2
SIDE_GAP = 1.6
HALF_W = DEV_W / 2 + SIDE_GAP
HEIGHT = FACE + DEV_T + 0.1
LIP = 1
KEY_Y0, KEY_Y1, KEY_Z0, KEY_Z1 = 12.7, 41.7, FACE + 2.6, FACE + 10
BUTTON_B, BUTTON_C = 15.8, 38.6
FLANGE = 1


def block(x0, x1, y0, y1, z0, z1):
    return cq.Workplane("XY").box(x1 - x0, y1 - y0, z1 - z0, centered=False).translate((x0, y0, z0))


def window(x0, x1, y0, y1):
    return (cq.Workplane("XY").rect(x1 - x0 + 2 * FACE, y1 - y0 + 2 * FACE).workplane(offset=FACE)
            .rect(x1 - x0, y1 - y0).loft().translate(((x0 + x1) / 2, (y0 + y1) / 2, 0)))


def shell():
    w = HALF_W + WALL
    s = block(-w, w, -WALL, END + WALL, 0, HEIGHT).edges("|Z").fillet(4.4).faces("<Z").edges().chamfer(0.8)
    s = s.cut(block(-HALF_W, HALF_W, 0, END, FACE, HEIGHT + 1).edges("|Z").fillet(3.2))
    for sx in (-1, 1):
        for y0, y1 in ((3.5, 10), (44, 45)):
            s = s.union(block(*sorted((sx * 12.2, sx * (HALF_W + 0.3))), y0, y1, FACE - 0.3, FACE + 10))
        s = s.cut(block(*sorted((sx * (HALF_W - 0.1), sx * (w + 1))), KEY_Y0 - 0.2, KEY_Y1 + 0.2, KEY_Z0 - 0.2, KEY_Z1 + 0.2))
        s = s.cut(block(*sorted((sx * 10.6, sx * 11.2)), END - 0.1, END + WALL + 1, FACE + 2, HEIGHT + 1))
        hook = block(*sorted((sx * 7, sx * 10.6)), END - 0.7, END + 0.3, FACE + STEP_T + 0.1, HEIGHT)
        s = s.union(hook.faces("<Y").edges(">Z").chamfer(1.4, 0.65))
    lip = block(-8, 8, -WALL, 0.9, HEIGHT - 0.2, HEIGHT + LIP).cut(block(-9, 9, 0, 2, HEIGHT - 1, HEIGHT))
    s = s.union(lip.faces(">Z").edges("|X").chamfer(0.6))
    s = s.cut(window(-7.7, 7.7, 3.4, 29)).cut(window(-8.4, 8.4, 32.8, 43))
    return s.cut(block(-6.9, 6.9, END - 0.4, END + WALL + 1, -1, HEIGHT + 2))


def key(protrusion):
    pad = block(0, WALL + 0.1 + protrusion, KEY_Y0, KEY_Y1, KEY_Z0, KEY_Z1).edges("|X").fillet(1.5)
    pad = pad.faces(">X").edges().chamfer(0.5)
    s = pad.union(block(-FLANGE, 0, KEY_Y0 - 0.9, KEY_Y1 + 0.9, KEY_Z0 - 0.9, KEY_Z1 + 0.9))
    s = s.union(block(-FLANGE - 0.2, -0.5, BUTTON_C - 2, BUTTON_C + 2, KEY_Z0 + 1.7, KEY_Z1 - 1.7))
    s = s.union(block(-FLANGE - 0.5, -0.5, KEY_Y0 - 0.9, KEY_Y0 + 0.6, KEY_Z0, KEY_Z1))
    return s.translate((HALF_W - 0.05, 0, 0))


def place_key(protrusion, side):
    k = key(protrusion)
    if side == "C":
        return k.mirror("YZ")
    return k.mirror("XZ").translate((0, BUTTON_B + BUTTON_C, 0))


def stick():
    s = block(-12, 12, DEV_Y0, DEV_Y0 + DEV_L, FACE, FACE + DEV_T).edges("|Z").fillet(3)
    s = s.cut(block(-13, 13, DEV_Y0 + STEP_Y, 60, FACE + STEP_T, 20))
    s = s.union(block(11.5, 12.3, DEV_Y0 + 13, DEV_Y0 + 18.3, FACE + 2.5, FACE + 9.9))
    return s.union(block(-12.3, -11.5, DEV_Y0 + 36, DEV_Y0 + 41, FACE + 2.5, FACE + 9))


def assembly():
    return {"coque": shell(), "stick": stick(), "touche_C": place_key(1.4, "C"), "touche_B": place_key(-0.3, "B"),
            "prise_usb": block(-6, 6, END, END + 25, FACE - 0.85, FACE + 6.15).edges("|Y").fillet(2.4)}


def main():
    out = Path(sys.argv[1]) if len(sys.argv) > 1 else Path(__file__).parent
    parts = {"coque": shell()}
    for name, protrusion in (("touche_index", 1.4), ("touche_paume", -0.3)):
        parts[name] = place_key(protrusion, "B").rotate((0, 0, 0), (0, 1, 0), 90)
    for n, part in parts.items():
        assert part.val().isValid() and part.solids().size() == 1, n
        part = part.translate((0, 0, -part.val().BoundingBox().zmin))
        for kind in ("stl", "step"):
            (out / kind).mkdir(parents=True, exist_ok=True)
        cq.exporters.export(part, str(out / "stl" / f"{n}.stl"), tolerance=0.05, angularTolerance=0.15)
        cq.exporters.export(part, str(out / "step" / f"{n}.step"))
    solids = assembly()
    names = list(solids)
    for i, a in enumerate(names):
        for b in names[i + 1:]:
            v = sum(s.Volume() for s in solids[a].intersect(solids[b]).solids().vals())
            if v > 0.01:
                print(f"COLLISION {a}/{b}: {v:.2f} mm3")
    print("termine", 2 * (HALF_W + WALL), END + 2 * WALL, HEIGHT, HEIGHT + LIP)


if __name__ == "__main__":
    main()
