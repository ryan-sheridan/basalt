#include <common/stdlib.h>
#include <kernel/kerio.h>

// https://jsandler18.github.io/

__inline__ divmod_t divmod(uint32_t dividend, uint32_t divisor)
{
	divmod_t res;

	res.div = dividend / divisor;
	res.mod = dividend % divisor;

	return res;
}

char *itoa(int num, int base) // int to ascii
{
	static char intbuf[33];
	uint32_t j = 0, isneg = 0, i;
	divmod_t divmod_res;

	if (num == 0) {
		intbuf[0] = '0';
		intbuf[1] = '\0';
		return intbuf;
	}

	if (base == 10 && num < 0) {
		isneg = 1;
		num = -num;
	}

	i = (uint32_t)num;

	while (i != 0) {
		divmod_res = divmod(i, base);
		intbuf[j++] = (divmod_res.mod) < 10 ?
				      '0' + (divmod_res.mod) :
				      'a' + (divmod_res.mod) - 10;
		i = divmod_res.div;
	}

	if (isneg)
		intbuf[j++] = '-';

	if (base == 16) {
		intbuf[j++] = 'x';
		intbuf[j++] = '0';
	} else if (base == 8) {
		intbuf[j++] = '0';
	} else if (base == 2) {
		intbuf[j++] = 'b';
		intbuf[j++] = '0';
	}

	intbuf[j] = '\0';
	j--;
	i = 0;
	while (i < j) {
		isneg = intbuf[i];
		intbuf[i] = intbuf[j];
		intbuf[j] = isneg;
		i++;
		j--;
	}

	return intbuf;
}

void *memcpy(void *dest, const void *src,
	     uint32_t n) // move specified number of bytes from src to dest
{
	uint8_t *bdest = (uint8_t *)dest;
	uint8_t *bsrc = (uint8_t *)src;

	for (uint32_t i = 0; i < n; i++) {
		bdest[i] = bsrc[i];
	}

	return dest;
}
