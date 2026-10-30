#include "types.h"

void fn_8016018C(u8 *dst, const u8 *src, u32 n)
{
	u8 *d;
	const u8 *s;

	if (dst < src) {
		while (n--) {
			*dst++ = *src++;
		}
	} else {
		d = dst + n - 1;
		s = src + n - 1;
		while (n--) {
			*d-- = *s--;
		}
	}
}
