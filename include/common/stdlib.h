#ifndef STDLIB_H
#define STDLIB_H

#include <stdint.h>

typedef struct divmod_result {
	uint32_t div;
	uint32_t mod;
} divmod_t;

char *itoa(int i, int base);
divmod_t divmod(uint32_t dividend, uint32_t divisor);
void *memcpy(void *dest, const void *src, uint32_t bytes);

#endif // !STDLIB_H
