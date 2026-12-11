# Regenerates assets/icon.png and assets/artwork.png (64x64, deterministic, stdlib only):
#   python3 scripts/make-assets.py assets
import math, struct, sys, zlib

SIZE = 64


def write_png(path, pixel):
    raw = bytearray()
    for y in range(SIZE):
        raw.append(0)
        for x in range(SIZE):
            raw.extend(pixel(x, y))

    def chunk(kind, data):
        return struct.pack(">I", len(data)) + kind + data + struct.pack(">I", zlib.crc32(kind + data) & 0xFFFFFFFF)

    header = struct.pack(">IIBBBBB", SIZE, SIZE, 8, 6, 0, 0, 0)
    with open(path, "wb") as f:
        f.write(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", header) + chunk(b"IDAT", zlib.compress(bytes(raw), 9)) + chunk(b"IEND", b""))


def icon(x, y):
    # gradient disc
    if math.hypot(x - SIZE / 2, y - SIZE / 2) > SIZE * 0.46:
        return (0, 0, 0, 0)
    t = (x + y) / (2 * SIZE)
    return (int(255 * (1 - t)), int(80 + 120 * t), 230, 255)


def artwork(x, y):
    # four coloured quadrants with diagonal stripes
    base = [(232, 76, 61), (241, 196, 15), (46, 204, 113), (52, 152, 219)][(x * 2 // SIZE) + 2 * (y * 2 // SIZE)]
    if ((x + y) // 4) % 2 == 0:
        base = tuple(int(c * 0.8) for c in base)
    return base + (255,)


write_png(sys.argv[1] + "/icon.png", icon)
write_png(sys.argv[1] + "/artwork.png", artwork)
