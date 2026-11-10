#include "types.h"

extern s32 fn_801CEA44(void *);
extern u32 fn_801CEB3C(s32, s32);
extern s32 fn_801DB198(void *, s32, s32, s32, s32);
extern s32 fn_801D6C4C(void *);

__declspec(section ".data") extern u8 lbl_8036C3E8[];

u32 fn_801D7034(void *a) {
    s32 r;
    s32 st;
    s32 zero;

    if (fn_801CEA44(a) != 0) {
        return fn_801CEB3C(0, 0xFF000133);
    }
    zero = 0;
    st = *(s32 *) ((u8 *) a + 0x48);
    if (st == 1) {
        r = zero;
        goto done;
    }
    if (st == 4) {
        r = fn_801DB198(a, 7, 7, 0, 0);
        if (r != 0) {
            goto check;
        }
    }
    r = zero;
    *(s32 *) ((u8 *) a + 0x48) = 1;
    *(s32 *) ((u8 *) a + 0x4C) = 1;
check:
    if (r != 0) {
        goto done;
    }
    *(s32 *) ((u8 *) a + 0x4C) = zero;
    *(s32 *) ((u8 *) a + 0x48) = zero;
    *(s32 *) (lbl_8036C3E8 + 0x1FC) = 1;
    r = fn_801D6C4C(a);
    *(s32 *) (lbl_8036C3E8 + 0x1FC) = 0;
    if (r != 0) {
        goto done;
    }
    r = zero;
done:
    *(s32 *) ((u8 *) a + 0x44) = 1;
    return (u32) r;
}
