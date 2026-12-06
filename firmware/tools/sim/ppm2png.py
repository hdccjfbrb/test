import sys, zlib, struct
src, dst, scale = sys.argv[1], sys.argv[2], int(sys.argv[3]) if len(sys.argv) > 3 else 1
data = open(src, 'rb').read()
# parse P6
parts = data.split(b'\n', 3)
w, h = map(int, parts[1].split())
px = parts[3]
rows = []
for y in range(h):
    row = px[y*w*3:(y+1)*w*3]
    out = bytearray(b'\x00')
    for x in range(w):
        r, g, b = row[x*3:x*3+3]
        out += bytes([r, g, b]) * scale
    for _ in range(scale):
        rows.append(bytes(out))
raw = b''.join(rows)
def chunk(t, d):
    c = struct.pack('>I', len(d)) + t + d
    return c + struct.pack('>I', zlib.crc32(t + d) & 0xffffffff)
png = b'\x89PNG\r\n\x1a\n'
png += chunk(b'IHDR', struct.pack('>IIBBBBB', w*scale, h*scale, 8, 2, 0, 0, 0))
png += chunk(b'IDAT', zlib.compress(raw, 9))
png += chunk(b'IEND', b'')
open(dst, 'wb').write(png)
print(dst, w*scale, 'x', h*scale)
