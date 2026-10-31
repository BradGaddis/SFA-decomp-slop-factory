#include "types.h"

extern u8 lbl_802F9820[];

extern s32 fn_801514AC(s32 chan, u16 r4, void *cb);
extern void __CARDPutControlBlock(void *p, s32 arg1);

void DeleteCallback(s32 chan, s32 arg1)
{
	u8 *p;
	void *cb;

	p = lbl_802F9820 + chan * 0x110;
	cb = *(void **)(p + 0xD0);
	*(u32 *)(p + 0xD0) = 0;
	if (arg1 >= 0) {
		arg1 = fn_801514AC(chan, *(u16 *)(p + 0xBE), cb);
		if (arg1 >= 0) {
			return;
		}
	}
	__CARDPutControlBlock(p, arg1);
	if (cb != NULL) {
		((void (*)(s32, s32))cb)(chan, arg1);
	}
}
