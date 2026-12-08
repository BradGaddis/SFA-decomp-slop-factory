#include "types.h"

extern s32 fn_80040EE0();
extern void fn_8003E054();
extern u32 fn_8003DBF4();
extern void fn_80043F24();
extern u32 fn_8003DBDC();
extern s32 fn_80059138();
extern void fn_8003CFD0();
extern void fn_8008FD50();

__declspec(section ".sdata") extern u32 lbl_80385D5C;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const f32 lbl_80387674;
extern const f32 lbl_8038767C;
extern const f32 lbl_80387688;
extern const f32 lbl_8038768C;
extern f32 lbl_80387690;
extern f32 lbl_80385AF8;

void fn_80043D24(u8 *arg0) {
    s32 st;
    f32 a;

    if ((u32) fn_80040EE0(arg0) == 0U) {
        goto end;
    }
    if (lbl_80385D5C == 0U) {
        goto end;
    }
    switch (M2C_FIELD(arg0, s32 *, 0x34)) {
    case 0:
        a = lbl_80387674;
        fn_8003E054(0xFF, a, a, lbl_80387688, lbl_8038768C);
        M2C_FIELD(arg0, s32 *, 0x34) = M2C_FIELD(arg0, s32 *, 0x34) + 1;
        break;
    case 1:
        M2C_FIELD(arg0, u32 *, 0x18C) = fn_8003DBF4(M2C_FIELD(&lbl_802A2B60, u32 *, 0x178), 0xFF, 0, 1, lbl_80387690);
        fn_80043F24(arg0);
        M2C_FIELD(arg0, s32 *, 0x34) = M2C_FIELD(arg0, s32 *, 0x34) + 1;
        break;
    case 2:
        fn_80043F24(arg0);
        if (fn_8003DBDC(M2C_FIELD(arg0, u32 *, 0x18C)) != 0U) {
            M2C_FIELD(arg0, s32 *, 0x34) = M2C_FIELD(arg0, s32 *, 0x34) + 1;
        }
        break;
    case 3:
        fn_80043F24(arg0);
        if (M2C_FIELD(arg0, f32 *, 0x188) >= (M2C_FIELD(arg0, f32 *, 0x184) - lbl_80385AF8)) {
            goto common;
        }
        if (fn_80059138(0x1000) != 0) {
            goto common;
        }
        if (fn_80059138(0x100) == 0) {
            goto end;
        }
    common:
        fn_8003CFD0((u32) &lbl_802B2900, M2C_FIELD(arg0, u32 *, 0x18C));
        M2C_FIELD(arg0, u32 *, 0x18C) = fn_8003DBF4(M2C_FIELD(&lbl_802A2B60, u32 *, 0x178), 0, -1, 1, lbl_8038767C);
        fn_8008FD50(1, 1);
        M2C_FIELD(arg0, s32 *, 0x34) = M2C_FIELD(arg0, s32 *, 0x34) + 1;
        break;
    case 4:
        fn_80043F24(arg0);
        if (fn_8003DBDC(M2C_FIELD(arg0, u32 *, 0x18C)) != 0U) {
            lbl_80385D5C = 0U;
            M2C_FIELD(arg0, s32 *, 0x34) = M2C_FIELD(arg0, s32 *, 0x34) + 1;
        }
        break;
    }
end:
    st = M2C_FIELD(arg0, s32 *, 0x34);
    switch (st) {
    case 5:
        M2C_FIELD(arg0, s32 *, 0x34) = st + 1;
        break;
    case 6:
        fn_8003CFD0((u32) &lbl_802B2900, M2C_FIELD(arg0, u32 *, 0x18C));
        M2C_FIELD(arg0, s32 *, 0x34) = M2C_FIELD(arg0, s32 *, 0x34) + 1;
        break;
    }
    return;
}
