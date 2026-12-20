
#include <stdio.h>
#include <stdlib.h>

#include "screen_boing.h"

#include "blit.h"
#include "boing_ball.h"

uint16_t ALIGNED BoingBall_Palette[] = {
    0x56B5, 0x5415, 0x7fff, 0x7fff,
    0x7fff, 0x7fff, 0x7c00, 0x7c00,
    0x7c00, 0x7c00, 0x7c00, 0x7c00,
    0x7c00, 0x7f7b, 0x7fff, 0x7fff
};

#define MESH_SPACING 31
#define MESH_WIDTH 2
#define BOING_ROTATE_DELAY 3

int boing_rotate_counter = 1;

int boing_x = 0;
int boing_y = 0;
int boing_dx = 2;
int boing_dy = 2;
int boing_screen_w = 0;
int boing_screen_h = 0;

void prepare_boing_screen(screen_definition *screen) {
    fb_clear(&FB, 0);

    screen->palette = BoingBall_Palette;

    boing_screen_w = screen->hdmi_def->h_active_pixels;
    boing_screen_h = screen->hdmi_def->v_active_lines;

    boing_x = (boing_screen_w - BoingBall_width) / 2;
    boing_y = (boing_screen_h - BoingBall_lines) / 2;

    boing_x = 0;
    boing_y = 0;
    boing_dx = 2;
    boing_dy = 2;

    int boing_w = BoingBall_width;
    int boing_h = BoingBall_lines;

    for (int yy = 0; yy < boing_screen_h; yy += MESH_SPACING) {
        fb_draw_rectangle(&FB, 0, yy, boing_screen_w, MESH_WIDTH, 1);
    }
    for (int xx = 0; xx < boing_screen_w; xx += MESH_SPACING) {
        fb_draw_rectangle(&FB, xx, 0, MESH_WIDTH, boing_screen_h, 1);
    }

    // Save background before starting
    fb_blit(
        boing_screen_w, 0,
        FB.words_per_line,
        FB.bp[0],
        boing_x, boing_y,
        boing_w, boing_h,
        FB.words_per_line,
        FB.bp[0],
        BLIT_OP_NORMAL);

    fb_draw_rectangle(&FB, boing_screen_w, 200, boing_w, boing_h, 0);

    for (int i = 0; i < BoingBall_bitplanes; i++) {
        fb_blit(
            boing_screen_w, 200,
            FB.words_per_line,
            FB.bp[0],
            0, 0,
            boing_w, boing_h,
            BoingBall_words_per_line,
            BoingBall + BoingBall_words_per_bitplane * i,
            BLIT_OP_OR);
    }

    fb_draw_rectangle(&FB,
        boing_screen_w, 400,
        boing_w, boing_h,
        1);

    fb_blit(
        boing_screen_w, 400,
        FB.words_per_line,
        FB.bp[0],
        boing_screen_w, 200,
        boing_w, boing_h,
        FB.words_per_line,
        FB.bp[0],
        BLIT_OP_EOR);

    printf("Prepared boing screen\n");
}

void draw_boing_screen(screen_definition *screen, volatile int *frame_line) {
    boing_rotate_counter--;
    if (boing_rotate_counter <= 0) {
        boing_rotate_counter = BOING_ROTATE_DELAY;

        uint16_t first_colour = screen->palette[15];
        for (int i = 15; i > 2; i--) {
            screen->palette[i] = screen->palette[i - 1];
        }
        screen->palette[2] = first_colour;
    }

    int lx = boing_x;
    int ly = boing_y;
    int boing_w = BoingBall_width;
    int boing_h = BoingBall_lines;

    boing_x += boing_dx;
    if (boing_x < 0) {
        boing_dx = -boing_dx;
        boing_x = boing_dx;
    } else if (boing_x + boing_w > boing_screen_w) {
        boing_x = boing_screen_w - boing_w - boing_dx;
        boing_dx = -boing_dx;
    }
    boing_y += boing_dy;
    if (boing_y < 0) {
        boing_dy = -boing_dy;
        boing_y = boing_dy;
    } else if (boing_y + boing_h > boing_screen_h) {
        boing_y = boing_screen_h - boing_h - boing_dx;
        boing_dy = -boing_dy;
    }

    if (boing_y + boing_h >= boing_screen_h - 3) {
        while (*frame_line > 1) {}
    } else {
        while (*frame_line >= boing_screen_h - 1 || *frame_line < boing_y + boing_h + abs(boing_dy)) {}
    }

    // Delete ball
    fb_draw_rectangle(&FB, lx, ly, boing_w, boing_h, 0);
    // Reinstate background
    fb_blit(
        lx, ly,
        FB.words_per_line,
        FB.bp[0],
        boing_screen_w, 0,
        boing_w, boing_h,
        FB.words_per_line,
        FB.bp[0],
        BLIT_OP_NORMAL);

    // Save new background
    fb_blit(
        boing_screen_w, 0,
        FB.words_per_line,
        FB.bp[0],
        boing_x, boing_y,
        boing_w, boing_h,
        FB.words_per_line,
        FB.bp[0],
        BLIT_OP_NORMAL);

    // Punch a hole in the background
    fb_blit(
        boing_x, boing_y,
        FB.words_per_line,
        FB.bp[0],
        boing_screen_w, 400,
        boing_w, boing_h,
        FB.words_per_line,
        FB.bp[0],
        BLIT_OP_AND);

    // Draw the ball
    for (int i = 0; i < FB.bit_planes; i++) {
        fb_blit(
            boing_x, boing_y,
            FB.words_per_line,
            FB.bp[i],
            0, 0,
            boing_w, boing_h,
            BoingBall_words_per_line,
            BoingBall + BoingBall_words_per_bitplane * i,
            BLIT_OP_OR);
    }
}
