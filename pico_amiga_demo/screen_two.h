#ifndef __SCREEN_TWO_H
#define __SCREEN_TWO_H

#include <stdlib.h>
#include "hdmi_defs.h"

#include "sprites_with_ketchup.h"

// #include "ang-font.h"
// static uint32_t *amiga_font = (uint32_t *)&AngFont;
// #define AMIGA_FONT_WORDS_PER_BITPLANE AngFont_words_per_bitplane
// #define AMIGA_FONT_PALETTE AngFont_RBG555_Palette
// #define AMIGA_FONT_WORDS_PER_LINE AngFont_words_per_line
// #define AMIGA_FONT_SPACING 1
// #define AMIGA_FONT_WIDTH 32
// #define AMIGA_FONT_HEIGHT 25
// #define AMIGA_FONT_CHARS_PER_LINE 10

extern uint16_t amiga_font_palette[];

typedef struct {
    uint16_t x;
    uint16_t y;
    uint16_t tx;
    uint16_t ty;
    uint16_t ex;
    uint16_t ey;
    uint16_t h;
    uint16_t bps;
    uint32_t *sprite_data;
    uint16_t *palette;
} Sprite;

#define SPRITES_FIRST_ROW 120
#define SPRITES_SECOND_ROW 200
#define SPRITES_THIRD_ROW 280

#define SPRITES_SPEED 3
#define SPRITES_SHAKE 2

extern Sprite *sprites1[];
extern Sprite *sprites2[];
extern Sprite *sprites3[];

#define SPRITE_NUMBER 7

#define SPRITE_STATE_MOVE_IN 1
#define SPRITE_STATE_GO_BACK 2
#define SPRITE_STATE_SHAKE 3

extern uint16_t sprite_state;

void fix_sprites(Sprite *sprites[]);

bool sprites_are_piled_up();

bool sprites_are_at_site();

void move_sprite(Sprite *sprite);

void move_sprites_in(Sprite **sprites);

void move_sprites_back(Sprite **sprites);

void move_sprites_shake(Sprite **sprites);

void prepare_second_screen(screen_definition *screen);

void draw_second_screen(screen_definition *screen, bool double_buffer_one_for_screen_two);

#endif
