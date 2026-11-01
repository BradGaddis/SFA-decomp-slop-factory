#include "types.h"

extern s32 fn_800203E4(s32 range);

void fn_80031188(u8 *buf, s32 size)
{
	s32 i;
	s32 a;
	s32 b;
	s32 n1;
	u8 tmp;

	for (i = 0; i < size; i++) {
		buf[i] = i;
	}
	if (size > 1) {
		n1 = size - 1;
		for (i = 0; i < 0x100; i++) {
			a = fn_800203E4(n1);
			b = fn_800203E4(n1);
			tmp = buf[a];
			buf[a] = buf[b];
			buf[b] = tmp;
		}
	}
}
