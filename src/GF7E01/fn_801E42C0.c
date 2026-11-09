#include "types.h"

__declspec(section ".data") extern char lbl_8021BA28[];
__declspec(section ".data") extern char lbl_8021BA60[];
extern s32 fn_801E5250(void *);
extern u32 fn_801E4EE8(void *);
extern s32 fn_801A5F60(u32, u32, s32, s32 *, s32 *, s32 *);
extern u32 fn_801E0538(char *, ...);

void fn_801E42C0(u8 *arg0, u32 arg1, u32 arg2) {
    s32 sp10;
    s32 spC;
    s32 sp8;

    if (fn_801E5250(arg0) == 0) {
        fn_801E0538(lbl_8021BA60);
        return;
    }
    (*(void (**)(void *, u32)) (*(u32 *) arg0 + 0x3C))(arg0, fn_801E4EE8(arg0));
    if (fn_801A5F60(arg1, arg2, *(s32 *) ((u8 *) arg0 + 0x1B8), &sp10, &sp8, &spC) == 0) {
        *(s32 *) ((u8 *) arg0 + 0x1C4) = sp10;
        *(s32 *) ((u8 *) arg0 + 0x1C8) = sp8;
        *(s32 *) ((u8 *) arg0 + 0x1CC) = spC;
        *(s32 *) ((u8 *) arg0 + 0x1C0) = 1;
        return;
    }
    fn_801E0538(lbl_8021BA28);
}
