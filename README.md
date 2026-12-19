# Pi Pico (2350) Amiga Style demo

This is Amiga alike/style demo that will run on Pi Pico 2 (with RPI2350).
This is directly inspired by Linus Åkesson's Kaleidoscopico https://www.linusakesson.net/scene/kaleidoscopico/index.php

Music in the demo is verbatim from '90 all done by Shoom https://soundcloud.com/shoomman2 

For Amiga (demo) look and feel it uses Ian Hanschen's collection of fonts: https://github.com/ianhan/BitmapFonts


## Techinical details

Video is organised in the way Amiga's video is: there are separate bitmaps (mostly 3 bitmaps in this case)
which when bits are combined to represent a colour - an index in the pallete.

Demo is heavily relying on features of Amiga Copper. In the demo code that amends details about
where bitplanes are in the memory, palette details and such is running directly in CPU's core 2 as C code
unlike in Amiga where main CPU would amend Copper lists between frames.

So, most of the effects are orchestrated in CPU's core 2 in a main loop that encodes separate bitmaps to
indexes to palette which holds discrete RGB555 'pixel' colours (two bytes).
Pi Pico's HSTX is configured for RGB555 which is created by 'encode' routines in libhdmi.

Demonstrated effects are in manipulating where in the bitmap start for the video pixels.

Aside that it uses libblit routines to make changes in the bitmaps - blit fonts and rectangles to the bitmaps.

Boing ball is from here: https://amiga.lychesis.net/specials/ColorCycling.html


## Setup and run



```bash
mkdir build
cd build
cmake -DPICO_COPY_TO_RAM=1 -DPICO_PLATFORM=rp2350 -DPICO_BOARD=pico2_w ..
make -j$(nproc)
```

Debug build
```bash
cmake -DPICO_COPY_TO_RAM=1 -DPICO_PLATFORM=rp2350 -DPICO_BOARD=pico2_w -DPICO_STDIO_USB=1 -DCMAKE_BUILD_TYPE=Debug   ..
```

As this project has dependencies on `ah-pico-libs` (https://github.com/Abstract-Horizon/ah-pico-libs.git)
you would need to clone that repo and pass the environment variable point to that location.

Env variable for 'ah_pico_libs':
```bash
export AH_PICO_LIBS=".../ah-pico-libs
```