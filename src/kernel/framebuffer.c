#include <kernel/timer.h>
#include <kernel/framebuffer.h>
#include <kernel/kerio.h>
#include <kernel/peripheral.h>

static mailbox_fb_request fb_req;

__attribute__((optimize(0))) void video_draw_pixel(uint32_t x, uint32_t y,
						   uint32_t color)
{
	volatile uint8_t *frame_buffer =
		(uint8_t *)((fb_req.buff.base | 0x40000000) & ~0xC0000000);

	uint32_t pixel_offset = (x * (32 >> 3)) + (y * fb_req.pitch.pitch);

	if (fb_req.depth.bpp == 32) {
		uint8_t r = (color & 0xFF000000) >> 24;
		uint8_t g = (color & 0xFF0000) >> 16;
		uint8_t b = (color & 0xFF00) >> 8;
		uint8_t a = color & 0xFF;

		frame_buffer[pixel_offset++] = r;
		frame_buffer[pixel_offset++] = g;
		frame_buffer[pixel_offset++] = b;
		frame_buffer[pixel_offset++] = a;
	} else {
		frame_buffer[pixel_offset++] = (color >> 8) & 0xFF;
		frame_buffer[pixel_offset++] = (color & 0xFF);
	}
}

void video_demo(void) {
        while(1) {
                for (colour c = 0; c < COLOUR_COUNT; c++) {
                        for (uint32_t y = 0; y < SCREEN_HEIGHT; y++) {
                                for (uint32_t x = 0; x < SCREEN_WIDTH; x++) {
                                        video_draw_pixel(x, y, colours[c]);
                                }
                        }
                        udelay(1000000);
                }
        }
}

void init_framebuffer(uint32_t xres, uint32_t yres, uint32_t bpp)
{
	LOG("INITIALISING FRAMEBUFFER");

	fb_req.res.tag.tag_id =
		RPI_FIRMWARE_FRAMEBUFFER_SET_PHYSICAL_WIDTH_HEIGHT;
	fb_req.res.tag.req_size = 8;
	fb_req.res.tag.resp_size = 8;
	fb_req.res.xres = xres;
	fb_req.res.yres = yres;

	fb_req.vres.tag.tag_id =
		RPI_FIRMWARE_FRAMEBUFFER_SET_VIRTUAL_WIDTH_HEIGHT;
	fb_req.vres.tag.req_size = 8;
	fb_req.vres.tag.resp_size = 8;
	fb_req.vres.xres = xres;
	fb_req.vres.yres = yres;

	fb_req.depth.tag.tag_id = RPI_FIRMWARE_FRAMEBUFFER_SET_DEPTH;
	fb_req.depth.tag.req_size = 4;
	fb_req.depth.tag.resp_size = 4;
	fb_req.depth.bpp = bpp;

	fb_req.buff.tag.tag_id = RPI_FIRMWARE_FRAMEBUFFER_ALLOCATE;
	fb_req.buff.tag.req_size = 8;
	fb_req.buff.tag.resp_size = 4;
	fb_req.buff.base = 16;
	fb_req.buff.screen_size = 0;

	fb_req.pitch.tag.tag_id = RPI_FIRMWARE_FRAMEBUFFER_GET_PITCH;
	fb_req.pitch.tag.req_size = 4;
	fb_req.pitch.tag.resp_size = 4;
	fb_req.pitch.pitch = 0;

	mailbox_process((mailbox_tag *)&fb_req, sizeof(fb_req));

	LOG("Allocated Buffer: %x - %d - %d", fb_req.buff.base,
	    fb_req.buff.screen_size, fb_req.depth.bpp);
}
