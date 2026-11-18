#include "types.h"

u32 fn_800A8E98(void *, void *, u32);
u32 fn_800A9068(u32);
void fn_801775E4(void);
void fn_801803D0(s32, f32, f32, f32);
void fn_8017703C(f32, f32, f32, f32, f32, f32);
u32 fn_800A16AC(void);
void fn_800A16B4(s32);
void fn_800A0EEC(s32, s32, s32, s32, f32, f32, f32, f32);
void fn_800A8D68(u8 *, u8 *);
void fn_800A8D94(s32, s32);
s32 fn_800A8D4C(void);
void fn_800A8D5C(s32);
s32 fn_800A6EBC(void);
void fn_800A6ECC(s32);
void fn_800A8DF0(f32, f32);
void fn_800A8DA8(s32);
void fn_800A90E0(s32);
void fn_8017BC00(void);
void fn_800A8E04(f32, f32, f32, f32);
void fn_800A7134(f32, f32, f32, f32);
void fn_800A8E6C(s32, s32);
u32 fn_800A7D78(s32, u32, s32);
void fn_80177604(void);

__declspec(section ".data") extern u8 lbl_80235580;
__declspec(section ".data") extern u8 lbl_802A2D0C;
extern s32 lbl_80385FD8;
extern f32 lbl_80388A88;
extern f32 lbl_80388A90;
extern f32 lbl_80388A98;
extern f32 lbl_80388AA0;
extern f32 lbl_80388AA4;
extern f32 lbl_80388AA8;
extern f32 lbl_80388AAC;
extern f32 lbl_80388AB0;
extern f32 lbl_80388AB4;
extern f32 lbl_80388AB8;
extern f32 lbl_80388ABC;

void fn_8009FB2C(u32 arg0) {
    u8 sp9;
    u8 sp8;
    u8 *g;
    u32 *p;
    s32 r;
    u32 t;
    s8 v29;
    u32 a;
    u8 *base = &lbl_80235580;

    p = NULL;
    if ((s32)arg0 == 0) {
        return;
    }
    if ((s32)arg0 == 1) {
        return;
    }
    switch (arg0) {
    case -1:
        break;

    case 0:
        break;

    case 1:
        break;

    case 2:
        break;

    case 3:
        break;

    case 4:
        p = (u32 *)&lbl_80388A88;
        break;

    case 5:
        p = (u32 *)&lbl_80388A90;
        break;

    case 6:
        p = (u32 *)&lbl_80388A88;
        break;

    case 7:
        break;

    case 8:
        break;

    case 9:
        break;

    case 10:
        break;

    case 11:
        p = (u32 *)&lbl_80388A98;
        break;

    case 12:
        return;
    default:
        break;
    }
    if (p != NULL) {
        g = &lbl_802A2D0C;
        a = fn_800A8E98(base, p, (u32)(*(u8 *)(g + 6) != 1));
        /* add `extern f32 fn_800A9068(s32);` at file scope if retail shows a bare `bl` with no conversion */
        r = fn_800A9068(a);
        fn_801775E4();
        fn_801803D0(0x2000, lbl_80388AA0, lbl_80388AA4, lbl_80388AA8);
        fn_8017703C(lbl_80388AAC, lbl_80388AAC, lbl_80388AB0, lbl_80388AB4,
                    lbl_80388AAC, lbl_80388AB8);
        t = fn_800A16AC();
        fn_800A16B4(1);
        fn_800A0EEC(0x14, 0x82, 0x258, r * 0x18 + 0x3C, lbl_80388AAC,
                    lbl_80388AAC, lbl_80388AAC, lbl_80388AB8);
        fn_800A16B4(t);
        fn_800A8D68(&sp9, &sp8);
        if (*(s8 *)(g + 6) == 1) {
            v29 = 0x24;
            fn_800A8D94(0, 0);
            r = fn_800A8D4C();
            fn_800A8D5C(1);
        } else {
            v29 = 0x18;
            fn_800A8D94(0, 0);
            r = fn_800A6EBC();
            fn_800A6ECC(1);
            fn_800A8DF0(lbl_80388ABC, lbl_80388AB8);
        }
        fn_800A8DA8(v29);
        fn_800A90E0(lbl_80385FD8);
        fn_8017BC00();
        fn_800A8E04(lbl_80388AB8, lbl_80388AB8, lbl_80388AB8, lbl_80388AB8);
        fn_800A7134(lbl_80388AB8, lbl_80388AB8, lbl_80388AB8, lbl_80388AB8);
        fn_800A8E6C(0x28, 0xA0);
        fn_800A7D78(0x230, a, 3);
        fn_800A8DF0(lbl_80388AB8, lbl_80388AB8);
        if (*(s8 *)(g + 6) == 1) {
            fn_800A8D5C(r);
        } else {
            fn_800A6ECC(r);
        }
        fn_800A8D94(sp9, sp8);
        fn_80177604();
    }
}
