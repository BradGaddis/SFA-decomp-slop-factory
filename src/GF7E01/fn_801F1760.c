#include "types.h"

extern s32 OSGetArenaHi(void);
extern s32 OSGetArenaLo(void);
extern s32 OSSetArenaLo(void*);
extern s32 fn_8012E9A8(s32, s32, s32);
extern void OSReport(s32, ...);
extern void fn_8012E91C(s32, s32);
extern void fn_8012E998(void);
extern void fn_8012EA18(s32, s32);
extern s32 lbl_80385790;
extern u8 lbl_8021C9A0[];
extern u8 lbl_8021C9D8[];

void fn_801F1760(s32 arg0) {
    u8 *temp_r3_2;
    s32 temp_r3;
    s32 temp_r31;
    s32 temp_r30;

    if ((s32) lbl_80385790 == -1) {
        OSReport((s32) lbl_8021C9A0);
        OSReport((s32) lbl_8021C9D8);
        temp_r31 = OSGetArenaLo();
        temp_r3 = OSGetArenaHi();
        temp_r3_2 = (unsigned char *) (fn_8012E9A8(temp_r31, temp_r3, 1));
        OSSetArenaLo(temp_r3_2);
        temp_r30 = temp_r3 & 0xFFFFFFE0;
        fn_8012EA18((s32) (temp_r3_2 + 0x1F) & 0xFFFFFFE0, temp_r30);
        fn_8012E998();
        OSSetArenaLo((void *) temp_r30);
    }
    fn_8012E91C(lbl_80385790, arg0);
}
