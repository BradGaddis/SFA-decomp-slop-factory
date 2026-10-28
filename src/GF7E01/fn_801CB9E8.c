#include "types.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))

extern void fn_801B0C68(void *dst, void *src, s32 len);
extern void fn_801AA83C(void *a, s32 len, void *b, void *c);

void fn_801CB9E8(void *self, void *src, s32 len, s32 *outLen)
{
	u32 ctx;
	u32 obj;
	s64 sp10;
	s32 sp8;
	void *dst;
	s32 n;

	ctx = *(u32 *)((u8 *)self + 0x1FFC);
	obj = *(u32 *)(ctx + 4);
	(*(void (**)(u32, u32, u32, u32))(*(u32 *)obj + 0x18))(obj, 0,
	                                                       *(u32 *)(ctx + 8),
	                                                       (u32)&sp10);
	dst = (void *)((s32 *)&sp10)[0];
	n = MIN(len, ((s32 *)&sp10)[1]);
	n = MIN(n, 0x19000);
	fn_801B0C68(dst, src, n);
	if (n == 0) {
		(*(void (**)(u32, u32, u32))(*(u32 *)obj + 0x1C))(obj, 0, (u32)&sp10);
	} else {
		fn_801AA83C(&sp10, n, &sp10, &sp8);
		(*(void (**)(u32, u32, u32))(*(u32 *)obj + 0x20))(obj, 1, (u32)&sp10);
		(*(void (**)(u32, u32, u32))(*(u32 *)obj + 0x1C))(obj, 0, (u32)&sp8);
	}
	*(u32 *)(ctx + 0x48) += n;
	*outLen = n;
}
