#ifndef FRAMEBUFFER_H
#define FRAMEBUFFER_H

#include <kernel/mailbox.h>

// thanks LLD
//
// https://github.com/rockytriton/LLD/blob/main/rpi_bm/part17/src/drivers/video/video.c#L39

#define TEXT_COLOR 0xFFFFFFFF
#define BACK_COLOR 0xFF0055BB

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

void init_framebuffer(uint32_t xres, uint32_t yres, uint32_t bpp);

#endif
