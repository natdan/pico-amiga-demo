#include <stdio.h>
#include <stdlib.h>

#include "pico/rand.h"

#include "screen_two.h"


// #include "one_more_amiga_fnt.h"
// static uint32_t *amiga_font = (uint32_t *)&One_More_Amiga_Fnt_Bitmap;
// #define AMIGA_FONT_WORDS_PER_BITPLANE One_More_Amiga_Fnt_Bitmap_words_per_bitplane
// #define AMIGA_FONT_WORDS_PER_LINE One_More_Amiga_Fnt_Bitmap_words_per_line
// #define AMIGA_FONT_PALETTE One_More_Amiga_Fnt_Bitmap_RBG555_Palette
// #define AMIGA_FONT_SPACING 3
// #define AMIGA_FONT_WIDTH 32
// #define AMIGA_FONT_HEIGHT 28
// #define AMIGA_FONT_CHARS_PER_LINE 10


int16_t _sine_table[16] = {
    0, 1, 3, 4, 6, 7, 8, 10,
    11, 12, 13, 14, 14, 15, 15, 15
};


Sprite sprite_s = {
    .x = 184, .y = SPRITES_FIRST_ROW,
    .sprite_data = (uint32_t *)&SpriteS
};

Sprite sprite_p = {
    .x = 224, .y = SPRITES_FIRST_ROW,
    .sprite_data = (uint32_t *)&SpriteP
};

Sprite sprite_r = {
    .x = 264, .y = SPRITES_FIRST_ROW,
    .sprite_data = (uint32_t *)&SpriteR
};

Sprite sprite_i = {
    .x = 304, .y = SPRITES_FIRST_ROW,
    .sprite_data = (uint32_t *)&SpriteI
};

Sprite sprite_t = {
    .x = 344, .y = SPRITES_FIRST_ROW,
    .sprite_data = (uint32_t *)&SpriteT
};

Sprite sprite_e = {
    .x = 384, .y = SPRITES_FIRST_ROW,
    .sprite_data = (uint32_t *)&SpriteE
};

Sprite sprite_s2 = {
    .x = 424, .y = SPRITES_FIRST_ROW,
    .sprite_data = (uint32_t *)&SpriteS
};

Sprite sprite_w = {
    .x = 244, .y = SPRITES_SECOND_ROW,
    .sprite_data = (uint32_t *)&SpriteW
};

Sprite sprite_i2 = {
    .x = 284, .y = SPRITES_SECOND_ROW,
    .sprite_data = (uint32_t *)&SpriteI
};

Sprite sprite_t2 = {
    .x = 324, .y = SPRITES_SECOND_ROW,
    .sprite_data = (uint32_t *)&SpriteT
};

Sprite sprite_h = {
    .x = 364, .y = SPRITES_SECOND_ROW,
    .sprite_data = (uint32_t *)&SpriteH
};

Sprite sprite_k = {
    .x = 184, .y = SPRITES_THIRD_ROW,
    .sprite_data = (uint32_t *)&SpriteK
};

Sprite sprite_e2 = {
    .x = 224, .y = SPRITES_THIRD_ROW,
    .sprite_data = (uint32_t *)&SpriteE
};

Sprite sprite_t3 = {
    .x = 264, .y = SPRITES_THIRD_ROW,
    .sprite_data = (uint32_t *)&SpriteT
};

Sprite sprite_c = {
    .x = 304, .y = SPRITES_THIRD_ROW,
    .sprite_data = (uint32_t *)&SpriteC
};

Sprite sprite_h2 = {
    .x = 344, .y = SPRITES_THIRD_ROW,
    .sprite_data = (uint32_t *)&SpriteH
};

Sprite sprite_u = {
    .x = 384, .y = SPRITES_THIRD_ROW,
    .sprite_data = (uint32_t *)&SpriteU
};

Sprite sprite_p2 = {
    .x = 424, .y = SPRITES_THIRD_ROW,
    .sprite_data = (uint32_t *)&SpriteP
};


Sprite sprite_null = {
    .x = 0, .y = 0,
    .h = 0, .bps = 0,
    .sprite_data = (uint32_t *)&SpriteS
};

Sprite *sprites1[] = {
    &sprite_s, &sprite_p, &sprite_r, &sprite_i, &sprite_t, &sprite_e, &sprite_s2
};

Sprite *sprites2[] = {
    &sprite_w, &sprite_i2, &sprite_t2, &sprite_h, &sprite_null, &sprite_null, &sprite_null
};

Sprite *sprites3[] = {
    &sprite_k, &sprite_e2, &sprite_t3, &sprite_c, &sprite_h2, &sprite_u, &sprite_p2
};

uint16_t sprite_state = SPRITE_STATE_MOVE_IN;

void fix_sprites(Sprite *sprites[]) {
    Sprite *first_sprite = sprites[0];
    uint16_t xo = 650 - first_sprite->x;
    for (int i = 0; i < SPRITE_NUMBER; i++) {
        Sprite *sprite = sprites[i];
        sprite->ex = sprite->x;
        sprite->ey = sprite->y;
        sprite->x = sprite->x + xo;
        sprite->tx = sprite->x;
        sprite->ty = sprite->y;
        uint32_t *sprite_data = sprite->sprite_data;
        uint32_t sprite_def = *sprite_data;
        sprite->h = sprite_def & 0xffff;
        sprite->bps = (sprite_def >> 16) & 0xffff;
        sprite->sprite_data = sprite_data + 1; // Skip beginning
        uint32_t *palette_start = sprite_data + 1 + sprite->h * sprite->bps;
        sprite->palette = (uint16_t *)palette_start;
    }
}

bool sprites_are_piled_up() {
    Sprite *prev_sprite = sprites1[0];
    for (int i = 1; i < SPRITE_NUMBER; i++) {
        Sprite *sprite = sprites1[i];
        if (abs(sprite->tx - prev_sprite->x) > 17) {
            return false;
        //} else {
        //    printf("s: %d x: %d px: %d\n", i, sprite->x, prev_sprite->x);
        }
        prev_sprite = sprite;
    }
    return true;
}

bool sprites_are_at_site() {
    for (int i = 1; i < SPRITE_NUMBER; i++) {
        Sprite *sprite = sprites1[i];
        if (abs(sprite->tx - sprite->ex) > SPRITES_SPEED) {
            return false;
        }
        if (abs(sprite->ty - sprite->ey) > SPRITES_SPEED) {
            return false;
        }
    }
    return true;
}

void move_sprite(Sprite *sprite) {
    int32_t r = get_rand_32();
    int16_t dx = ((r & 8) - 4) / 3;
    int16_t dy = (((r >> 4) & 8) - 3) / 3;

    sprite->x += dx;
    if (sprite->x - sprite->tx > SPRITES_SHAKE) {
        sprite->x = sprite->tx + SPRITES_SHAKE;
    } else if (sprite->x - sprite->tx < -SPRITES_SHAKE) {
        sprite->x = sprite->tx - SPRITES_SHAKE;
    }

    sprite->y += dy;
    if (sprite->y - sprite->ty > SPRITES_SHAKE) {
        sprite->y = sprite->ty + SPRITES_SHAKE;
    } else if (sprite->y - sprite->ty < -SPRITES_SHAKE) {
        sprite->y = sprite->ty - SPRITES_SHAKE;
    }

    // sprite->x = sprite->tx;
    // sprite->y = sprite->ty;
}

void move_sprites_in(Sprite **sprites) {
    Sprite *first_sprite = sprites[0];
    Sprite *prev_sprite = sprites[0];

    for (int i = 0; i < SPRITE_NUMBER; i++) {
        Sprite *sprite = sprites[i];

        if ((sprite == prev_sprite && sprite->tx > sprite->ex) || (abs(sprite->tx - prev_sprite->tx) > 15 && sprite->tx > first_sprite->ex)) {
            sprite->tx -= SPRITES_SPEED;
        }
        move_sprite(sprite);

        prev_sprite = sprite;
    }
}

void move_sprites_back(Sprite **sprites) {
    for (int i = 0; i < SPRITE_NUMBER; i++) {
        Sprite *sprite = sprites[i];

        if (sprite->tx < sprite->ex) {
            sprite->tx += SPRITES_SPEED;
        }

        move_sprite(sprite);
    }
}

void move_sprites_shake(Sprite **sprites) {
    for (int i = 0; i < SPRITE_NUMBER; i++) {
        Sprite *sprite = sprites[i];

        move_sprite(sprite);
    }
}


typedef struct {
    int16_t x;
    int16_t y;
    int16_t dx;
    int16_t dy;
} star;

#define NUMBER_OF_STARS 500
star stars[NUMBER_OF_STARS] = {};


#include "ang-font.h"
static uint32_t *amiga_font = (uint32_t *)&AngFont;
#define AMIGA_FONT_WORDS_PER_BITPLANE AngFont_words_per_bitplane
#define AMIGA_FONT_PALETTE AngFont_RBG555_Palette
#define AMIGA_FONT_WORDS_PER_LINE AngFont_words_per_line
#define AMIGA_FONT_SPACING 1
#define AMIGA_FONT_WIDTH 32
#define AMIGA_FONT_HEIGHT 25
#define AMIGA_FONT_CHARS_PER_LINE 10

#define FONT_SIN_FACTOR 1

uint16_t amiga_font_palette[16];

int scrolled_pixels = 0;
int scroll_speed = 4;
int scroll_text_ptr = 0;
int scroll_sin_pos = -1;
int scroll_sin_char_offset = 0;
int scroll_sin_char_offset_frame = 0;

char *scroll_text =
    "                                        " // 40 chars
    "HELLO 2027! "
    "\x08 And now lots of wavy text that goes on and on until someone turns the waves off\x09 like this...                    \n";

int max_stars_per_frame = 100;
int new_stars_per_frame = 25;

// uint16_t ALIGNED starfield_palette[] = {
//     0x0000, 0x2108, 0x318c, 0x4210,
//     0x5294, 0x6318, 0x739c, 0x7fff
// };

#define ALIGNED __attribute__((aligned(4)))

uint16_t ALIGNED starfield_palette[] = {
    0x0000, 0x1084, 0x2108, 0x318c,
    0x4210, 0x5294, 0x6318, 0x7fff
};

void prepare_second_screen(screen_definition *screen) {
    fb_clear(&FB, Colour_BLACK);
    for (int i = 0; i < NUMBER_OF_STARS; i++) {
        stars[i].x = 0;
        stars[i].y = 0;
    }
    screen->palette = starfield_palette;
    printf("Prepared second screen\n");
    for (int i = 0; i < 8; i++) {
        amiga_font_palette[i] = AMIGA_FONT_PALETTE[i];
    }
}

#define MAX_START_DELTA_SPEED 2

void draw_stars(screen_definition *screen) {
    uint16_t width = screen->hdmi_def->h_active_pixels * 32;
    uint16_t height = (screen->hdmi_def->v_active_lines - 64 - 32) * 32;

    int no_of_drawn_stars = 0;
    int no_of_new_stars = 0;
    for (int i = 0; i < NUMBER_OF_STARS; i++) {
        star *s = &stars[i];
        uint16_t x = s->x;
        uint16_t y = s->y;
        if (x == 0 && y == 0) {
            if (new_stars_per_frame > 0) {
                s->x = width / 2;
                s->y = height / 2;

                int16_t dx = get_rand_32() % (32 * MAX_START_DELTA_SPEED * 2) - 32 * MAX_START_DELTA_SPEED;
                int16_t dy = get_rand_32() % (32 * MAX_START_DELTA_SPEED * 2) - 32 * MAX_START_DELTA_SPEED;
                int16_t c = get_rand_32() & 0x7;
                if (c == 0) { c = 0x7; }
                dy *= 8; // make space for colour
                dy |= c; // use brilliant white for colour
                s->dx = dx;
                s->dy = dy;
                new_stars_per_frame--;
                no_of_new_stars++;
            }
        } else {
            uint16_t c = s->dy & 0x7;
            fb_clear_point(&FB, x >> 5, y >> 5);
            x = x + s->dx;
            y = y + s->dy / 8;

            if (x < 0 || x >= width || y < 0 || y >= height) {
                s->x = 0;
                s->y = 0;
            } else {
                s->x = x;
                s->y = y;
                fb_draw_point(&FB, x >> 5, y >> 5, c);
                no_of_drawn_stars++;
            }
        }
    }
}

void draw_char(
    char c,
    uint16_t dx, uint16_t dy) {

    if (c >= 'a' && c <= 'z') {
        c -= 32;
    }
    if (c >= 'A' && c <= 'Z') {
        c -= 65; // Starts at 0
    } else if (c >= '0' && c <= '9') {
        c -= 18; // Starts at 30
    } else if (c == '!') {
        c = 26;
    } else if (c == '?') {
        c = 27;
    } else if (c == ':') {
        c = 28;
    } else if (c == ':') {
        c = 29;
    } else if (c == '"') {
        c = 40;
    } else if (c == '(') {
        c = 41;
    } else if (c == ')') {
        c = 42;
    } else if (c == ',') {
        c = 43;
    } else if (c == '-') {
        c = 44;
    } else if (c == '.') {
        c = 45;
    } else if (c == '\'') {
        c = 46;
    } else if (c == ' ') {
        c = 49;
    } else {
        c = 49;
    }
    int sx = (c % AMIGA_FONT_CHARS_PER_LINE) * AMIGA_FONT_WIDTH;  // 10 chars per source line - each char 32 bits wide
    int sy = (c / AMIGA_FONT_CHARS_PER_LINE) * AMIGA_FONT_HEIGHT;  // 10 chars per source line - each char 28 lines high

    for (int i = 0; i < 3; i++) {
        fb_blit(
            dx, dy,
            FB.words_per_line,
            FB.bp[i],
            sx, sy,
            AMIGA_FONT_WIDTH, AMIGA_FONT_HEIGHT,
            AMIGA_FONT_WORDS_PER_LINE,
            amiga_font + AMIGA_FONT_WORDS_PER_BITPLANE * i,
            BLIT_OP_NORMAL);
    }
}

void draw_second_screen(screen_definition *screen, bool double_buffer_one_for_screen_two) {
    new_stars_per_frame = max_stars_per_frame;

    draw_stars(screen);
    int screen_sy;
    int screen_dy;
    if (double_buffer_one_for_screen_two) {
        screen_sy = 384;
        screen_dy = 448;
    } else {
        screen_sy = 448;
        screen_dy = 384;
    }

    fb_draw_rectangle(&FB, 0, screen_dy, screen->hdmi_def->h_active_pixels + 64 + 32, 64, 0);

    scrolled_pixels += scroll_speed;

    if (scrolled_pixels >= AMIGA_FONT_WIDTH + AMIGA_FONT_SPACING) { // AMIGA_FONT_WIDTH + 3 extra pixels for spacing
        bool char_is_command = true;
        char c;
        scroll_text_ptr++;
        while (char_is_command) {
            c = scroll_text[scroll_text_ptr];
            if (c == '\x08') {
                scroll_sin_pos = 0;
                scroll_text_ptr++;
            } else if (c == '\x09') {
                scroll_sin_pos = -1;
                scroll_text_ptr++;
            } else if (c == '\n') {
                scroll_text_ptr = 40; // Skip initial spaces added for sprites effects
                scroll_text_ptr++;
            } else {
                char_is_command = false;
            }
        }

        scrolled_pixels = 0;
        if (scroll_sin_pos >= 0) {
            scroll_sin_pos++;
            if (scroll_sin_pos >= 64) {
                scroll_sin_pos = 0;
            }
        }
    }

    int pos = scroll_sin_pos + scroll_sin_char_offset;
    pos = pos % 64;

    int p = scroll_text_ptr;
    int tx = screen->hdmi_def->h_active_pixels + 64 - scrolled_pixels;
    int ty = screen_dy;
    while (tx > 0) {
        char c = ' ';
        bool char_is_drawn = false;
        while (p >= 0 && !char_is_drawn) {
            c = scroll_text[p];
            if (c >= ' ') {
                int xo = 16;
                if (scroll_sin_pos >=0) {
                    if (pos >= 0 && pos < 16 * FONT_SIN_FACTOR) {
                        xo = 16 - _sine_table[pos / FONT_SIN_FACTOR];
                        pos += 1;
                    } else if (pos >= 16 * FONT_SIN_FACTOR && pos < 32 * FONT_SIN_FACTOR) {
                        xo = 16 - _sine_table[31 - pos / FONT_SIN_FACTOR];
                        pos += 1;
                    } else if (pos >= 32 * FONT_SIN_FACTOR && pos < 48 * FONT_SIN_FACTOR) {
                        xo = 16 + _sine_table[pos / FONT_SIN_FACTOR - 32];
                        pos += 1;
                    } else if (pos >= 48 * FONT_SIN_FACTOR && pos < 64 * FONT_SIN_FACTOR) {
                        xo = 16 + _sine_table[63 - pos / FONT_SIN_FACTOR];
                        pos += 1;
                    }
                    pos = pos % 64;
                }
                draw_char(c, tx, ty + xo);
                char_is_drawn = true;
            }
            p--;
        }
        tx -= AMIGA_FONT_WIDTH + AMIGA_FONT_SPACING;
        pos += 2;
        pos = pos % 64;
    }
    scroll_sin_char_offset += 1;
    scroll_sin_char_offset = scroll_sin_char_offset % 64;
}
