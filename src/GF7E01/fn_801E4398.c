#include "types.h"

extern u8 lbl_8021B998[];
extern s32 fn_801E5250(s32);
extern void fn_801E0538(void *, ...);
extern s32 fn_801E3ED8(void);
extern s32 fn_801D947C(void *, s32, s32 *);
extern void fn_801E5338(s32);
extern s32 fn_801D6858(void *, s32);
extern void fn_801E3E14(s32);
extern void fn_801E5FEC(void *, s32);

void fn_801E4398(s32 arg0, s32 arg1) {
    u8 *base = lbl_8021B998;
    s32 sp8;
    void *temp_r30;
    u8 *argp;
    u8 *first;

    if (fn_801E5250(arg0) == 0) {
        fn_801E0538(base + 0xF4);
        return;
    }
    temp_r30 = *(void **)(arg0 + 0x40);
    if ((s8)*(u8 *)(arg0 + 0x76) == 0 && arg1 == 0) {
        return;
    }
    if (fn_801E3ED8() == 1 && *(s32 *)(arg0 + 0xC) == 1) {
        if (fn_801D947C(temp_r30, 6, &sp8) == 0) {
            if (sp8 == 1) {
                fn_801E5338(arg0);
            }
        } else {
            fn_801E5338(arg0);
        }
    }
    if (fn_801D6858(temp_r30, arg1) != 0) {
        fn_801E3E14(-0x136);
        first = base + 0x11C;
        argp = base + 0x144;
        if (arg1 == 1) {
            argp = base + 0x140;
        }
        fn_801E0538(first, argp);
    }
    fn_801E5FEC((void *)(arg0 + 0x294), arg1);
    *(u8 *)(arg0 + 0x76) = (u8)arg1;
}
