#!/usr/bin/env python3
import re

from PIL import Image, ImageFile


def to_hex(i: int) -> str:
    if i < 0:
        i = 65536 + i
    return f"0x{i:04x}"


class Char:
    def __init__(self, char_id: int, x: int, y: int, width: int, height: int, xoffset: int, yoffset: int, xadvance: int):
        self.char_id = char_id
        self.x = x
        self.y = y
        self.width = width
        self.height = height
        self.xoffset = xoffset
        self.yoffset = yoffset
        self.xadvance = xadvance

    def __repr__(self):
        return f"    {{{to_hex(self.char_id)}, {to_hex(self.x)}, {to_hex(self.y)}, {to_hex(self.width)}, {to_hex(self.height)}, {to_hex(self.xoffset)}, {to_hex(self.yoffset)}, {to_hex(self.xadvance)}}},\n"


class Kerning:
    def __init__(self, first: int, second: int, amount: int):
        self.first = first
        self.second = second
        self. amount = amount

    def __repr__(self):
        return f"    {{{to_hex(self.first)}, {to_hex(self.second)}, {to_hex(self.amount)}}},\n"


class Font:
    def __init__(self, name: str, image: ImageFile):
        self.name = name
        self.image = image
        self.words_per_line = (image.width // 32) if image.width % 32 == 0 else ((image.width // 32) + 1)
        self.height = image.height
        self.line_height = 0
        self.base = 0
        self.scale_w  = 0
        self.scale_h = 0
        self.pages = 0
        self.packed = 0
        self.chars = []
        self.kernings = []

    def parse_common(self, line: str):
        r = re.match(r"common +lineHeight=(\d+) +base=(\d+) +scaleW=(\d+) +scaleH=(\d+) +pages=(\d+) +packed=(\d+)", line)
        groups = r.groups()
        self.line_height = int(groups[0])
        self.base = int(groups[1])
        self.scale_w = int(groups[2])
        self.scale_h = int(groups[3])
        self.pages = int(groups[4])
        self.packed = int(groups[5])

    def parse_info(self, line: str):
        pass

    def parse_char(self, line: str):
        r = re.match(r"char +id=(\d+) +x=(\d+) +y=(\d+) +width=(\d+) +height=(\d+) +xoffset=(-?\d+) +yoffset=(-?\d+) +xadvance=(-?\d+) +page=(\d+) +chnl=(\d+)", line)
        groups = r.groups()

        char = Char(int(groups[0]), int(groups[1]), int(groups[2]), int(groups[3]), int(groups[4]), int(groups[5]), int(groups[6]), int(groups[7]))
        self.chars.append(char)

    def parse_kerning(self, line: str):
        r = re.match(r"kerning +first=(\d+) +second=(\d+) +amount=(-?\d+)", line)
        groups = r.groups()

        kerning = Kerning(int(groups[0]), int(groups[1]), int(groups[2]))
        self.kernings.append(kerning)

    def prepare(self):
        self.chars.sort(key=lambda c: c.char_id)
        self.kernings.sort(key=lambda k: (k.first, k.second))

    def write(self, f):
        f.write("#include \"font.h\"\n\n")

        f.write(f"const uint32_t {self.name}_Bitmap [] = {{\n")
        for y in range(self.image.height):
            word = 0
            bit = 1
            bit_cnt = 0
            first = True
            for x in range(self.image.width):
                if self.image.getpixel((x, y))[3]:
                    word |= bit
                bit <<= 1
                bit_cnt += 1
                if bit_cnt == 32:
                    bit = 1
                    bit_cnt = 0
                    if first:
                        first = False
                        f.write("    ")
                    else:
                        f.write(", ")
                    f.write(f"0x{word:08X}")
                    word = 0
            if bit_cnt != 0:
                f.write(", ")
                f.write(f"0x{word:08X}")

            f.write(",\n")
        f.write("};\n")

        f.write(f"const PackedFontChar {self.name}_Chars [] = {{\n")
        for char in self.chars:
            f.write(str(char))
        f.write("};\n")

        f.write(f"const PackedFontKerning {self.name}_Kernings [] = {{\n")
        for kerning in self.kernings:
            f.write(str(kerning))
        f.write("};\n")

        f.write(f"PackedFont {self.name} = {{\n")
        f.write(f"    {self.name}_Bitmap,\n")
        f.write(f"    0x02, 0x{self.words_per_line:04x}, 0x{self.height:04x}, 0x{self.base:04x}, 0x{self.line_height:04x}, 0x{len(self.chars):04x}, 0x{len(self.kernings):04x},\n")
        f.write(f"    {self.name}_Chars,\n")
        f.write(f"    {self.name}_Kernings,\n")
        f.write("};\n")


image = Image.open("../assets/arial-128.png")

font = Font("Arial_128", image)

with open("../libblit/font_arial_128.c", "tw") as c_file:
    with open("../assets/arial-128.fnt", "rt") as fnt_file:

        for line in fnt_file.readlines():
            if line.startswith("info "):
                font.parse_info(line)
            elif line.startswith("common "):
                font.parse_common(line)
            elif line.startswith("char "):
                font.parse_char(line)
            elif line.startswith("kerning "):
                font.parse_kerning(line)

        font.prepare()

        font.write(c_file)
