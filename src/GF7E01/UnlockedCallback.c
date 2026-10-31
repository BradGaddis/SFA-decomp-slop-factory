#include "types.h"

extern u8 lbl_802F9820[];

extern BOOL EXILock(s32 chan, u32 dev, void *unlock_cb);
extern void __CARDUnlockedHandler(s32 chan, u32 dev);
extern s32 fn_8014EF20(s32 chan);

void UnlockedCallback(s32 chan, s32 result)
{
	u8 *p;
	void *cb;

	p = lbl_802F9820 + chan * 0x110;
	if (result >= 0) {
		*(void **)(p + 0xDC) = (void *)UnlockedCallback;
		if (!EXILock(chan, 0, (void *)__CARDUnlockedHandler)) {
			result = 0;
		} else {
			*(u32 *)(p + 0xDC) = 0;
			result = fn_8014EF20(chan);
		}
	}
	if (result >= 0) {
		return;
	}
	switch (*(u8 *)(p + 0x94)) {
	case 0x52:
		cb = *(void **)(p + 0xC8);
		if (cb != NULL) {
			*(u32 *)(p + 0xC8) = 0;
			((void (*)(s32))cb)(chan);
		}
		break;
	case 0xF3:
		break;
	case 0xF1:
	case 0xF2:
	case 0xF4:
		cb = *(void **)(p + 0xCC);
		if (cb != NULL) {
			*(u32 *)(p + 0xCC) = 0;
			((void (*)(s32))cb)(chan);
		}
		break;
	}
}
