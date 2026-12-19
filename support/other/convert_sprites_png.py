#!/usr/bin/env python3
import re

from PIL import Image, ImageFile


def to_hex(i: int) -> str:
    if i < 0:
        i = 65536 + i
    return f"0x{i:04x}"


def output_palette(palette: list[tuple[int, int, int]]):
    colours_per_line = 0
    colours = [0] * len(palette)
    for i, colour in enumerate(palette):
        r, g, b = colour
        r = r // 8
        g = g // 8
        b = b // 8

        c = (r << 10 | g << 5 | b) & 0xffff

        colours[i] = c

    # little endian words
    for i in range(len(colours) // 2):
        c = colours[i * 2]
        colours[i * 2] = colours[i * 2 + 1]
        colours[i * 2 + 1] = c

    for i, colour in enumerate(colours):
        if i % 2 == 0:
            if colours_per_line == 0:
                f.write("    ")
            else:
                f.write(" ")
            f.write(f"0x{colour:04x}")
        else:
            f.write(f"{colour:04x}")
            if i < len(palette) - 1:
                f.write(",")
            colours_per_line += 1
            if colours_per_line >= 4:
                colours_per_line = 0
                f.write("\n")


def create_sprite(x: int, y: int, height: int, bitmaps: int, name: str, palette: list[tuple[int, int, int]], image: ImageFile.ImageFile):
    words = [0] * bitmaps

    f.write(f"const uint32_t {name}[] = {{\n")
    f.write(f"    0x{bitmaps:04x}{height:04x},\n")
    for yy in range(height):
        for b in range(bitmaps):
            words[b] = 0
        for xx in range(32):
            pixel_colour_index = image.getpixel((x + 31 - xx, y + yy))
            for b in range(bitmaps):
                words[b] <<= 1
                words[b] |= pixel_colour_index & 1
                pixel_colour_index >>= 1
        f.write("    ")
        for b in range(bitmaps):
            f.write(f"0x{words[b]:08x},")
            if b == bitmaps - 1:
                f.write("\n")
    f.write("    // ---- palette\n")
    output_palette(palette)
    f.write("};\n")
    f.write("\n")


image = Image.open("../../assets/images/aura1fntr.png")

with open("../../blit_test_hdmi/sprites.h", "tw") as f:
    structure_name = "Sprite"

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

    f.write("#include \"font.h\"\n\n")

    create_sprite(352, 64, 32, 3, "SpriteS", palette, image)
    create_sprite(256, 64, 32, 3, "SpriteP", palette, image)
    create_sprite(320, 64, 32, 3, "SpriteR", palette, image)
    create_sprite(32, 64, 32, 3, "SpriteI", palette, image)
    create_sprite(384, 64, 32, 3, "SpriteT", palette, image)
    create_sprite(544, 32, 32, 3, "SpriteE", palette, image)
    create_sprite(480, 64, 32, 3, "SpriteW", palette, image)
    create_sprite(0, 64, 32, 3, "SpriteH", palette, image)
    create_sprite(96, 64, 32, 3, "SpriteK", palette, image)
    create_sprite(480, 32, 32, 3, "SpriteC", palette, image)
    create_sprite(416, 64, 32, 3, "SpriteU", palette, image)
