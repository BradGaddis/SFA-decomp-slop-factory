#include "types.h"

extern u8 lbl_802A2B60[];
extern u8 lbl_802B2900[];

extern void fn_800C25B8(s32 arg0);
extern void fn_8003CFD0(void *arg0, void *arg1);
extern void fn_80106FBC(void *arg0);

void fn_801251C4(void *arg0) {
    u8 buf[0x80] __attribute__((aligned(16)));

    if (*(s8 *)((u8 *)arg0 + 0xFE) == 1) {
        if (lbl_802A2B60[0x142] != 5) {
            *(u8 *)((u8 *)arg0 + 0xFE) = 0;
            return;
        }
        fn_800C25B8(*(s32 *)((u8 *)arg0 + 0x104));
        fn_8003CFD0(lbl_802B2900, arg0);
        return;
    }
    fn_80106FBC(buf);
    if (*(s32 *)(buf + 0x6C) - *(s16 *)((u8 *)arg0 + 0x100) > 4) {
        fn_8003CFD0(lbl_802B2900, arg0);
    }
}
