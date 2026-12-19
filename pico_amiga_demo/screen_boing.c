
#include <stdio.h>

#include "screen_boing.h"

#include "blit.h"
#include "boing_ball.h"

uint16_t ALIGNED BoingBall_Palette[] = {
    0x0000, 0x2108, 0x7fff, 0x7fff,
    0x7fff, 0x7fff, 0x7c00, 0x7c00,
    0x7c00, 0x7c00, 0x7c00, 0x7c00,
    0x7c00, 0x7f7b, 0x7fff, 0x7fff
};

int boing_rotate_delay = 3;
int boing_rotate_counter = 1;

int boing_x = 0;
int boing_y = 0;
int boing_dx = 2;
int boing_dy = 2;
int boing_screen_w = 0;
int boing_screen_h = 0;

void prepare_boing_screen(screen_definition *screen) {
    fb_clear(&FB, Colour_BLACK);

    screen->palette = BoingBall_Palette;

    boing_screen_w = screen->hdmi_def->h_active_pixels;
    boing_screen_h = screen->hdmi_def->v_active_lines;

    boing_x = boing_screen_w / 2 - BoingBall_words_per_line * 32 / 2;
    boing_y = boing_screen_h / 2 - BoingBall_lines / 2;

    printf("Prepared boing screen\n");
}

void draw_boing_screen(screen_definition *screen, int frame_line) {
    boing_rotate_counter--;
    if (boing_rotate_counter <= 0) {
        boing_rotate_counter = boing_rotate_delay;

        uint16_t first_colour = screen->palette[15];
        for (int i = 15; i > 2; i--) {
            screen->palette[i] = screen->palette[i - 1];
        }
        screen->palette[2] = first_colour;
    }

    int lx = boing_x;
    int ly = boing_y;
    int w = BoingBall_words_per_line * 32;
    int h = BoingBall_lines;

    boing_x += boing_dx;
    if (boing_x < 0) {
        boing_dx = -boing_dx;
        boing_x = boing_dx;
    } else if (boing_x + w > boing_screen_w) {
        boing_x = boing_screen_w - w - boing_dx;
        boing_dx = -boing_dx;
    }
    boing_y += boing_dy;
    if (boing_y < 0) {
        boing_dy = -boing_dy;
        boing_y = boing_dy;
    } else if (boing_y + h > boing_screen_h) {
        boing_y = boing_screen_h - h - boing_dx;
        boing_dy = -boing_dy;
    }

    fb_draw_rectangle(&FB, lx, ly, w, h, 0);

    for (int i = 0; i < FB.bit_planes; i++) {
        fb_blit(
            boing_x, boing_y,
            FB.words_per_line,
            FB.bp[i],
            0, 0,
            BoingBall_words_per_line * 32, BoingBall_lines,
            BoingBall_words_per_line,
            BoingBall + BoingBall_words_per_bitplane * i);
    }
}
