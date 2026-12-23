
#include <stdio.h>
#include <stdlib.h>
#include "pico/stdlib.h"
#include "pico/multicore.h"
#include "pico/rand.h"


#include "hardware/clocks.h"
#include "hardware/gpio.h"
#include "hardware/structs/xip_ctrl.h"
#include "hardware/vreg.h"

#include "check_bootsel_reset.h"

#include "blit.h"
#include "hdmi_hstx.h"
#include "hstx_data_island_queue.h"

#include "hdmi_defs.h"

#include "tracker.h"
#include "footsteps_mod.h"
// #include "pparanoy_mod.h"


#include "screen_one.h"
#include "screen_boing.h"
#include "screen_two.h"

#define ALIGNED __attribute__((aligned(4)))

#define VREG_VSEL VREG_VOLTAGE_1_30


uint16_t ALIGNED rgb_palette[] = {
    0x0000, 0x7c00, 0x03e0, 0x7fe0,
    0x001f, 0x7c1f, 0x03ff, 0x7fff,
    0x294a, 0x4000, 0x0200, 0x4200,
    0x0010, 0x4010, 0x0210, 0x5294,
};


screen_definition ALIGNED screen = {
    .bitplanes = 4,
    .bp0 = 0,
    .bp1 = 0,
    .bp2 = 0,
    .bp3 = 0,
    .bp4 = 0,
    .bp5 = 0,
    .fb_width = 1024,
    .fb_height = 600,
    .palette = (uint16_t*)&rgb_palette,
    .hdmi_def = &hdmi_timing_640x480p_60hz
    // .hdmi_def = &hdmi_timing_640x480p_60hz_2
    // .hdmi_def = hdmi_timing_800x600p_60hz
    // .hdmi_def = hdmi_timing_800x480p_60hz
    // .hdmi_def = &hdmi_timing_800x600p_reduced_60hz
    // .hdmi_def = &hdmi_timing_960x540p_60hz
    // .hdmi_def = &hdmi_timing_1024x600p_26hz
};


absolute_time_t start_time = 0;
// char str1_buf[16];
// char big_text_buf[16];

volatile int new_frame = 0;
volatile int frame_line = 0;


// #define BIG_TEXT_X 40
// #define BIG_TEXT_Y 290
// #define BIG_TEXT_X_OFFSET 30
// // #define BIG_TEXT_W_WIDTH 540
// #define BIG_TEXT_W_WIDTH 610
// #define BIG_TEXT_W_HEIGHT 152
//
// #define VA_X_POS 200
// #define VA_Y_POS 120

#define VERTICAL_SCROLL_DELAY 3
#define HORIZONTAL_SCROLL_DELAY 2

// -------------------------------------------------------------------------------------------------------------------------------------

#include "audio.h"
#include <math.h>

#define AUDIO_SAMPLE_RATE 48000
#define TONE_AMPLITUDE 6000

#define SINE_TABLE_SIZE 256
static int16_t sine_table[SINE_TABLE_SIZE];
static uint32_t audio_phase = 0;
static uint32_t phase_increment = 0;
static int audio_frame_counter = 0;

static int current_melody_length = KOROBEINIKI_LENGTH;
static int note_frames_remaining = 0;
static int melody_index = 0;

// #define SAMPLE_PTR 19516
// #define SAMPLE_SIZE 4290

#define SAMPLE_PTR 61814
#define SAMPLE_SIZE 14116

static int global_v_offset = 0;
static int global_v_offset_direction = 1;

static int global_h_offset = 0;
// static int global_h_offset = -900;
static int global_h_offset_direction = 1;


static void init_sine_table(void)
{
    for (int i = 0; i < SINE_TABLE_SIZE; i++) {
        float angle = (float)i * 2.0F * 3.14159265F / SINE_TABLE_SIZE;
        sine_table[i] = (int16_t)(sinf(angle) * TONE_AMPLITUDE);
    }
}

static inline int16_t get_sine_sample(void)
{
    if (phase_increment == 0) {
        return 0; // Rest
    }
    int16_t s = sine_table[(audio_phase >> 24) & 0xFF];
    audio_phase += phase_increment;
    return s;
}

static void generate_audio(hdmi_definition* hdmi_def) {

    while (hstx_di_queue_get_level() < 200) {
        audio_sample_t samples[4];
        run_tracker_loop(samples, 4);

        hstx_packet_t packet;
        audio_frame_counter = hstx_packet_set_audio_samples_cs_rate(&packet, samples, 4, audio_frame_counter, AUDIO_SAMPLE_RATE);

        hstx_data_island_t island;
        hstx_encode_data_island(screen.hdmi_def, &island, &packet, false, hdmi_def->di_hsync_active);
        hstx_di_queue_push(&island);
    }
}

static void advance_melody(void)
{
    if (--note_frames_remaining <= 0) {
        melody_index = (melody_index + 1) % current_melody_length;

        note_frames_remaining = current_melody[melody_index].duration;
        uint16_t freq = current_melody[melody_index].freq;
        if (freq > 0) {
            phase_increment = (uint32_t)(((uint64_t)freq << 32) / AUDIO_SAMPLE_RATE);
        } else {
            phase_increment = 0; // Rest
        }
    }
}

// -------------------------------------------------------------------------------------------------------------------------------------

#define STATE_INITIAL 0
#define STATE_UNROLL 1
#define STATE_SCREEN_ONE 2
#define STATE_SCREEN_ONE_PHASE_OUT 3
#define STATE_SCREEN_ONE_FADE_OUT 4
#define STATE_SCREEN_TWO_PRELUDE 5
#define STATE_SCREEN_TWO 6
#define STATE_SCREEN_BOING 7
#define STATE_SCREEN_BOING_FADE_OUT 8
#define STATE_STATIC_TOP 50

#define INITIAL_STATE_FRAMES 300  // 5 seconds
#define SCREEN_ONE_FRAMES 1200  // 20 seconds
#define STATE_SCREEN_TWO_PRELUDE_TIME 120 // 2 seconds
#define STATE_SCREEN_BOING_TIME 1200 // 2 seconds

#define UNROLL_CIRCLE_RADIUS 16

// volatile uint16_t state = STATE_INITIAL;
// volatile uint16_t state = STATE_SCREEN_ONE;
// volatile uint16_t state = STATE_STATIC_TOP;
volatile uint16_t state = STATE_SCREEN_TWO_PRELUDE;
// volatile uint16_t state = STATE_SCREEN_BOING;

uint16_t state_time = 0;
uint16_t unroll_v = 0;

bool double_buffer_one_for_screen_two = true;

int16_t _unroll_circle_table[UNROLL_CIRCLE_RADIUS] = {
    0, 0, 0, 0, 0, 1, 1, 2,
    2, 3, 4, 5, 6, 8, 10, 16
};


uint16_t fade_out_palette[32][16] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
};

void prepare_fade_out_palette(uint16_t *tmp_palette, uint16_t *palette) {
        for (int i = 0; i < 16; i++) {
            tmp_palette[i] = palette[i];
        }
        for (int p = 0; p < 32; p++) {
            int r = 0;
            int g = 0;
            int b = (31 - p) & 0x1f;

            int c = (b | (g << 5) | (r << 10)) & 0xffff;
            fade_out_palette[p][0] = c;
        }
        for (int i = 1; i < 16; i++) {
            int sc = palette[i];

            int sr = sc & 0x1f;
            int sg = (sc >> 5) & 0x1f;
            int sb = (sc >> 10) & 0x1f;

            for (int p = 0; p < 32; p++) {
                int r = (sr * (31 - p) / 48) & 0x1f;
                int g = (sg * (31 - p) / 48) & 0x1f;
                int b = (sb * (31 - p) / 48) & 0x1f;

                int c = (r | (g << 5) | (b << 10)) & 0xffff;
                fade_out_palette[p][i] = c;
            }
        }
}


void core1_main() {
    printf("Second core started.\n");
    int last_line = 2;
    int load_line, line_to_load;
    int vsync_lines = 0;

    int palette_effect_v_pos = 0;
    int palette_effect_v_pos_speed = 8;
    int palette_effect_v_pos_d = palette_effect_v_pos_speed;

    hdmi_definition *hdmi_def = screen.hdmi_def;

    hdmi_definition tmp_hdmi_def = {
        .h_sync_polarity = hdmi_def->h_sync_polarity,
        .v_sync_polarity = hdmi_def->v_sync_polarity,

	    .h_front_porch = hdmi_def->h_front_porch,
	    .h_sync_width = hdmi_def->h_sync_width,
	    .h_back_porch = hdmi_def->h_back_porch,
	    .h_active_pixels = hdmi_def->h_active_pixels,

        .v_front_porch = hdmi_def->v_front_porch,
        .v_sync_width = hdmi_def->v_sync_width,
        .v_back_porch = hdmi_def->v_back_porch,
        .v_active_lines = hdmi_def->v_active_lines,

        .v_total_lines = hdmi_def->v_total_lines,

        .bit_clk_khz = hdmi_def->bit_clk_khz,
        .clock_divisor = hdmi_def->clock_divisor,

        .dvi_only = hdmi_def->dvi_only,
        .di_hsync_active = hdmi_def->di_hsync_active,

        .cea_vic = hdmi_def->cea_vic,
        .sync_after_di = hdmi_def->sync_after_di
	};

    uint16_t ALIGNED tmp_palette[] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    for (int i = 0; i < 16; i++) {
        tmp_palette[i] = screen.palette[i];
    }

    screen_definition ALIGNED tmp_screen = {
        .bitplanes = screen.bitplanes,
        .bp0 = screen.bp0,
        .bp1 = screen.bp1,
        .bp2 = screen.bp2,
        .bp3 = screen.bp3,
        .bp4 = screen.bp4,
        .bp5 = screen.bp5,
        .fb_width =  screen.fb_width,
        .fb_height = screen.fb_height,
        .palette = tmp_palette,
        .hdmi_def = &tmp_hdmi_def
    };

    printf("Initialising HSTX...\n");
    hstx_hdmi_init(screen.hdmi_def);
    printf("Initialised HSTX.\n");
//     while (true) {
//         tight_loop_contents();
//     }

    vsync_lines = (screen.hdmi_def->v_total_lines - screen.hdmi_def->v_active_lines);

	while (true) {
        if (v_scanline != last_line) {
            last_line = v_scanline;
            load_line = v_scanline - vsync_lines;
            if (load_line == -1) {
                // last line before screen gets to be drawn
                new_frame = true;
                screen.palette[0] = 0x0;
                state_time++;

                // state machine transitions
                if (state == STATE_INITIAL && state_time >= INITIAL_STATE_FRAMES) {
                    state_time = 0;
                    state = STATE_UNROLL;
                } else if (state == STATE_UNROLL) {
                    unroll_v += 1;
                    if (unroll_v == screen.hdmi_def->v_active_lines) {
                        state_time = 0;
                        state = STATE_SCREEN_ONE;
                    }
                } else if (state == STATE_SCREEN_ONE && state_time >= SCREEN_ONE_FRAMES && palette_effect_v_pos >= 410) {
                    state_time = 0;
                    state = STATE_SCREEN_ONE_PHASE_OUT;
                    palette_effect_v_pos_d = -2;
                    global_v_offset_direction = -1;
                    global_h_offset_direction = -1;
                } else if (state == STATE_SCREEN_ONE_PHASE_OUT && global_h_offset <= 0 && global_v_offset <= 0 && palette_effect_v_pos <= -64) {
                    state_time = 0;
                    state = STATE_SCREEN_ONE_FADE_OUT;
                } else if (state == STATE_SCREEN_ONE_FADE_OUT) {
                    bool all_colours_are_zero = true;
                    for (int i = 0; i < 16; i++) {
                        if (screen.palette[i] != 0) {
                            all_colours_are_zero = false;
                        }
                    }
                    if (all_colours_are_zero) {
                        state_time = 0;
                        // state = STATE_SCREEN_TWO_PRELUDE;
                        state = STATE_SCREEN_BOING;
                        global_h_offset = -2000; // 15 seconds - while whole screen lasts 20 seconds
                        global_h_offset_direction = 2;
                    }
                } else if (state == STATE_SCREEN_BOING && state_time >= STATE_SCREEN_BOING_TIME) {
                    state_time = 0;
                    state = STATE_SCREEN_BOING_FADE_OUT;
                    for (int i = 0; i < 16; i++) {
                        tmp_palette[i] = BoingBall_Palette[i];
                    }
                    screen.palette = tmp_palette;
                } else if (state == STATE_SCREEN_BOING_FADE_OUT) {
                    bool all_colours_are_zero = true;
                    for (int i = 0; i < 16; i++) {
                        if (screen.palette[i] != 0) {
                            all_colours_are_zero = false;
                        }
                    }
                    if (all_colours_are_zero) {
                        state_time = 0;
                        state = STATE_SCREEN_TWO_PRELUDE;
                    }
                } else if (state == STATE_SCREEN_TWO_PRELUDE && state_time >= STATE_SCREEN_TWO_PRELUDE_TIME) {
                    global_h_offset = 0;
                    global_v_offset = 0;
                    tmp_screen.hdmi_def->h_active_pixels = screen.hdmi_def->h_active_pixels;

                    tmp_screen.bp0 = screen.bp0 + (screen.fb_width / FB_WORD_SIZE) * 384;
                    tmp_screen.bp1 = screen.bp1 + (screen.fb_width / FB_WORD_SIZE) * 384;
                    tmp_screen.bp2 = screen.bp2 + (screen.fb_width / FB_WORD_SIZE) * 384;

                    prepare_fade_out_palette((uint16_t *)&tmp_palette, (uint16_t *)&amiga_font_palette);

                    state_time = 0;
                    state = STATE_SCREEN_TWO;
                } else if (state == STATE_SCREEN_TWO) {
                    if (sprite_state == SPRITE_STATE_MOVE_IN && sprites_are_piled_up()) {
                        sprite_state = SPRITE_STATE_GO_BACK;
                        printf("Moving sprites state to SPRITE_STATE_GO_BACK\n");
                    } else if (sprite_state == SPRITE_STATE_GO_BACK && sprites_are_at_site()) {
                        sprite_state = SPRITE_STATE_SHAKE;
                        printf("Moving sprites state to SPRITE_STATE_SHAKE\n");
                    }
                }


                // Initialise frame for state!!!
                if (state == STATE_INITIAL) {
                    // Nothing to be initialised for this frame
                } else if (state == STATE_UNROLL) {
                    // Nothing to be initialised for this frame
                } else if (state == STATE_SCREEN_ONE || state == STATE_STATIC_TOP) {
                    palette_effect_v_pos += palette_effect_v_pos_d;
                    if (palette_effect_v_pos >= 416) { // => if (palette_effect_v_pos + 64 >= 480) {
                        palette_effect_v_pos_d = -palette_effect_v_pos_speed;
                    } else if (palette_effect_v_pos <= 0) {
                        palette_effect_v_pos_d = palette_effect_v_pos_speed;
                    }

                    global_v_offset += global_v_offset_direction;
                    if (global_v_offset <= 0) {
                        global_v_offset_direction = 1;
                    } else if (global_v_offset >= (screen.fb_height - screen.hdmi_def->v_active_lines) * VERTICAL_SCROLL_DELAY) {
                        global_v_offset_direction = -1;
                    }

                    global_h_offset += global_h_offset_direction;
                    if (global_h_offset <= 0) {
                        global_h_offset_direction = 1;
                    } else if (global_h_offset >= (screen.fb_width - screen.hdmi_def->h_active_pixels) * HORIZONTAL_SCROLL_DELAY) {
                        global_h_offset_direction = -1;
                    }
                } else if (state == STATE_SCREEN_ONE_PHASE_OUT) {
                    palette_effect_v_pos += palette_effect_v_pos_d;
                    if (palette_effect_v_pos <= -64) {
                        palette_effect_v_pos_d = 0;
                    }

                    global_v_offset += global_v_offset_direction;
                    if (global_v_offset <= 0) {
                        global_v_offset_direction = 0;
                    }

                    global_h_offset += global_h_offset_direction;
                    if (global_h_offset <= 0) {
                        global_h_offset_direction = 0;
                    }
                } else if (state == STATE_SCREEN_ONE_FADE_OUT) {
                    if (state_time % 2 == 0) {
                        for (int i = 0; i < 16; i++) {
                            uint16_t c = screen.palette[i];
                            int r = c & 0x1f;
                            int g = (c >> 5) & 0x1f;
                            int b = (c >> 10) & 0x1f;

                            if (r > 0) { r--; }
                            if (g > 0) { g--; }
                            if (b > 0) { b--; }
                            c = (r | (g << 5) | (b << 10)) & 0xffff;
                            screen.palette[i] = c;
                        }
                    }
                } else if (state == STATE_SCREEN_BOING) {
                    global_h_offset += global_h_offset_direction;
                } else if (state == STATE_SCREEN_BOING_FADE_OUT) {
                    if (state_time % 2 == 0) {
                        for (int i = 0; i < 16; i++) {
                            uint16_t c = screen.palette[i];
                            int r = c & 0x1f;
                            int g = (c >> 5) & 0x1f;
                            int b = (c >> 10) & 0x1f;

                            if (r > 0) { r--; }
                            if (g > 0) { g--; }
                            if (b > 0) { b--; }
                            c = (r | (g << 5) | (b << 10)) & 0xffff;
                            screen.palette[i] = c;
                        }
                    }

                } else if (state == STATE_SCREEN_TWO_PRELUDE) {

                } else if (state == STATE_SCREEN_TWO) {
                    if (double_buffer_one_for_screen_two) {
                        tmp_screen.bp0 = screen.bp0 + (screen.fb_width / FB_WORD_SIZE) * 384 + 1;
                        tmp_screen.bp1 = screen.bp1 + (screen.fb_width / FB_WORD_SIZE) * 384 + 1;
                        tmp_screen.bp2 = screen.bp2 + (screen.fb_width / FB_WORD_SIZE) * 384 + 1;
                    } else {
                        tmp_screen.bp0 = screen.bp0 + (screen.fb_width / FB_WORD_SIZE) * (384 + 64) + 1;
                        tmp_screen.bp1 = screen.bp1 + (screen.fb_width / FB_WORD_SIZE) * (384 + 64) + 1;
                        tmp_screen.bp2 = screen.bp2 + (screen.fb_width / FB_WORD_SIZE) * (384 + 64) + 1;
                    }
                    double_buffer_one_for_screen_two = !double_buffer_one_for_screen_two;
                    tmp_screen.palette = tmp_palette;
                    tmp_palette[0] = 0x0000;

                    if (sprite_state == SPRITE_STATE_MOVE_IN) {
                        move_sprites_in(sprites1);
                        move_sprites_in(sprites2);
                        move_sprites_in(sprites3);
                    } else if (sprite_state == SPRITE_STATE_GO_BACK) {
                        move_sprites_back(sprites1);
                        move_sprites_back(sprites2);
                        move_sprites_back(sprites3);
                    } else {
                        move_sprites_shake(sprites1);
                        move_sprites_shake(sprites2);
                        move_sprites_shake(sprites3);
                    }
                }
            }

            // Double buffering of scan line buffer used in IRQs
            line_to_load = last_line & 1;
            uint16_t *line_buffer = scan_line_double_buffer[line_to_load];

            if (load_line >= 0 && load_line < screen.fb_height) {
                // Visible lines only
                frame_line = load_line;
                __dmb();

                if (state == STATE_INITIAL) {
                    // Empty screen as scan line buffer is still empty
                } else if (state == STATE_UNROLL) {
                    uint16_t total_lines = screen.hdmi_def->v_active_lines;
                    bool overlap = false;

                    if (unroll_v * 2 < total_lines) {
                        overlap = true;
                    } else {
                        if (load_line < (unroll_v * 2 - total_lines)) {
                            overlap = false;
                        } else {
                            overlap = true;
                        }
                    }
                    if (load_line > unroll_v) {
                        // colour 0 lines after unroll_v
                        uint16_t colour0 = screen.palette[0];
                        for (int i = 0; i < screen.hdmi_def->h_active_pixels; i++) {
                            line_buffer[i] = colour0;
                        }
                    } else if (load_line <= unroll_v) {
                        uint32_t offset = load_line * screen.fb_width / 32;

                        uint16_t bit_offset = 0;
                        uint16_t load_line_unroll_v_diff = unroll_v - load_line;
                        if (load_line_unroll_v_diff < UNROLL_CIRCLE_RADIUS) {
                            // bit_offset = UNROLL_CIRCLE_RADIUS - _unroll_circle_table[load_line_unroll_v_diff];
                            bit_offset = _unroll_circle_table[15 - load_line_unroll_v_diff];
                        }

                        if (overlap) {
                            uint16_t last_unroll = total_lines - UNROLL_CIRCLE_RADIUS;
                            if (unroll_v >= last_unroll && load_line >= last_unroll) {
                                tmp_screen.hdmi_def->h_active_pixels = 32;
                                encode_4bp(
                                    line_buffer,
                                    &tmp_screen,
                                    offset,
                                    0);

                                tmp_screen.hdmi_def->h_active_pixels = screen.hdmi_def->h_active_pixels - 32;
                                offset = (unroll_v + unroll_v - load_line) * screen.fb_width / 32;
                                encode_4bp(
                                    line_buffer + (UNROLL_CIRCLE_RADIUS - bit_offset) * 2,
                                    &tmp_screen,
                                    offset,
                                    0);
                            } else {
                                uint16_t colour0 = screen.palette[0];
                                for (int i = 0; i < 32; i++) {
                                    line_buffer[i] = colour0;
                                }

                                tmp_screen.hdmi_def->h_active_pixels = 32;
                                encode_4bp(
                                    line_buffer + bit_offset,
                                    &tmp_screen,
                                    offset,
                                    0);

                                tmp_screen.hdmi_def->h_active_pixels = screen.hdmi_def->h_active_pixels - 32;
                                offset = (unroll_v + unroll_v - load_line) * screen.fb_width / 32;
                                encode_4bp(
                                    line_buffer + UNROLL_CIRCLE_RADIUS * 2 - bit_offset,
                                    &tmp_screen,
                                    offset,
                                    0);
                            }
                        } else {
                            uint32_t offset = load_line * screen.fb_width / 32;
                            encode_4bp(
                                line_buffer,
                                &screen,
                                offset,
                                0);
                        }
                    }
                } else if (state == STATE_SCREEN_ONE || state == STATE_SCREEN_ONE_PHASE_OUT || state == STATE_STATIC_TOP) {
                    if (load_line >= palette_effect_v_pos && load_line < palette_effect_v_pos + 32) {
                        screen.palette[0] = (load_line - palette_effect_v_pos) << 10 | (load_line - palette_effect_v_pos) << 5; // black to yellow
                    } else if (load_line >= palette_effect_v_pos + 32 && load_line < palette_effect_v_pos + 64) {
                        screen.palette[0] = (31 - (load_line - (palette_effect_v_pos + 32))) << 10 | (31 - (load_line - (palette_effect_v_pos + 32))) << 5; // yellow to black
                    }

                    uint16_t x_offset = global_h_offset / HORIZONTAL_SCROLL_DELAY;
                    uint16_t x_offset_bytes = x_offset >> 5;
                    uint16_t x_offset_bits = x_offset & 31;

                    uint32_t offset = x_offset_bytes + (load_line + global_v_offset / VERTICAL_SCROLL_DELAY) * screen.fb_width / 32;
                    encode_4bp(
                        line_buffer,
                        &screen,
                        offset,
                        x_offset_bits);
                } else if (state == STATE_SCREEN_ONE_FADE_OUT) {
                    uint16_t x_offset = global_h_offset / HORIZONTAL_SCROLL_DELAY;
                    uint16_t x_offset_bytes = x_offset >> 5;
                    uint16_t x_offset_bits = x_offset & 31;

                    uint32_t offset = x_offset_bytes + (load_line + global_v_offset / VERTICAL_SCROLL_DELAY) * screen.fb_width / 32;
                    encode_4bp(
                        line_buffer,
                        &screen,
                        offset,
                        x_offset_bits);
                } else if (state == STATE_SCREEN_TWO) {
                    if (load_line < 384) {
                        uint32_t offset = load_line * screen.fb_width / 32;
                        encode_4bp(
                            line_buffer,
                            &screen,
                            offset, 0);

                        Sprite **sprites;
                        if (load_line < SPRITES_SECOND_ROW - SPRITES_SPEED * 3) {
                            sprites = sprites1;
                        } else if (load_line < SPRITES_THIRD_ROW - SPRITES_SPEED * 3) {
                            sprites = sprites2;
                        } else {
                            sprites = sprites3;
                        }
                        for (int i = 0; i < SPRITE_NUMBER; i++) {
                            Sprite *sprite = sprites[i];
                            uint16_t y = sprite->y;
                            if (y > 0 && load_line >= y && load_line < y + sprite->h) {
                                encode_sprite_3bp(
                                    line_buffer + sprite->x,
                                    sprite->sprite_data + (load_line - y) * 3, // y * sprite->bps,
                                    sprite->palette);
                            }
                        }
                    } else if (load_line < 448) {
                        uint16_t x_offset = global_h_offset / HORIZONTAL_SCROLL_DELAY;
                        uint16_t x_offset_bytes = x_offset >> 5;
                        uint16_t x_offset_bits = x_offset & 31;
                        uint32_t offset = x_offset_bytes + 1 + (load_line - 384) * screen.fb_width / 32;
                        if (load_line >= 432) {
                            uint16_t local_line = (load_line - 432) * 2; // 0 - 32
                            tmp_palette[0] = local_line;
                        }
                        encode_4bp(
                            line_buffer,
                            &tmp_screen,
                            offset,
                            x_offset_bits);
                    } else if (load_line < 472) {
                        uint16_t scroll_line = (472 - load_line); // 384 + (31 - (load_line - 448))
                        uint32_t offset = scroll_line * 2 * screen.fb_width / 32;
                        uint16_t local_line = load_line - 448;
                        // uint16_t *palette_ptr = (uint16_t *)&fade_out_palette[local_line];
                        // tmp_screen.palette = palette_ptr;
                        tmp_screen.palette = (uint16_t *)&fade_out_palette[local_line];
                        encode_4bp(
                            line_buffer,
                            &tmp_screen,
                            offset,
                            (31 - local_line / 3));
                    } else {
                        uint16_t local_line = load_line - 448;
                        tmp_screen.palette = (uint16_t *)&fade_out_palette[local_line];
                        memset(line_buffer, 0, 640 * 2 + 32);
                    }
                } else if (state == STATE_SCREEN_BOING || state == STATE_SCREEN_BOING_FADE_OUT) {
                    int adjusted_global_h_offset = global_h_offset;
                    if (adjusted_global_h_offset < 0) {
                        adjusted_global_h_offset = 0;
                    } else if (adjusted_global_h_offset > 240) {
                        adjusted_global_h_offset = 240;
                    }

                    uint16_t x_offset = adjusted_global_h_offset;
                    uint16_t x_offset_bytes = x_offset >> 5;
                    uint16_t x_offset_bits = x_offset & 31;
                    uint32_t offset = x_offset_bytes + load_line * screen.fb_width / 32;

                    encode_4bp(
                        line_buffer,
                        &screen,
                        offset,
                        x_offset_bits);
                }
            } // else v_scanline between 0 and 20 (vsync_lines) => load_line between -20 and -1
        }
	}
}

uint32_t last_frame = 0;
bool prepared_screen_boing = false;
bool prepared_screen_two = false;


int main() {

	vreg_set_voltage(VREG_VSEL);

    set_sys_clock_khz(screen.hdmi_def->bit_clk_khz, false);
    clock_configure(
        clk_peri,
        0,                                                // No glitchless mux
        CLOCKS_CLK_PERI_CTRL_AUXSRC_VALUE_CLKSRC_PLL_SYS, // System PLL on AUX mux
        screen.hdmi_def->bit_clk_khz * 1000,              // Input frequency
        screen.hdmi_def->bit_clk_khz * 1000               // Output (must be same as no divider)
    );
    clock_configure(
        clk_hstx,
        0,                                                // No glitchless mux
        CLOCKS_CLK_PERI_CTRL_AUXSRC_VALUE_CLKSRC_PLL_SYS, // System PLL on AUX mux
        screen.hdmi_def->bit_clk_khz * 1000,              // Input frequency
        screen.hdmi_def->bit_clk_khz/screen.hdmi_def->clock_divisor * 1000                    // Output (must be same as no divider)
    );

    init_sine_table();
    note_frames_remaining = current_melody[0].duration;
    phase_increment = (uint32_t)(((uint64_t)current_melody[0].freq << 32) / AUDIO_SAMPLE_RATE);

    stdio_init_all();

    sleep_ms(1000);

    printf("\033[;H(C) Creative Sphere\n");

    printf("Starting...\n");
    sleep_ms(100);

    printf("Setting up tracker song...\n");
    setup_song((char *)&FOOTSTPS_MOD, sizeof(FOOTSTPS_MOD));
    printf("Tracker song set. Length %d bytes\n", sizeof(FOOTSTPS_MOD));
    // setup_song((char *)&PPARANOY_MOD, sizeof(PPARANOY_MOD));
    // printf("Tracker song length %d bytes\n", sizeof(PPARANOY_MOD));
    printf("Tracker song set.\n");

    printf("Clocks set. HSTX Clockspeed %ld\n", clock_get_hz(clk_hstx));

    gpio_set_function(47, GPIO_FUNC_XIP_CS1); // CS for PSRAM
    xip_ctrl_hw->ctrl |= XIP_CTRL_WRITABLE_M1_BITS;

    int bp_size = screen.fb_width * screen.fb_height / 8;

    // Deliberately allocated in the wrong oder to prove that we are not using bp0 + size of bitplane to get to bp1
    printf("Allocating bit plane 4 for %d bytes\n", bp_size);
    screen.bp3 = malloc(bp_size);
    printf("Allocating bit plane 3 for %d bytes\n", bp_size);
    screen.bp2 = malloc(bp_size);
    printf("Allocating bit plane 2 for %d bytes\n", bp_size);
    screen.bp1 = malloc(bp_size);
    printf("Allocating bit plane 1 for %d bytes\n", bp_size);
    screen.bp0 = malloc(bp_size);
    printf("Bit planes allocated");

	fb_setup_screen(&FB, screen, Colour_BLACK);

    printf("Result: fb_def->bit_planes=%d, fb_def->bp[0]=%lx, fb_def->bp[1]=%lx, fb_def->bp[2]=%lx\n", FB.bit_planes, (uint32_t)FB.bp[0], (uint32_t)FB.bp[1], (uint32_t)FB.bp[2]);

    fix_sprites(sprites1);
    fix_sprites(sprites2);
    fix_sprites(sprites3);

    printf("Starting second core...\n");
    multicore_launch_core1(core1_main);

	sleep_ms(10);

    printf("Preparing screen... \n");

    // Draw initial screen

    prepare_first_screen(&screen);

    printf("Starting first core loop...\n");

	while (true) {

        if (state == STATE_UNROLL || state == STATE_SCREEN_ONE || state == STATE_STATIC_TOP || state == STATE_SCREEN_ONE_PHASE_OUT || state == STATE_SCREEN_ONE_FADE_OUT) {
            draw_first_screen(&frame_line);
        } else if (state == STATE_SCREEN_BOING && !prepared_screen_boing) {
            prepare_boing_screen(&screen);
            prepared_screen_boing = true;
        } else if (state == STATE_SCREEN_BOING || state == STATE_SCREEN_BOING_FADE_OUT) {
            draw_boing_screen(&screen, &frame_line);
        } else if (state == STATE_SCREEN_TWO_PRELUDE && !prepared_screen_two) {
            prepare_second_screen(&screen);
            prepared_screen_two = true;
        } else if (state == STATE_SCREEN_TWO) {
            draw_second_screen(&screen, double_buffer_one_for_screen_two);
        }
        generate_audio(screen.hdmi_def);

        while (video_frame_count == last_frame) {
            generate_audio(screen.hdmi_def);
            tight_loop_contents();
        }
        last_frame = video_frame_count;
        advance_melody();

        // BOOTSEL reset
        check_bootsel_reset();
	}
}
