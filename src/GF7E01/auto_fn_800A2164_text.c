#include "types.h"
extern void fn_80196640(s32, u32, u32, s32, s32);
extern s32 lbl_80385FFC;
extern u32 lbl_80386000;
extern u32 lbl_80386004;
u32 fn_800A2164(u32 arg0, u32 arg1) {
    if (lbl_80385FFC == 0) {
        lbl_80386000 = arg0;
        lbl_80386004 = arg1;
        fn_80196640(0x10100010, arg0, arg1, 0xB, 0);
        fn_80196640(0x10100011, lbl_80386000, lbl_80386004, 0xB, 0);
        fn_80196640(0x10100012, lbl_80386000, lbl_80386004, 0xB, 0);
        fn_80196640(0x10100013, lbl_80386000, lbl_80386004, 0xB, 0);
        lbl_80385FFC = 1;
    }
    return 0;
}
