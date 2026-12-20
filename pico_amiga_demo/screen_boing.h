#ifndef __SCREEN_BOING_H
#define __SCREEN_BOING_H

#include "hdmi_defs.h"

extern uint16_t BoingBall_Palette[];

void prepare_boing_screen(screen_definition *screen);

void draw_boing_screen(screen_definition *screen, volatile int *frame_line);

#endif

