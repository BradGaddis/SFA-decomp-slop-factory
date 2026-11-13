#include "types.h"
extern u32 fn_801239BC();

__declspec(section ".data") extern M2C_UNK lbl_80215A04;
__declspec(section ".data") extern M2C_UNK lbl_8025F320;
__declspec(section ".data") extern u8 lbl_8025F390[];
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const f32 lbl_8038A34C;
extern const f32 lbl_8038A350;
extern const f32 lbl_8038A360;
extern const f32 lbl_8038A364;
extern const f32 lbl_8038A368;
extern s32 lbl_8038B6F0;
extern u16 lbl_8038B6F4;

extern M2C_UNK fn_80110E74;
extern M2C_UNK fn_80110D0C;
extern M2C_UNK unkspA;
u32 fn_80110844(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7, f32 farg0, f32 farg1, s32 arg_sp8, s16 arg_spC, void *arg_sp10) {
    s32 sp60;
    s32 sp5C;
    s32 sp8;
    s32 sp54;
    s32 sp50;
    s32 sp4C;
    s32 sp48;
    s32 sp44;
    s32 sp40;
    s32 sp3C;
    s32 sp38;
    u32 temp_r3;
    s32 sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    f32 sp20;
    s32 temp_r30;
    f32 sp18;
    s16 sp14;
    s16 sp12;
    s16 sp10;
    u16 spC;
    s32 sp58;
    f32 temp_f1;
    s32 temp_r0;
    f32 sp1C;
    s32 temp_r3_2;
    s32 temp_r7;
    s32 sp34;
    u32 temp_ret;
    void *temp_r5;
    void *temp_r6;

    temp_ret = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x400U);
    temp_r3 = (unsigned int) ((short *)((short *)((short *)((short *)((short *)((short *)((short *)(temp_ret))))))));
    if (temp_r3 != 0) {
        fn_8002010C(temp_r3, 4U, M2C_BITWISE(f32, temp_ret), M2C_ERROR(/* Read from unset register $f2 */));
        M2C_FIELD(temp_r3, s16 *, 0xC8) = 0xC100;
        M2C_FIELD(temp_r3, u32 (**)(u32, u32, u32), 0xC4) = fn_801239BC;
        temp_r30 = arg2 << 5;
        M2C_FIELD(temp_r3, u32 (**)(u32, f32, f32, f32), 0x20) = (unsigned int (*)(unsigned int, float, float, float)) (fn_80110E74);
        M2C_FIELD(temp_r3, u32 (**)(u32), 0x2C) = (unsigned int (*)(unsigned int)) (fn_80110D0C);
        M2C_FIELD(temp_r3, s32 *, 0xA8) = (s32) *((u8 *)&lbl_8025F390 + temp_r30);
        if (arg_spC != 0) {
            fn_8001F4C0((void *) temp_r3, (s32) (u16) arg_spC);
        } else {
            fn_8001F4C0((void *) temp_r3, (s32) (u16) M2C_FIELD(((u8 *)&lbl_8025F390 + temp_r30), s32 *, 0xC));
        }
        M2C_FIELD(temp_r3, s16 *, 0xE4) = (s16) M2C_FIELD(((u8 *)&lbl_8025F390 + temp_r30), s32 *, 0x10);
        M2C_FIELD(temp_r3, f32 *, 0x180) = farg0;
        M2C_FIELD(temp_r3, s16 *, 0x100) = 0x9080;
        M2C_FIELD(temp_r3, s32 *, 0x1F4) = (s32) M2C_FIELD(arg1, M2C_UNK *, 0);
        if (arg_sp10 != NULL) {
            M2C_FIELD(temp_r3, u8 *, 0x102) = (u8) M2C_FIELD(arg_sp10, s16 *, 0xC);
            fn_80115308((u32) M2C_FIELD(temp_r3, u8 *, 0x102));
            M2C_FIELD(temp_r3, s8 *, 0x103) = (s8) M2C_FIELD(arg_sp10, s16 *, 0xE);
        }
        M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) M2C_FIELD(arg5, f32 *, 0);
        M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) M2C_FIELD(arg5, f32 *, 4);
        M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) M2C_FIELD(arg5, f32 *, 8);
        M2C_FIELD(temp_r3, s32 *, 0x90) = (s32) M2C_FIELD(arg6, s32 *, 0);
        M2C_FIELD(temp_r3, s32 *, 0x94) = (s32) M2C_FIELD(arg6, s32 *, 4);
        M2C_FIELD(temp_r3, s32 *, 0x98) = (s32) M2C_FIELD(arg6, s32 *, 8);
        M2C_FIELD(temp_r3, f32 *, 0x150) = (f32) M2C_FIELD(arg5, f32 *, 0);
        M2C_FIELD(temp_r3, f32 *, 0x154) = (f32) M2C_FIELD(arg5, f32 *, 4);
        M2C_FIELD(temp_r3, f32 *, 0x158) = (f32) M2C_FIELD(arg5, f32 *, 8);
        M2C_FIELD(temp_r3, f32 *, 0x220) = (f32) M2C_FIELD(arg7, f32 *, 0);
        M2C_FIELD(temp_r3, f32 *, 0x224) = (f32) M2C_FIELD(arg7, f32 *, 4);
        M2C_FIELD(temp_r3, f32 *, 0x228) = (f32) M2C_FIELD(arg7, f32 *, 8);
        sp10 = (s16) M2C_FIELD(temp_r3, s32 *, 0x90);
        sp12 = (s16) M2C_FIELD(temp_r3, s32 *, 0x94);
        sp14 = (s16) M2C_FIELD(temp_r3, s32 *, 0x98);
        fn_8008C92C(temp_r3 + 0x80, temp_r3 + 0x1A0, temp_r3 + 0x1B8, temp_r3 + 0x190, temp_r3, 6U, 0U, M2C_BITWISE(f32, fn_80014E84(temp_r3 + 0x40, (u32) &sp10, 2U, temp_r3 + 0x80)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
        M2C_FIELD(temp_r3, u8 *, 0xAC) = 2U;
        fn_80123974(temp_r3 + 0x120, (s32) arg6, (s32) M2C_FIELD(temp_r3, u8 *, 0xAC));
        *((s32 *) &temp_f1) = lbl_8038A34C;
        sp18 = temp_f1;
        sp1C = temp_f1;
        sp20 = lbl_8038A360;
        fn_800131C4(temp_f1, M2C_ERROR(/* Read from unset register $f2 */));
        M2C_FIELD(temp_r3, f32 *, 0x110) = temp_f1;
        M2C_FIELD(temp_r3, f32 *, 0x114) = temp_f1;
        M2C_FIELD(temp_r3, f32 *, 0x118) = sp20;
        M2C_FIELD(temp_r3, f32 *, 0x184) = (f32) lbl_8038A360;
        sp24 = M2C_FIELD(&lbl_80215A04, s32 *, 0);
        sp28 = M2C_FIELD(&lbl_80215A04, s32 *, 4);
        sp2C = M2C_FIELD(&lbl_80215A04, s32 *, 8);
        sp30 = M2C_FIELD(&lbl_80215A04, s32 *, 0xC);
        sp34 = M2C_FIELD(&lbl_80215A04, s32 *, 0x10);
        sp38 = M2C_FIELD(&lbl_80215A04, s32 *, 0x14);
        sp3C = M2C_FIELD(&lbl_80215A04, s32 *, 0x18);
        sp40 = M2C_FIELD(&lbl_80215A04, s32 *, 0x1C);
        sp44 = M2C_FIELD(&lbl_80215A04, s32 *, 0x20);
        sp48 = M2C_FIELD(&lbl_80215A04, s32 *, 0x24);
        sp4C = M2C_FIELD(&lbl_80215A04, s32 *, 0x28);
        sp50 = M2C_FIELD(&lbl_80215A04, s32 *, 0x2C);
        sp54 = M2C_FIELD(&lbl_80215A04, s32 *, 0x30);
        sp58 = M2C_FIELD(&lbl_80215A04, s32 *, 0x34);
        sp5C = M2C_FIELD(&lbl_80215A04, s32 *, 0x38);
        sp60 = M2C_FIELD(&lbl_80215A04, s32 *, 0x3C);
        M2C_FIELD(temp_r3, s32 *, 0x26C) = (s32) (&sp24)[fn_8003C9A4(0, 0xF)];
        /* add `extern f32 fn_8003C9A4(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_r3_2 = fn_8003C9A4(1, 3);
        M2C_FIELD(temp_r3, s32 *, 0x270) = temp_r3_2;
        M2C_FIELD(temp_r3, f32 *, 0x274) = M2C_BITWISE(f32, fn_8003C92C((u32) temp_r3_2, lbl_8038A34C, lbl_8038A364));
        M2C_FIELD(temp_r3, f32 *, 0x1D4) = (f32) lbl_8038A368;
        M2C_FIELD(temp_r3, s8 *, 0x174) = 1;
        M2C_FIELD(temp_r3, u8 *, 0x175) = (arg4 & 0xFF);
        if ((arg_sp8 < 0) || (farg1 < lbl_8038A34C)) {
            M2C_FIELD(temp_r3, s8 *, 0x1FC) = 0;
            M2C_FIELD(temp_r3, u8 *, 0x177) = (u8) -arg_sp8;
            M2C_FIELD(temp_r3, f32 *, 0x178) = (f32) -farg1;
        } else {
            M2C_FIELD(temp_r3, s8 *, 0x1FC) = 1;
            M2C_FIELD(temp_r3, s32 *, 0x200) = arg_sp8;
            M2C_FIELD(temp_r3, f32 *, 0x204) = farg1;
            M2C_FIELD(temp_r3, s32 *, 0x208) = 0;
            M2C_FIELD(temp_r3, f32 *, 0x20C) = (f32) lbl_8038A34C;
            M2C_FIELD(temp_r3, u8 *, 0x177) = 0U;
            M2C_FIELD(temp_r3, f32 *, 0x178) = (f32) lbl_8038A34C;
        }
        M2C_FIELD(temp_r3, u32 *, 0x17C) = fn_80108CD8((u32) M2C_FIELD(temp_r3, u8 *, 0x175), (u32) M2C_FIELD(temp_r3, u8 *, 0x177));
        M2C_FIELD(temp_r3, s8 *, 0x176) = fn_80108DA4((u32) M2C_FIELD(temp_r3, u8 *, 0x175));
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) == 1) {
            M2C_FIELD(temp_r3, s16 *, 0x1C4) = (s16) M2C_FIELD(((u8 *)&lbl_8025F390 + temp_r30), s32 *, 8);
        } else {
            M2C_FIELD(temp_r3, s16 *, 0x1C4) = (s16) M2C_FIELD(((u8 *)&lbl_8025F390 + temp_r30), s32 *, 4);
        }
        M2C_FIELD(temp_r3, f32 *, 0x1CC) = (f32) lbl_8038A34C;
        M2C_FIELD(temp_r3, f32 *, 0x1D0) = (f32) lbl_8038A350;
        M2C_FIELD(temp_r3, u8 *, 0x210) = (u8) M2C_FIELD(((u8 *)&lbl_8025F390 + temp_r30), u8 *, 0x1C);
        M2C_FIELD(temp_r3, s16 *, 0x22C) = fn_8010E650((u32) M2C_FIELD(temp_r3, u8 *, 0x175));
        M2C_FIELD(temp_r3, u32 *, 0x214) = fn_8010E5D8((u32) M2C_FIELD(temp_r3, u8 *, 0x175));
        M2C_FIELD(temp_r3, s8 *, 0x230) = 0;
        temp_r6 = (u8 *)&lbl_8025F390 + temp_r30;
        M2C_FIELD(temp_r3, s16 *, 0x22E) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x1F8) = (s32) M2C_FIELD(temp_r6, s32 *, 0x14);
        M2C_FIELD(temp_r3, s8 *, 0xFE) = 1;
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) != 0) {
            temp_r7 = M2C_FIELD(((u8 *)&lbl_8025F390 + temp_r30), s32 *, 0x18);
            temp_r0 = M2C_FIELD(temp_r6, s32 *, 0x14);
            sp8 = lbl_8038B6F0;
            spC = lbl_8038B6F4;
            unkspA = (s16) temp_r0;
            if ((temp_r7 >= 0) && ((u32) temp_r7 < 7U)) {
                temp_r5 = (u8 *)&lbl_8025F320 + (temp_r7 * 0x10);
                fn_80123C54(temp_r3, temp_r3 + 0x40, (u32) temp_r5, (s32) &sp8 & ((s32) (-(s16) temp_r0 | (s16) temp_r0) >> 0x1F), M2C_FIELD(temp_r5, u32 *, 0xC), lbl_8038A34C);
            }
        }
    }
    return temp_r3;
}
