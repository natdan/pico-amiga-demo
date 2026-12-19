#ifndef AMIGA_H
#define AMIGA_H

#include <stdint.h>
#include "blit.h"


#define AMIGA_BORDER_WIDTH 4
#define AMIGA_BORDER_HEIGHT 2  // = AMIGA_BORDER_WIDTH / 2
// #define AMIGA_HEADER_HEIGHT (AMIGA_BORDER_WIDTH * 5 + AMIGA_BORDER_HEIGHT)
// because of text being too tall:
#define AMIGA_HEADER_HEIGHT (AMIGA_BORDER_WIDTH * 5 + AMIGA_BORDER_HEIGHT * 2)


void draw_amiga_window(FrameBufferDef *FB, int x, int y, int w, int h, char * title, uint16_t foreground, uint16_t background, uint16_t black, uint16_t window_background);

#endif // AMIGA_H