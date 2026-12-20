#ifndef __SCREEN_ONE_H
#define __SCREEN_ONE_H

#include "hdmi_defs.h"

void prepare_first_screen(screen_definition *screen);

void draw_first_screen(volatile int *frame_line);

#endif

