import re


def convert_line(line: str) -> str:
    def invert(bt: str) -> str:
        i = int(bt, 16)
        r = 0
        for _ in range(8):
            r = r * 2 + (1 if i & 1 else 0)
            i >>= 1
        return f"{r:02x}"
        # return bt

    r = re.search(r"^	0x([0-9A-Fa-f]{2}), 0x([0-9A-Fa-f]{2}), 0x([0-9A-Fa-f]{2}), 0x([0-9A-Fa-f]{2}), //(.*)$", line)

    if r:
        # result = f"\t0x{invert(r.group(1))}, 0x{invert(r.group(2))}, 0x{invert(r.group(3))}, 0x{invert(r.group(4))}, //{r.group(5)}\n"
        result = f"\t0x{invert(r.group(4))}{invert(r.group(3))}{invert(r.group(2))}{invert(r.group(1))}, //{r.group(5)}\n"
        return result

    if line == "const uint8_t Font24_32_Table [] =\n":
        return "const uint32_t Font24_32_Table [] =\n"

    if line == "  Font24_32_Table,\n":
        return "  (uint8_t *)Font24_32_Table,\n"

    return line


with open("../libblit/font24_32.c.in", "rt") as in_file:
    with open("../libblit/font24_32.c", "wt") as out_file:
        for line in in_file.readlines():
            out_file.write(convert_line(line))
