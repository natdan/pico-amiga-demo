
#include <stdio.h>

#include "screen_one.h"

#include "pico/rand.h"

#include "font.h"
#include "tracker.h"
#include "amiga.h"

#define BOXES_W_X_POS 500
#define BOXES_W_Y_POS 20
#define BOXES_W_WIDTH 350
#define BOXES_W_HEIGHT 220

#define DELAY 5
#define TEXT_CHANGE 2

#define VA_X_POS 200
#define VA_Y_POS 120

#define BIG_TEXT_X 40
#define BIG_TEXT_Y 290
#define BIG_TEXT_X_OFFSET 30

#define BIG_TEXT_W_WIDTH 610
#define BIG_TEXT_W_HEIGHT 152

const int boxes_x = BOXES_W_X_POS + AMIGA_BORDER_WIDTH;
const int boxes_y = BOXES_W_Y_POS + AMIGA_HEADER_HEIGHT;
const int boxes_w = BOXES_W_WIDTH - AMIGA_BORDER_WIDTH * 2 - AMIGA_BORDER_WIDTH * 5 - AMIGA_BORDER_HEIGHT;
const int boxes_h = BOXES_W_HEIGHT - AMIGA_HEADER_HEIGHT - AMIGA_BORDER_HEIGHT;

char str1_buf[16];
char big_text_buf[16];

int delay = DELAY;
int direction = 1;

int text_change = 5;
int text_start = ' ';

int x = 0;
int x2 = BIG_TEXT_X;

int previous_x2 = 0;

uint16_t clear_w = 10;
uint16_t clear_h = 0;
Font* arial_font = (Font*)&Arial_128;

void prepare_first_screen(screen_definition *screen) {
    fb_clear(&FB, Colour_BLACK);

    // Checkers
    for (int y = 0; y < (screen->fb_height / 20); y++) {
      for (int x = 0; x < (screen->fb_width / 20); x++) {
        fb_draw_rectangle(&FB, x * 20, y * 20, 20, 20, (y % 2) ? ((x % 2) ? Colour_BLACK: Colour_BLUE) : ((x % 2) ? Colour_BLUE : Colour_BLACK));
      }
    }

    // Triangles to test blitting lines
    for (int yy = 0; yy < 48; yy++) {
        for (int c = 0; c < 8; c++) {
            // fb_draw_rectangle_a(&FB, 240 + c * 51, 40 + yy, yy, 2, c);
            fb_draw_rectangle(&FB, 50 + c * 51, 40 + yy, yy, 2, c);
            fb_draw_rectangle(&FB, 50 + (48 - yy) + c * 51, 40 + (48 - yy), yy, 2, c + 8);
        }
    }

    // start_time = get_absolute_time();
    // for (int c = 0; c < 8; c++) {
    //     fb_draw_rectangle_a(&FB, 224 + c * 53, 480 - 104, 48, 50, c);
    // }
    // sprintf(str5_buf, "%10lluus", absolute_time_diff_us(start_time, get_absolute_time()));

    // start_time = get_absolute_time();
    for (int c = 0; c < 16; c++) {
        fb_draw_rectangle(&FB, 40 + c * 27, 480 - 10, 24, 70, c);
    }
    // sprintf(str6_buf, "%10lluus", absolute_time_diff_us(start_time, get_absolute_time()));

    draw_amiga_window(
        &FB,
        BIG_TEXT_X - AMIGA_BORDER_WIDTH - AMIGA_BORDER_WIDTH,
        BIG_TEXT_Y - AMIGA_HEADER_HEIGHT - AMIGA_BORDER_HEIGHT * 2,
        BIG_TEXT_W_WIDTH, BIG_TEXT_W_HEIGHT + AMIGA_HEADER_HEIGHT + AMIGA_BORDER_HEIGHT,
        "Big text window",
        Colour_WHITE, Colour_BLUE, Colour_BLACK, Colour_BLACK);

    draw_amiga_window(
        &FB,
        BOXES_W_X_POS, BOXES_W_Y_POS,
        BOXES_W_WIDTH, BOXES_W_HEIGHT,
        "Boxes",
        Colour_WHITE, Colour_BLUE, Colour_BLACK, Colour_BLUE);

    for (int i = 0; i < 5; i++) {
        big_text_buf[i] = (char)(text_start + i);
    }
    big_text_buf[5] = 0x0;

    clear_h = get_line_height(arial_font);

    printf("Prepared first screen\n");
}

void draw_first_screen(volatile int *frame_line) {
    delay--;
    if (delay <= 0) {
        delay = DELAY;
        x = x + direction;
        if (x <= 0) {
            direction = 1;
        } else if (x >= 100) {
            direction = -1;
        }
        x2 = x2 + 1;
        if (x2 > BIG_TEXT_X + 33) {
            x2 = BIG_TEXT_X;
        }
        text_change--;
        if (text_change <= 0) {
            text_change = 5;
            text_start++;
            if (text_start > 127) { text_start = 32; }

            for (int i = 0; i < 5; i++) {
                big_text_buf[i] = (char)(text_start + i);
            }
            big_text_buf[5] = 0x0;
        }
    }

    // start_time = get_absolute_time();
    // fb_draw_string(
    //     x, 0,
    //     (Font*)&Font_24_16_Console, str1_buf,
    //     Colour_WHITE, Colour_BLACK);
    //
    // sprintf(str1_buf, "%10lluus", absolute_time_diff_us(start_time, get_absolute_time()));

    // fb_draw_string(
    //     0, 25,
    //     (Font*)&Font_24_16_Console, str1_buf,
    //     Colour_BLUE, Colour_RED);

    // MOD pos and line
    sprintf(str1_buf, "Pos:  %4d", mod_order_position);
    fb_draw_string(
        &FB,
        10, 121,
        (Font*)&Font_24_16_Console, str1_buf,
        Colour_GREEN, Colour_BLUE);

    sprintf(str1_buf, "Line: %4d", mod_line);
    fb_draw_string(
        &FB,
        10, 145,
        (Font*)&Font_24_16_Console, str1_buf,
        Colour_RED, Colour_GREEN);

    // fb_draw_string(
    //     0, 97,
    //     (Font*)&Font_24_16_Console, str5_buf,
    //     Colour_WHITE, Colour_BLACK);
    // fb_draw_string(
    //     0, 121,
    //     (Font*)&Font_24_16_Console, str6_buf,
    //     Colour_WHITE, Colour_BLACK);

    // fb_draw_string(
    //     0, 145,
    //     (Font*)&Font_24_16_Console, str7_buf,
    //     Colour_WHITE, Colour_BLACK);
    // fb_draw_string(
    //     0, 169,
    //     (Font*)&Font_24_16_Console, str8_buf,
    //     Colour_WHITE, Colour_BLACK);

//     while (frame_line < 250 + clear_h) {
    for (int i = 0; i < 5; i++) {
        int x = get_rand_32() % (boxes_w - 30);
        int y = get_rand_32() % (boxes_h - 30);
        int w = get_rand_32() % (boxes_w - x);
        int h = get_rand_32() % (boxes_h - y);
        int c = get_rand_32() & 0xf;
        fb_draw_rectangle(&FB, x + boxes_x, y + boxes_y, w, h, c);
    }
    while (*frame_line < VA_X_POS + clear_h + 10) {
        int x = get_rand_32() % (boxes_w - 30);
        int y = get_rand_32() % (boxes_h - 30);
        int w = get_rand_32() % (boxes_w - x);
        int h = get_rand_32() % (boxes_h - y);
        int c = get_rand_32() & 0xf;
        fb_draw_rectangle(&FB, x + boxes_x, y + boxes_y, w, h, c);
    }

    sprintf(str1_buf, "VA");
    int ofs = 8;
    fb_draw_string(&FB, VA_X_POS - ofs, VA_Y_POS - ofs, arial_font, str1_buf, Colour_BLACK, Colour_TRANSPARENT);
    fb_draw_string(&FB, VA_X_POS,       VA_Y_POS - ofs, arial_font, str1_buf, Colour_BLACK, Colour_TRANSPARENT);
    fb_draw_string(&FB, VA_X_POS + ofs, VA_Y_POS - ofs, arial_font, str1_buf, Colour_BLACK, Colour_TRANSPARENT);
    fb_draw_string(&FB, VA_X_POS - ofs, VA_Y_POS, arial_font, str1_buf, Colour_BLACK, Colour_TRANSPARENT);
    fb_draw_string(&FB, VA_X_POS + ofs, VA_Y_POS, arial_font, str1_buf, Colour_BLACK, Colour_TRANSPARENT);
    fb_draw_string(&FB, VA_X_POS - ofs, VA_Y_POS + ofs, arial_font, str1_buf, Colour_BLACK, Colour_TRANSPARENT);
    fb_draw_string(&FB, VA_X_POS,       VA_Y_POS + ofs, arial_font, str1_buf, Colour_BLACK, Colour_TRANSPARENT);
    fb_draw_string(&FB, VA_X_POS + ofs, VA_Y_POS + ofs, arial_font, str1_buf, Colour_BLACK, Colour_TRANSPARENT);

    fb_draw_string(
        &FB,
        VA_X_POS, VA_Y_POS,
        arial_font, str1_buf,
        Colour_WHITE, Colour_TRANSPARENT);

    // start_time = get_absolute_time();
    // fb_draw_rectangle_a(&FB, previous_x2, BIG_TEXT_Y, clear_w, clear_h, Colour_BLACK);
    // sprintf(str7_buf, "%10lluus", absolute_time_diff_us(start_time, get_absolute_time()));

    // start_time = get_absolute_time();
    fb_draw_rectangle(&FB, previous_x2, BIG_TEXT_Y, clear_w, clear_h, Colour_BLACK);
    // sprintf(str8_buf, "%10lluus", absolute_time_diff_us(start_time, get_absolute_time()));

    // Draw big text
    uint16_t colour = (x / 10) & 0x7;
    if (colour == 0) { colour = 0x6; }

    fb_draw_string(
        &FB,
        x2 + BIG_TEXT_X_OFFSET, BIG_TEXT_Y,
        arial_font, big_text_buf,
        colour, Colour_BLACK);

    previous_x2 = x2;
    clear_w = get_line_width(arial_font, big_text_buf) + BIG_TEXT_X_OFFSET;
}
