#ifndef MAILBOX_H
#define MAILBOX_H

#include <stdint.h>

typedef struct {
	uint8_t channel : 4;
	uint32_t data : 28;
} mail_message_t;

mail_message_t mailbox_read(int channel);
void mailbox_init(void);

#endif // !MAILBOX_H
