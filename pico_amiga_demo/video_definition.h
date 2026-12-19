#ifndef __VIDEO_DEFINITION_H
#define __VIDEO_DEFINITION_H

#define DVI_ONLY false
#define MODE_H_SYNC_POLARITY 0
#define MODE_H_ACTIVE_PIXELS 640
#define MODE_H_FRONT_PORCH   16
#define MODE_H_SYNC_WIDTH    64
#define MODE_H_BACK_PORCH    120

#define MODE_V_SYNC_POLARITY 0
#define MODE_V_ACTIVE_LINES 480
#define MODE_V_FRONT_PORCH   1
#define MODE_V_SYNC_WIDTH    3
#define MODE_V_BACK_PORCH    16

#define MODE_CEA_VIC 0
#define MODE_AVI_ASPECT_16_9 0

// #define CLOCKSPEED 252000  // 60Hz
// #define CLOCKSPEED 315000  // 75Hz
// #define CLOCKDIVISOR 2 // 60 or 75Hz

// 60Hz
// #define CLOCKSPEED 248000
// #define CLOCKDIVISOR 2

#define CLOCKSPEED 372000
#define CLOCKDIVISOR 3

// 60Hz
// #define CLOCKSPEED 504000
// #define CLOCKDIVISOR 4


// 1024x600 @ 26Hz

// #define DVI_ONLY true
//
// #define MODE_H_SYNC_POLARITY 0
// #define MODE_H_ACTIVE_PIXELS 1024
// #define MODE_H_FRONT_PORCH   40
// #define MODE_H_SYNC_WIDTH    40
// #define MODE_H_BACK_PORCH    40
//
// #define MODE_V_SYNC_POLARITY 0
// #define MODE_V_ACTIVE_LINES 600
// #define MODE_V_FRONT_PORCH   4
// #define MODE_V_SYNC_WIDTH    4
// #define MODE_V_BACK_PORCH    10
//
// #define MODE_CEA_VIC 0
// #define MODE_AVI_ASPECT_16_9 0
//
// #define CLOCKSPEED 372000
// #define CLOCKDIVISOR 4

#endif
