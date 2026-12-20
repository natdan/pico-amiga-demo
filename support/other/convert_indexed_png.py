#!/usr/bin/env python3
import re

from PIL import Image, ImageFile


def to_hex(i: int) -> str:
    if i < 0:
        i = 65536 + i
    return f"0x{i:04x}"


# image = Image.open("../../assets/images/ANG-FONT.png")
image = Image.open("../../assets/images/Boing.png")

# with open("../../pico_amiga_demo/ang-font.h", "tw") as f:
with open("../../pico_amiga_demo/boing_ball.h", "tw") as f:
    structure_name = "BoingBall"

    words_per_line = (image.width // 32) if image.width % 32 == 0 else ((image.width // 32) + 1)
    lines = image.height

    p = image.palette

    palette_size = len(p.colors)
    bitplanes = 0
    while palette_size // 2 > 0:
        bitplanes += 1
        palette_size //= 2

    print(f"Got {bitplanes} bitplanes")
    palette = [
        c for c in p.colors.keys()
    ]

    f.write("#include \"blit.h\"\n\n")

    f.write(f"const uint32_t {structure_name}[] = {{\n")
    total_words = 0
    total_bytes = 0
    bp_bits = 1
    for bp in range(bitplanes):
        for y in range(image.height):
            word = 0
            bit = 1
            bit_cnt = 0
            first = True
            for x in range(image.width):
                pixel_colour = image.getpixel((x, y))

                if pixel_colour & bp_bits:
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
                    total_words += 1
                    total_bytes += 4
                    word = 0
            if bit_cnt != 0:
                f.write(", ")
                f.write(f"0x{word:08X}")
                total_words += 1
                total_bytes += 4

            f.write(",\n")
        bp_bits *= 2
    f.write("};\n")
    f.write("\n")
    f.write("#define ALIGNED __attribute__((aligned(4)))\n")
    f.write("\n")
    f.write(f"uint16_t ALIGNED {structure_name}_RBG555_Palette[] = {{\n")
    colours_per_line = 0
    for i, color in enumerate(palette):
        r, g, b = color
        r = r // 8
        g = g // 8
        b = b // 8

        # c = (b << 10 | g << 5 | r) & 0xffff
        c = (r << 10 | g << 5 | b) & 0xffff
        if colours_per_line == 0:
            f.write("    ")
        else:
            f.write(" ")
        f.write(f"0x{c:04x}")
        if i < len(palette) - 1:
            f.write(",")
        colours_per_line += 1
        if colours_per_line >= 4:
            colours_per_line = 0
            f.write("\n")
    f.write("};\n")
    f.write("\n")
    f.write(f"#define {structure_name}_words_per_line {words_per_line}\n")
    f.write(f"#define {structure_name}_width {words_per_line * 32}\n")
    f.write(f"#define {structure_name}_lines {lines}\n")
    f.write(f"#define {structure_name}_words_per_bitplane {words_per_line * lines}\n")
    f.write(f"#define {structure_name}_bitplanes {bitplanes}\n")
    f.write(f"#define {structure_name}_len {total_bytes}\n")
    f.write(f"#define {structure_name}_words {total_words}\n")
