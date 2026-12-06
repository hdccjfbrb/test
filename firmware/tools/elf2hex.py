#!/usr/bin/env python3
"""
elf2hex.py - convert an ELF32 little endian executable into Intel HEX / raw BIN.

Needed because the Zig toolchain (TOOLCHAIN=zig) ships an objcopy that can not
write Intel HEX, and an objcopy 'binary' output would pad the huge gaps between
the flash (0x08xxxxxx) and the RAM (0x24xxxxxx) segments.

Only PT_LOAD segments of type SHT_PROGBITS are emitted, exactly like
   arm-none-eabi-objcopy -O ihex  /  -O binary

Usage:  elf2hex.py <input.elf> <output.hex|output.bin>
"""
import struct
import sys


def read_elf(path):
    with open(path, "rb") as f:
        data = f.read()

    if data[:4] != b"\x7fELF":
        raise SystemExit("not an ELF file: %s" % path)
    if data[4] != 1 or data[5] != 1:
        raise SystemExit("only ELF32 little endian is supported")

    (e_phoff, e_shoff) = struct.unpack_from("<II", data, 0x1C)
    (e_phentsize, e_phnum) = struct.unpack_from("<HH", data, 0x2A)
    (e_shentsize, e_shnum, e_shstrndx) = struct.unpack_from("<HHH", data, 0x2E)

    sections = []
    for i in range(e_shnum):
        off = e_shoff + i * e_shentsize
        (name, sh_type, flags, addr, offset, size) = struct.unpack_from("<IIIIII", data, off)
        sections.append({"name": name, "type": sh_type, "flags": flags,
                         "addr": addr, "off": offset, "size": size})

    segments = []
    for i in range(e_phnum):
        off = e_phoff + i * e_phentsize
        (p_type, p_offset, p_vaddr, p_paddr, p_filesz, p_memsz,
         p_flags, p_align) = struct.unpack_from("<IIIIIIII", data, off)
        if p_type != 1 or p_filesz == 0:          # PT_LOAD only
            continue
        segments.append({"paddr": p_paddr, "off": p_offset, "size": p_filesz,
                         "data": data[p_offset:p_offset + p_filesz]})

    segments.sort(key=lambda s: s["paddr"])
    return segments


def write_hex(segments, path):
    lines = []

    def emit(addr, rec_type, payload):
        rec = bytes([len(payload)]) + struct.pack(">H", addr & 0xFFFF) + \
              bytes([rec_type]) + payload
        checksum = (-sum(rec)) & 0xFF
        lines.append(":" + rec.hex().upper() + "%02X" % checksum)

    upper = None
    for seg in segments:
        addr = seg["paddr"]
        data = seg["data"]
        pos = 0
        while pos < len(data):
            cur = addr + pos
            cur_upper = cur >> 16
            if cur_upper != upper:
                upper = cur_upper
                emit(0, 4, struct.pack(">H", upper))

            chunk = min(16, len(data) - pos, 0x10000 - (cur & 0xFFFF))
            emit(cur & 0xFFFF, 0, data[pos:pos + chunk])
            pos += chunk

    lines.append(":00000001FF")
    with open(path, "w", newline="\n") as f:
        f.write("\n".join(lines) + "\n")


def write_bin(segments, path):
    with open(path, "wb") as f:
        for seg in segments:
            f.write(seg["data"])


def main():
    if len(sys.argv) != 3:
        raise SystemExit("usage: elf2hex.py <input.elf> <output.hex|output.bin>")
    segments = read_elf(sys.argv[1])
    if sys.argv[2].lower().endswith(".hex"):
        write_hex(segments, sys.argv[2])
    else:
        write_bin(segments, sys.argv[2])


if __name__ == "__main__":
    main()
