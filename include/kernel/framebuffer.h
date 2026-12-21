#ifndef FRAMEBUFFER_H
#define FRAMEBUFFER_H

#include <kernel/mailbox.h>

// thanks LLD
//
// https://github.com/rockytriton/LLD/blob/main/rpi_bm/part17/src/drivers/video/video.c#L39

#define TEXT_COLOR 0xFFFFFFFF
#define BACK_COLOR 0xFF0055BB

#define SCREEN_WIDTH 640
#define SCREEN_HEIGHT 480
#define BPP 32

typedef struct {
	mailbox_tag tag;
	uint32_t xres;
	uint32_t yres;
} mailbox_fb_size;

typedef struct {
	mailbox_tag tag;
	uint32_t bpp;
} mailbox_fb_depth;

typedef struct {
	mailbox_tag tag;
	uint32_t pitch;
} mailbox_fb_pitch;

typedef struct {
	mailbox_tag tag;
	uint32_t base;
	uint32_t screen_size;
} mailbox_fb_buffer;

typedef struct {
	mailbox_fb_size res;
	mailbox_fb_size vres; //virtual resolution..
	mailbox_fb_depth depth;
	mailbox_fb_buffer buff;
	mailbox_fb_pitch pitch;
} mailbox_fb_request;

typedef enum {
    RED,
    GREEN,
    BLUE,
    WHITE,
    BLACK,
    YELLOW,
    CYAN,
    MAGENTA,
    ORANGE,
    PURPLE,
    PINK,
    BROWN,
    GREY,
    DARK_GREY,
    LIGHT_GREY,
    TRANSPARENT,

    COLOUR_COUNT
} colour;

static const uint32_t colours[COLOUR_COUNT] = {
    [RED]         = 0xFF0000FF,
    [GREEN]       = 0x00FF00FF,
    [BLUE]        = 0x0000FFFF,
    [WHITE]       = 0xFFFFFFFF,
    [BLACK]       = 0x000000FF,
    [YELLOW]      = 0xFFFF00FF,
    [CYAN]        = 0x00FFFFFF,
    [MAGENTA]     = 0xFF00FFFF,
    [ORANGE]      = 0xFFA500FF,
    [PURPLE]      = 0x800080FF,
    [PINK]        = 0xFFC0CBFF,
    [BROWN]       = 0xA52A2AFF,
    [GREY]        = 0x808080FF,
    [DARK_GREY]   = 0x404040FF,
    [LIGHT_GREY]  = 0xC0C0C0FF,
    [TRANSPARENT] = 0x00000000,
};

void init_framebuffer(uint32_t xres, uint32_t yres, uint32_t bpp);
void video_demo(void);

#endif
