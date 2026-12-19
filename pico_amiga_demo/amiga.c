#include "amiga.h"
#include "blit.h"
#include "font.h"


void draw_amiga_window(FrameBufferDef *FB, int x, int y, int w, int h, char * title, uint16_t foreground, uint16_t background, uint16_t black, uint16_t window_background) {

    fb_draw_rectangle(FB, x, y, w, h, foreground);
    fb_draw_rectangle(FB,
        x + AMIGA_BORDER_WIDTH,
        y + AMIGA_HEADER_HEIGHT,
        w - AMIGA_BORDER_WIDTH * 2,
        h - AMIGA_HEADER_HEIGHT - AMIGA_BORDER_HEIGHT,
        window_background);

    // resize button
    fb_draw_rectangle(FB,
        x + w - AMIGA_BORDER_WIDTH * 5 - AMIGA_BORDER_HEIGHT,
        y + h - AMIGA_BORDER_WIDTH * 3 - AMIGA_BORDER_HEIGHT * 4,
        AMIGA_BORDER_WIDTH * 4 + AMIGA_BORDER_HEIGHT,
        AMIGA_BORDER_WIDTH * 3 + AMIGA_BORDER_HEIGHT * 3, foreground);
    fb_draw_rectangle(FB,
        x + w - AMIGA_BORDER_WIDTH * 4 - AMIGA_BORDER_HEIGHT,
        y + h - AMIGA_BORDER_WIDTH * 3 - AMIGA_BORDER_HEIGHT * 3,
        AMIGA_BORDER_WIDTH + AMIGA_BORDER_HEIGHT,
        AMIGA_BORDER_WIDTH + AMIGA_BORDER_HEIGHT, black);

    int tx = x + w - AMIGA_BORDER_WIDTH * 3;
    int ty = y + h - AMIGA_BORDER_WIDTH * 2 - AMIGA_BORDER_HEIGHT * 2;

    fb_draw_rectangle(
        FB,
        tx,
        ty,
        AMIGA_BORDER_WIDTH * 2,
        AMIGA_BORDER_WIDTH * 2 + AMIGA_BORDER_HEIGHT, black);

    // close button
    fb_draw_rectangle(FB, x + AMIGA_BORDER_WIDTH, y + AMIGA_BORDER_HEIGHT, AMIGA_BORDER_WIDTH * 5, AMIGA_HEADER_HEIGHT - AMIGA_BORDER_WIDTH - AMIGA_BORDER_HEIGHT, background);
    fb_draw_rectangle(FB, x + AMIGA_BORDER_WIDTH * 2, y + AMIGA_BORDER_HEIGHT * 2, AMIGA_BORDER_WIDTH * 3, AMIGA_BORDER_WIDTH * 3, foreground);
    fb_draw_rectangle(FB, x + AMIGA_BORDER_WIDTH * 3, y + AMIGA_BORDER_WIDTH + AMIGA_BORDER_HEIGHT * 2, AMIGA_BORDER_WIDTH, AMIGA_BORDER_WIDTH, black);

    // up button
    fb_draw_rectangle(
        FB,
        x + w - AMIGA_BORDER_WIDTH * 6 - AMIGA_BORDER_HEIGHT,
        y + AMIGA_BORDER_HEIGHT,
        AMIGA_BORDER_WIDTH * 3 + AMIGA_BORDER_HEIGHT,
        AMIGA_BORDER_WIDTH * 2 + AMIGA_BORDER_HEIGHT * 2, black);
    fb_draw_rectangle(
        FB,
        x + w - AMIGA_BORDER_WIDTH * 4 - AMIGA_BORDER_HEIGHT,
        y + AMIGA_BORDER_HEIGHT * 2,
        AMIGA_BORDER_WIDTH * 3 + AMIGA_BORDER_HEIGHT,
        AMIGA_BORDER_WIDTH * 2 + AMIGA_BORDER_HEIGHT * 3, background);
    fb_draw_rectangle(
        FB,
        x + w - AMIGA_BORDER_WIDTH * 3 - AMIGA_BORDER_HEIGHT,
        y + AMIGA_BORDER_HEIGHT * 3,
        AMIGA_BORDER_WIDTH + AMIGA_BORDER_HEIGHT,
        AMIGA_BORDER_WIDTH * 2 + AMIGA_BORDER_HEIGHT, foreground);

    // divider
    fb_draw_rectangle(
        FB,
        x + w - AMIGA_BORDER_WIDTH * 8 - AMIGA_BORDER_HEIGHT,
        y,
        AMIGA_BORDER_WIDTH,
        AMIGA_HEADER_HEIGHT - AMIGA_BORDER_HEIGHT, background);

    // down button
    tx = x + w - AMIGA_BORDER_WIDTH * 8 - AMIGA_BORDER_HEIGHT;
    fb_draw_rectangle(
        FB,
        tx - AMIGA_BORDER_WIDTH * 6 - AMIGA_BORDER_HEIGHT,
        y + AMIGA_BORDER_HEIGHT,
        AMIGA_BORDER_WIDTH * 3 + AMIGA_BORDER_HEIGHT,
        AMIGA_BORDER_WIDTH * 2 + AMIGA_BORDER_HEIGHT * 2, background);
    fb_draw_rectangle(
        FB,
        tx - AMIGA_BORDER_WIDTH * 5 - AMIGA_BORDER_HEIGHT,
        y + AMIGA_BORDER_HEIGHT * 2,
        AMIGA_BORDER_WIDTH + AMIGA_BORDER_HEIGHT,
        AMIGA_BORDER_WIDTH * 2, foreground);
    fb_draw_rectangle(
        FB,
        tx - AMIGA_BORDER_WIDTH * 4 - AMIGA_BORDER_HEIGHT,
        y + AMIGA_BORDER_HEIGHT * 2,
        AMIGA_BORDER_WIDTH * 3 + AMIGA_BORDER_HEIGHT,
        AMIGA_BORDER_WIDTH * 2 + AMIGA_BORDER_HEIGHT * 3, black);

    // divider
    fb_draw_rectangle(
        FB,
        tx - AMIGA_BORDER_WIDTH * 8 - AMIGA_BORDER_HEIGHT,
        y,
        AMIGA_BORDER_WIDTH,
        AMIGA_HEADER_HEIGHT - AMIGA_BORDER_HEIGHT, background);

    fb_draw_string(
        FB,
        // x + AMIGA_BORDER_WIDTH * 8, y + AMIGA_BORDER_HEIGHT,
        x + AMIGA_BORDER_WIDTH * 8, y, // because text being too tall printing from the top
        (Font*)&Font_24_16_Console, title,
        background, foreground);

    int text_width = get_line_width((Font*)&Font_24_16_Console, title);

    tx = tx - AMIGA_BORDER_WIDTH * 9 - AMIGA_BORDER_HEIGHT * 2;
    int sx = x + AMIGA_BORDER_WIDTH * 8 + AMIGA_BORDER_HEIGHT;
    if (tx - sx - text_width > 0) {
        fb_draw_rectangle(
            FB,
            sx + text_width,
            y + AMIGA_BORDER_HEIGHT * 2,
            tx - sx - text_width,
            AMIGA_BORDER_HEIGHT * 2, background);
        fb_draw_rectangle(
            FB,
            sx + text_width,
            y + AMIGA_BORDER_HEIGHT * 6,
            tx - sx - text_width,
            AMIGA_BORDER_HEIGHT * 2, background);
    }
}
