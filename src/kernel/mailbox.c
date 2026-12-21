#include "mailbox.h"
#include <stdint.h>
#include <kernel/kerio.h>
#include <kernel/peripheral.h>
#include <common/stdlib.h>
#include <stdbool.h>
#include <kernel/timer.h>

typedef struct {
	volatile uint32_t read;
	volatile uint32_t res[5];
	volatile uint32_t status;
	volatile uint32_t config;
	volatile uint32_t write;
} mailbox_regs;

static mailbox_regs *mailbox_base(void)
{
	return (mailbox_regs *)(PERIPHERAL_BASE + MAILBOX_OFFSET);
}

// shared DMA buffer sent to VideoCore
static uint32_t prop_msg_buf[PROP_MSG_BUF_SIZE]
	__attribute__((aligned(16))); // make 16 byte aligned

#define MAILBOX_FULL 0x80000000
#define MAILBOX_EMPTY 0x40000000

#define MAIL_POWER 0x0	 // Mailbox Channel 0: Power Management Interface
#define MAIL_FB 0x1	 // Mailbox Channel 1: Frame Buffer
#define MAIL_VUART 0x2	 // Mailbox Channel 2: Virtual UART
#define MAIL_VCHIQ 0x3	 // Mailbox Channel 3: VCHIQ Interface
#define MAIL_LEDS 0x4	 // Mailbox Channel 4: LEDs Interface
#define MAIL_BUTTONS 0x5 // Mailbox Channel 5: Buttons Interface
#define MAIL_TOUCH 0x6	 // Mailbox Channel 6: Touchscreen Interface
#define MAIL_COUNT 0x7	 // Mailbox Channel 7: Counter
#define MAIL_TAGS 0x8	 // Mailbox Channel 8: Tags (ARM to VC)

static void mailbox_write(uint8_t channel, uint32_t data)
{
	while (mailbox_base()->status & MAILBOX_FULL)
		;
	// channel is the last nibble of the data
	mailbox_base()->write = ((data & 0xFFFFFFF0) | (channel & 0xF));
}

static bool mailbox_wait_for_data(void) {
        for(int spins = 0; spins < 10000000; spins++) {
                if(!(mailbox_base()->status & MAILBOX_EMPTY))
                        return true;
        }
        return false;
}

static uint32_t mailbox_read(uint8_t channel)
{
	while (1) {
                if(!mailbox_wait_for_data()) {
                        LOG("mailbox: timeout waiting for reply");
                        return 0;
                }

		uint32_t data = mailbox_base()->read;
		uint8_t read_channel = (uint8_t)(data & 0xF);

		if (read_channel != channel)
			continue;

		return data & 0xFFFFFFF0;
	}
}

#define TAG_OFFSET_WORDS 2			// after size + code
#define MSG_HEADER_WORDS (TAG_OFFSET_WORDS + 1) // + tag id
#define BUS_ADDR(p) (((uint32_t)(p) & ~0xC0000000u) | 0x40000000u)

bool mailbox_process(mailbox_tag *tag, uint32_t tag_size)
{
	int header_size_bytes = MSG_HEADER_WORDS * sizeof(uint32_t);
	uint32_t buffer_size_bytes = tag_size + header_size_bytes;

	memcpy(&prop_msg_buf[TAG_OFFSET_WORDS], tag, tag_size);

	property_buffer *msg = (property_buffer *)prop_msg_buf;
	msg->size = buffer_size_bytes;
	msg->code = RPI_FIRMWARE_STATUS_REQUEST;

	prop_msg_buf[(tag_size + header_size_bytes) / 4 - 1] =
		RPI_FIRMWARE_PROPERTY_END;

	// wait for all writes to finish plz
	// pain and suffering with 0 code change and different output
	__asm volatile("dsb sy" ::: "memory");

	mailbox_write(MAIL_TAGS, BUS_ADDR(prop_msg_buf));

	mailbox_read(MAIL_TAGS);

	if (msg->code != RPI_FIRMWARE_RESPONSE_SUCCESS)
		return false;

	memcpy(tag, prop_msg_buf + TAG_OFFSET_WORDS, tag_size);

	if ((tag->resp_size >> 24) != 0x80)
		return false;

	return true;
}

bool mailbox_generic_command(uint32_t tag_id, uint32_t id, uint32_t *value)
{
	mailbox_generic cmd;
	cmd.tag.tag_id = tag_id;
	cmd.tag.req_size = sizeof(mailbox_generic) - sizeof(mailbox_tag);
	cmd.tag.resp_size = 0;

	cmd.cmd_id = id;
	cmd.cmd_value = *value;

	if (!mailbox_process(&cmd.tag, sizeof(cmd))) {
		LOG("FAILED TO PROCESS: %x", tag_id);
		return false;
	}

	*value = cmd.cmd_value;
	return true;
}

uint32_t mailbox_clock_rate(rpi_firmware_clock_id clk)
{
	mailbox_clock cmd;

	cmd.tag.tag_id = RPI_FIRMWARE_GET_CLOCK_RATE;
	cmd.tag.req_size = sizeof(cmd) - sizeof(cmd.tag);
	cmd.tag.resp_size = 0;

	cmd.clock_id = clk;

	if (!mailbox_process(&cmd.tag, sizeof(cmd)))
		return 0;

	return cmd.clock_rate;
}
