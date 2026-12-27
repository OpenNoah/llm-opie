"""mktables.py: writes tables.c, the orders in which the transitions of effects.c draw the points of a picture of 320 x 240."""
import math
import struct

W, H = 320, 240


def div(a, b):
    """division as in C"""
    q = abs(a) // abs(b)
    return q if (a < 0) == (b < 0) else -q


def turning_line(first):
    """a line through the middle that turns half a circle; first: its first end"""
    for i in range(W):
        x1, y1 = i, first
        x2, y2 = W - 1 - x1, H - 1 - y1
        for y in range(H):
            yield div((x2 - x1) * (y - y1), y2 - y1) + x1, y
    for i in range(H):
        x1, y1 = W - 1 if first == 0 else 0, i
        x2, y2 = W - 1 - x1, H - 1 - y1
        for x in range(W):
            yield x, div((y2 - y1) * (x - x1), x2 - x1) + y1


def spiral(sign):
    """a ray from the middle that grows to 200 points in four turns; sign: direction"""
    angle = 0.0
    while True:
        c, s = math.cos(angle), math.sin(angle)
        for r in range(int(200 * angle / (8 * math.pi)) + 1):
            yield int(W / 2 + r * c), int(H / 2 + sign * r * s)
        angle = struct.unpack("f", struct.pack("f", angle + 0.001))[0]      # float


def points(name, order):
    seen = set()
    out = []
    for x, y in order:
        if 0 <= x < W and 0 <= y < H and (x, y) not in seen:
            seen.add((x, y))
            out.append("%d,%d," % (x, y))
            if len(out) == W * H:
                break
    lines = "\n".join("".join(out[i:i + 16]) for i in range(0, len(out), 16))
    return "short %s[] = {\n%s\n0};\nint SizeOf%s = sizeof(%s) / 4;\n" % (name, lines, name, name)


def circle(n):
    """radius, first and last line, then the ends of every line"""
    r = 12 * n
    v = [r, H // 2 - r, H // 2 + r]
    for y in range(-r, r):
        d = math.sqrt(r * r - y * y)
        v += [int(W / 2 - d), int(W / 2 + d)]
    return "int step_%d[] = { %s, 0 };\n" % (n, ", ".join(map(str, v)))


with open("tables.c", "w") as f:
    f.write("/* made by mktables.py */\n")
    f.write(points("lr", turning_line(0)))
    f.write(points("ll", turning_line(H - 1)))
    f.write(points("Wr", spiral(1)))
    f.write(points("Wl", spiral(-1)))
    for n in range(1, 11):
        f.write(circle(n))
    f.write("int *table[] = { %s, 0 };\n" % ", ".join("step_%d" % n for n in range(1, 11)))
