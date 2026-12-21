#include <kernel/framebuffer.h>
#include <kernel/kerio.h>
#include <kernel/peripheral.h>

static mailbox_fb_request fb_req;
#define FRAMEBUFFER ((volatile uint8_t *)BUS_ADDR(fb_req.buff.base))

void fill_screen(uint32_t colour)
{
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
        LOG("Allocated Buffer: %x - %d - %d", fb_req.buff.base, fb_req.buff.screen_size, fb_req.depth.bpp);
}
