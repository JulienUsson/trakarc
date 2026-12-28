import sys
from pathlib import Path
import cadquery as cq

FACE, WALL, BACK = 1.2, 1.8, 1.2
BOSS = 1.2
DEV_T, DEV_Y0, DEV_L = 13.5, 21, 48
END = DEV_Y0 + DEV_L + 0.25
BACK_Z = FACE + DEV_T + 0.1
THICKNESS = BACK_Z + BACK
PALM_X, KEYS_X = -16, 22.7
KEY_Z, KEY_PITCH = THICKNESS / 2, 21
HANDS = {
    "droitier": dict(
        keys=[END - 15.5, END - 15.5 - KEY_PITCH],
        screws=[(17.1, END - 3.4), (17.1, 3.4), (-10.6, 3.4)], ribs=[(0, 3.5), (19.8, 24.7)]),
    "gaucher": dict(
        keys=[15.5, 15.5 + KEY_PITCH],
        screws=[(17.1, END - 3.4), (17.1, 3.4), (-10.6, 3.4)], ribs=[(3, 6), (26, 31)]),
}
POWER_Y, POWER_Z = DEV_Y0 + 38.6, FACE + 6
HOOKS = [(DEV_Y0 + 17, DEV_Y0 + 28), (DEV_Y0 + 42.6, DEV_Y0 + 44.9)]


def block(x0, x1, y0, y1, z0, z1):
    return cq.Workplane("XY").box(x1 - x0, y1 - y0, z1 - z0, centered=False).translate((x0, y0, z0))


def cyl(d, x, y, z0, z1):
    return cq.Workplane("XY").circle(d / 2).extrude(z1 - z0).translate((x, y, z0))


def rod(d, x0, x1):
    return cq.Workplane("YZ").circle(d / 2).extrude(x1 - x0).translate((x0, POWER_Y, POWER_Z))


def outer(h, face):
    def slab(y1, chamfer):
        s = block(PALM_X, KEYS_X, -WALL, y1, 0, h).edges("|Z").fillet(5)
        return s.faces(face).edges().chamfer(chamfer)
    return slab(END + WALL, 0.7).intersect(slab(END + 20, 0.9))


def shell(hand):
    s = outer(BACK_Z, "<Z")
    s = s.cut(block(PALM_X + WALL, KEYS_X - WALL, 0, END, FACE, BACK_Z + 1).edges("|Z").fillet(3.2))
    for x, y in hand["screws"]:
        s = s.union(cyl(6.6, x, y, FACE - 0.5, BACK_Z - BOSS).intersect(outer(BACK_Z, "<Z")))
    s = s.union(block(-12, 12, DEV_Y0 - 1.75, DEV_Y0 - 0.25, FACE - 0.5, FACE + 8))
    for y0, y1 in hand["ribs"]:
        s = s.union(block(12.25, 14.25, DEV_Y0 + y0, DEV_Y0 + y1, FACE - 0.5, FACE + 9))
    for y0, y1 in ((8, 14), (30, 33)):
        s = s.union(block(PALM_X + 1, -12.25, DEV_Y0 + y0, DEV_Y0 + y1, FACE - 0.5, FACE + 9))
    for x, y in hand["screws"]:
        s = s.cut(cyl(2.6, x, y, FACE + 2, BACK_Z + 1))
    for y in hand["keys"]:
        s = s.cut(block(KEYS_X - 5, KEYS_X + 1, y - 7.05, y + 7.05, KEY_Z - 7.05, BACK_Z + 1))
        s = s.cut(block(KEYS_X - 5, KEYS_X - 1.5, y - 8.5, y + 8.5, KEY_Z - 7.05, BACK_Z + 1))
    window = (cq.Workplane("XY").rect(15.4 + 2 * FACE, 25.6 + 2 * FACE)
              .workplane(offset=FACE).rect(15.4, 25.6).loft().translate((0, DEV_Y0 + 16, 0)))
    s = s.cut(window)
    s = s.cut(block(-7, 7, END - 0.4, END + WALL + 1, -1, FACE + 6.4).edges("|Y and >Z").fillet(2.5))
    s = s.cut(rod(5.4, PALM_X - 1, PALM_X + WALL + 0.5)).cut(
        block(PALM_X - 1, PALM_X + WALL + 0.5, POWER_Y - 2.7, POWER_Y + 2.7, POWER_Z, BACK_Z + 1))
    for y0, y1 in HOOKS:
        s = s.cut(block(PALM_X + 0.8, PALM_X + WALL + 0.1, y0 - 0.3, y1 + 0.3, BACK_Z - 3.7, BACK_Z - 1.8))
    return s


def back(hand):
    s = outer(BACK, ">Z").translate((0, 0, BACK_Z))
    for y0, y1 in HOOKS:
        s = s.union(block(-14, -12.7, y0, y1, BACK_Z - 3.5, BACK_Z + 0.5)).union(block(-14.8, -13.5, y0, y1, BACK_Z - 3.5, BACK_Z - 2.2))
    for y in hand["keys"]:
        s = s.cut(block(KEYS_X - 5.3, KEYS_X + 1, y - 7.05, y + 7.05, BACK_Z - 1, KEY_Z + 7.05))
    tongue = block(PALM_X, PALM_X + WALL, POWER_Y - 2.5, POWER_Y + 2.5, POWER_Z, BACK_Z + 0.5)
    s = s.union(tongue.cut(rod(5.5, PALM_X - 1, PALM_X + 5)))
    for x, y in hand["screws"]:
        boss = cyl(6.4, x, y, BACK_Z - BOSS + 0.05, BACK_Z + 0.2)
        room = block(PALM_X + WALL + 0.15, KEYS_X - WALL - 0.15, 0.15, END - 0.15, 0, THICKNESS).edges("|Z").fillet(3.1)
        s = s.union(boss.intersect(room))
        s = s.cut(cyl(3.4, x, y, BACK_Z - 5, THICKNESS + 1))
        cone = cq.Workplane("XY").circle(1.7).workplane(offset=1.6).circle(3.3).loft()
        s = s.cut(cone.translate((x, y, THICKNESS - 1.6)))
    return s


def power_button():
    return rod(5, PALM_X - 0.4, -12.5).union(rod(7.5, -14.1, -12.9))


def low_cap(mark=False):
    top, ceiling, bottom = 12.1, 10.9, 7.5
    s = block(-8.8, 8.8, -8.8, 8.8, 0, top - bottom).edges("|Z").fillet(2).faces("<Z").edges().chamfer(0.6)
    s = s.cut(block(-7.5, 7.5, -7.5, 7.5, top - ceiling, 10).edges("|Z").fillet(1))
    s = s.union(cyl(5.5, 0, 0, 1, top - 6.9))
    for a, b in ((4.15, 1.3), (1.3, 4.15)):
        s = s.cut(block(-a / 2, a / 2, -b / 2, b / 2, top - 10.4, 10))
    if mark:
        s = s.cut(cyl(5, 0, 0, -1, 0.6))
    return s


def switch():
    s = cq.Workplane("XY").rect(15.6, 15.6).workplane(offset=-6.6).rect(11, 11).loft()
    s = s.union(block(-7, 7, -7, 7, 0, 5)).union(block(-5, 5, -6.5, 6.5, 5, 9.3))
    return s.union(block(-2, 2, -0.6, 0.6, -10.2, -6)).union(block(-0.6, 0.6, -2, 2, -10.2, -6))


def standard_cap():
    s = cq.Workplane("XY").rect(18.2, 18.2).workplane(offset=-9.4).rect(12, 14).loft()
    return s.cut(cq.Workplane("XY").rect(15.8, 15.8).workplane(offset=-7).rect(11.5, 11.5).loft()).translate((0, 0, -6.1))


def on_side(part, y, travel=0):
    return part.rotate((0, 0, 0), (0, 1, 0), -90).rotate((0, 0, 0), (0, 0, 1), 180).rotate(
        (0, 0, 0), (1, 0, 0), 180).rotate((0, 0, 0), (0, 0, 1), 180).translate((KEYS_X - travel, y, KEY_Z))


def assembly(hand, cap="standard", travel=0):
    parts = {
        "coque": shell(hand), "dos": back(hand), "poussoir": power_button(),
        "stick": block(-12, 12, DEV_Y0, DEV_Y0 + DEV_L, FACE, FACE + DEV_T).edges("|Z").fillet(3),
        "bouton_B": block(12, 12.3, DEV_Y0 + 13, DEV_Y0 + 18.5, FACE + 2.5, FACE + 10),
        "bouton_C": block(-12.3, -12, DEV_Y0 + 36, DEV_Y0 + 41.2, FACE + 2.5, FACE + 10),
        "dupont": block(-10.2, 10.2, DEV_Y0 - 14, DEV_Y0, FACE + 10.4, FACE + 13),
        "prise_usb": block(-6, 6, DEV_Y0 + DEV_L + 0.1, END + 25, FACE - 0.85, FACE + 6.15).edges("|Y").fillet(2.4),
    }
    for n, y in zip(("haut", "bas"), hand["keys"]):
        parts[f"switch_{n}"] = on_side(switch(), y)
        c = low_cap().translate((0, 0, -12.1)) if cap == "bas" else standard_cap()
        parts[f"touche_{n}"] = on_side(c, y, travel)
    return parts


def collisions(solids, label, ignore):
    names = list(solids)
    for i, a in enumerate(names):
        for b in names[i + 1:]:
            if ignore(a, b):
                continue
            v = sum(s.Volume() for s in solids[a].intersect(solids[b]).solids().vals())
            if v > 0.01:
                print(f"COLLISION {label} {a}/{b}: {v:.2f} mm3")


def main():
    out = Path(sys.argv[1]) if len(sys.argv) > 1 else Path(__file__).parent
    parts = {
        "poussoir_power": power_button().rotate((0, 0, 0), (0, 1, 0), 90),
        "capuchon_bas": low_cap(), "capuchon_bas_repere": low_cap(True),
    }
    for name, hand in HANDS.items():
        parts[f"coque_{name}"] = shell(hand)
        parts[f"dos_{name}"] = back(hand).rotate((0, 0, 0), (1, 0, 0), 180)
    for n, part in parts.items():
        assert part.val().isValid() and part.solids().size() == 1, n
        part = part.translate((0, 0, -part.val().BoundingBox().zmin))
        for kind in ("stl", "step"):
            (out / kind).mkdir(parents=True, exist_ok=True)
        cq.exporters.export(part, str(out / "stl" / f"{n}.stl"), tolerance=0.05, angularTolerance=0.15)
        cq.exporters.export(part, str(out / "step" / f"{n}.step"))
    for name, hand in HANDS.items():
        for cap in ("bas", "standard"):
            collisions(assembly(hand, cap), f"{name} {cap}", lambda a, b: False)
            collisions(assembly(hand, cap, 4), f"{name} {cap} enfonce",
                       lambda a, b: "touche" not in a + b or "switch" in a + b)
    print("termine", KEYS_X - PALM_X, END + 2 * WALL, THICKNESS)


if __name__ == "__main__":
    main()
