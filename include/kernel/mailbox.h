#ifndef MAILBOX_H
#define MAILBOX_H

#include <stdint.h>
#include <stdbool.h>

#define PROP_MSG_BUF_SIZE 0x2000

enum rpi_firmware_property_tag {
	RPI_FIRMWARE_PROPERTY_END = 0,
	RPI_FIRMWARE_GET_CLOCK_RATE = 0x00030002,
	RPI_FIRMWARE_FRAMEBUFFER_SET_PHYSICAL_WIDTH_HEIGHT = 0x00048003,
	RPI_FIRMWARE_FRAMEBUFFER_SET_VIRTUAL_WIDTH_HEIGHT = 0x00048004,
	RPI_FIRMWARE_FRAMEBUFFER_SET_DEPTH = 0x00048005,
	RPI_FIRMWARE_ALLOCATE_MEMORY = 0x0003000c,
	RPI_FIRMWARE_FRAMEBUFFER_ALLOCATE = 0x00040001,
	RPI_FIRMWARE_FRAMEBUFFER_GET_PITCH = 0x00040008,
	RPI_FIRMWARE_FRAMEBUFFER_SET_PALETTE = 0x0004800b,
};

typedef enum {
	RPI_FIRMWARE_STATUS_REQUEST = 0x00000000,
	RPI_FIRMWARE_RESPONSE_SUCCESS = 0x80000000,
	RPI_FIRMWARE_RESPONSE_ERROR = 0x80000001
} rpi_firmware_property_status;

typedef struct {
	uint32_t size;
	uint32_t code;
	uint8_t tags[0];
} property_buffer;

typedef struct {
	uint32_t tag_id;
	uint32_t req_size;
	uint32_t resp_size;
} mailbox_tag;

typedef struct {
	mailbox_tag tag;
	uint32_t cmd_id;
	uint32_t cmd_value;
} mailbox_generic;

typedef struct {
	mailbox_tag tag;
	uint32_t clock_id;
	uint32_t clock_rate;
} mailbox_clock;

typedef enum {
	RPI_FIRMWARE_CLOCK_EMMC = 1,
	RPI_FIRMWARE_CLOCK_UART = 2,
	RPI_FIRMWARE_CLOCK_ARM = 3,
	RPI_FIRMWARE_CLOCK_CORE = 4
} rpi_firmware_clock_id;

bool mailbox_process(mailbox_tag *tag, uint32_t tag_size);
bool mailbox_generic_command(uint32_t tag_id, uint32_t id, uint32_t *value);
uint32_t mailbox_clock_rate(rpi_firmware_clock_id clk);

#endif // !MAILBOX_H
