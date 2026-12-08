#ifndef STDLIB_H
#define STDLIB_H

#include <stdint.h>

typedef struct divmod_result {
	uint32_t div;
	uint32_t mod;
} divmod_t;

char *itoa(int i, int base);
divmod_t divmod(uint32_t dividend, uint32_t divisor);

#endif // !STDLIB_H
