import sys
from pathlib import Path
import cadquery as cq

FACE, WALL, BACK = 2, 1.8, 2
HALF_W = 20.5
DEV_T, DEV_Y0, DEV_Y1 = 13.5, 24.75, 72.75
END = 73
BACK_Z = FACE + DEV_T + 0.2
TAIL = 8
PITCH, KEY_Y = 19.05, 11.45
SCREWS = [(sx * 16.5, y) for sx in (-1, 1) for y in (DEV_Y0 + 6, DEV_Y0 + 45.5)]
POWER_Y, POWER_Z = DEV_Y0 + 38.6, FACE + 6
MID_Y = END / 2
CORD = (13, -3.6)


def block(x0, x1, y0, y1, z0, z1):
    return cq.Workplane("XY").box(x1 - x0, y1 - y0, z1 - z0, centered=False).translate((x0, y0, z0))


def cyl(d, x, y, z0, z1):
    return cq.Workplane("XY").circle(d / 2).extrude(z1 - z0).translate((x, y, z0))


def rod(d, x0, x1):
    return cq.Workplane("YZ").circle(d / 2).extrude(x1 - x0).translate((x0, POWER_Y, POWER_Z))


def outline(margin, h, radius):
    return (cq.Workplane("XY").rect(2 * (HALF_W + margin), END + 2 * margin).extrude(h)
            .edges("|Z").fillet(radius).translate((0, MID_Y, 0)))


def outer(h, face):
    def slab(y1, chamfer):
        w = HALF_W + WALL
        s = block(-w, w, -TAIL, y1, 0, h).edges("|Z and <Y").fillet(10).edges("|Z and >Y").fillet(5)
        return s.faces(face).edges().chamfer(chamfer)
    return slab(END + WALL, 0.8).intersect(slab(END + 20, min(2, h - 0.5)))


def shell():
    body = outer(BACK_Z, "<Z")
    s = body.cut(outline(0, BACK_Z, 3.2).translate((0, 0, FACE)))
    for x, y in SCREWS:
        s = s.union(cyl(6.5, x, y, FACE - 0.5, BACK_Z)).cut(cyl(2.6, x, y, FACE + 2, BACK_Z + 1))
    for a, b in ((12.25, 14.25), (-14.25, -12.25)):
        for y0, y1 in ((2, 10), (21, 33)):
            s = s.union(block(a, b, DEV_Y0 + y0, DEV_Y0 + y1, FACE - 0.5, FACE + 9))
    s = s.union(block(-HALF_W - 0.5, HALF_W + 0.5, 23, 24.5, FACE - 0.5, FACE + 8))
    s = s.cut(block(-19.2, 19.2, KEY_Y - 9.7, KEY_Y + 9.7, -1, FACE + 1))
    window = (cq.Workplane("XY").rect(15.4 + 2 * FACE, 25.6 + 2 * FACE)
              .workplane(offset=FACE).rect(15.4, 25.6).loft().translate((0, DEV_Y0 + 16, 0)))
    s = s.cut(window)
    s = s.cut(block(-7, 7, END - 0.5, END + WALL + 1, 1, FACE + 6.3).edges("|Y").fillet(2.5))
    guide = block(-17.2, -15.7, POWER_Y - 5, POWER_Y + 3, FACE - 0.5, FACE + 9)
    s = s.union(guide).cut(rod(5.4, -HALF_W - 3, -14)).cut(
        block(-HALF_W - 3, -14.5, POWER_Y - 2.7, POWER_Y + 2.7, POWER_Z, BACK_Z + 1))
    return s.cut(block(-6.3, 6.3, -1, 0.1, 12.3, 14.1)).cut(cyl(4, *CORD, -1, BACK_Z + 1))


def back():
    s = outer(BACK, ">Z").translate((0, 0, BACK_Z)).cut(cyl(4, *CORD, BACK_Z - 1, BACK_Z + 5))
    for sx in (-1, 1):
        s = s.union(block(*sorted((sx * 17.2, sx * 20)), 3.5, 19.5, FACE + 3.1, BACK_Z + 0.5))
    s = s.union(block(-6, 6, 0.2, 1.7, 12.5, BACK_Z + 0.5)).union(block(-6, 6, -0.7, 0.5, 12.5, 13.8))
    tongue = block(-HALF_W - WALL, -HALF_W, POWER_Y - 2.5, POWER_Y + 2.5, POWER_Z, BACK_Z + 0.5)
    s = s.union(tongue.cut(rod(5.5, -HALF_W - 3, -14)))
    for x, y in SCREWS:
        s = s.cut(cyl(3.4, x, y, BACK_Z - 1, BACK_Z + 5))
        cone = cq.Workplane("XY").circle(1.7).workplane(offset=1.6).circle(3.3).loft()
        s = s.cut(cone.translate((x, y, BACK_Z + BACK - 1.6)))
    return s


def holder():
    s = block(-20.2, 20.2, 0.2, 22.7, 0, 3).edges("|Z").fillet(3)
    for sx in (-1, 1):
        x = sx * PITCH / 2
        s = s.cut(block(x - 7.05, x + 7.05, KEY_Y - 7.05, KEY_Y + 7.05, -1, 4))
        s = s.cut(block(x - 8, x + 8, KEY_Y - 8.5, KEY_Y + 8.5, 1.5, 4))
    return s


def power_button():
    return rod(5, -HALF_W - WALL - 0.6, -12.6).union(rod(7, -HALF_W + 0.1, -HALF_W + 1.5))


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


def assembly(cap="bas", travel=0):
    parts = {
        "coque": shell(), "dos": back(), "support": holder().translate((0, 0, FACE)), "poussoir": power_button(),
        "stick": block(-12, 12, DEV_Y0, DEV_Y1, FACE, FACE + DEV_T).edges("|Z").fillet(3),
        "bouton_B": block(12, 12.3, DEV_Y0 + 13, DEV_Y0 + 18.5, FACE + 2.5, FACE + 10),
        "bouton_C": block(-12.3, -12, DEV_Y0 + 36, DEV_Y0 + 41.2, FACE + 2.5, FACE + 10),
        "dupont": block(-10.9, 11, DEV_Y0 - 16, DEV_Y0, FACE + 10.2, FACE + 13.2),
        "prise_usb": block(-6, 6, DEV_Y1 + 0.1, END + 25, 1.15, 8.15).edges("|Y").fillet(2.4),
    }
    for n, sx in (("G", 1), ("D", -1)):
        x = sx * PITCH / 2
        parts[f"switch_{n}"] = switch().translate((x, KEY_Y, FACE))
        c = low_cap().translate((0, 0, -12.1)) if cap == "bas" else standard_cap()
        parts[f"touche_{n}"] = c.translate((x, KEY_Y, FACE + travel))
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
    out = Path(sys.argv[1])
    out.mkdir(parents=True, exist_ok=True)
    parts = {
        "coque": shell(), "support_touches": holder(), "poussoir_power": power_button().rotate((0, 0, 0), (0, 1, 0), 90),
        "dos": back().rotate((0, 0, 0), (1, 0, 0), 180), "capuchon_bas": low_cap(), "capuchon_bas_repere": low_cap(True),
    }
    for n, part in parts.items():
        assert part.val().isValid() and part.solids().size() == 1, n
        part = part.translate((0, 0, -part.val().BoundingBox().zmin))
        cq.exporters.export(part, str(out / f"{n}.stl"), tolerance=0.05, angularTolerance=0.15)
        cq.exporters.export(part, str(out / f"{n}.step"))
    for cap in ("bas", "standard"):
        collisions(assembly(cap), cap, lambda a, b: False)
        pressed = assembly(cap, 4)
        collisions(pressed, f"{cap} enfonce", lambda a, b: "touche" not in a + b or "switch" in a + b)
    print("termine", 2 * (HALF_W + WALL), END + WALL + TAIL, BACK_Z + BACK)


if __name__ == "__main__":
    main()
