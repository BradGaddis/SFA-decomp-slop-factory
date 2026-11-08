#include "types.h"

void fn_8003D9D4(s32);
void fn_8008ADC0(s32);
void fn_80016388(u32, u32);
s32 fn_8017703C(f32, f32, f32, f32, f32, f32);

__declspec(section ".data") extern M2C_UNK lbl_80226954;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern f32 lbl_803851E0;
extern u32 lbl_80385B10;
extern s32 lbl_80385B14;
extern f32 lbl_80385B18;
extern s32 lbl_80385D38;
extern f32 lbl_80385D40;
extern const f32 lbl_80387540;
extern const f32 lbl_80387544;
extern const f32 lbl_80387550;
extern const f32 lbl_80387554;
extern f32 lbl_80387558;
extern const f32 lbl_8038755C;

extern const f32 lbl_80387560;
extern const f32 lbl_80387564;
extern const f32 lbl_80387568;
extern f32 lbl_8038756C;

void fn_8003ED3C(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f4_2;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r4;
    s32 temp_r5;

    if ((s32) M2C_FIELD(arg0, s32 *, 0x24C) != (s32) lbl_80385D38) {
        M2C_FIELD(arg0, s32 *, 0x24C) = (s32) lbl_80385D38;
        temp_r4 = M2C_FIELD(arg0, s32 *, 0x114);
        if (temp_r4 < 4) {
            if ((s32) lbl_80385D38 == 0) {
                temp_r5 = (s32) M2C_FIELD(((u8 *)&lbl_802A2B60 + temp_r4), u8 *, 0x155);
                switch ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153)) { /* irregular */
                case 1:
                    M2C_FIELD(arg0, f32 *, 0x250) = (f32) lbl_80387544;
                    M2C_FIELD(arg0, f32 *, 0x254) = (f32) lbl_80387544;
                    M2C_FIELD(arg0, f32 *, 0x258) = (f32) lbl_80387550;
                    M2C_FIELD(arg0, f32 *, 0x25C) = (f32) lbl_80387554;
                    M2C_FIELD(arg0, f32 *, 0x260) = (f32) lbl_80387540;
                    break;
                case 2: {
                    f32 m58 = lbl_80387558;
                    M2C_FIELD(arg0, f32 *, 0x250) = (f32) (m58 * (f32) (temp_r5 & 1));
                    M2C_FIELD(arg0, f32 *, 0x254) = (f32) lbl_80387544;
                    M2C_FIELD(arg0, f32 *, 0x258) = (f32) m58;
                    M2C_FIELD(arg0, f32 *, 0x25C) = (f32) lbl_80387554;
                    M2C_FIELD(arg0, f32 *, 0x260) = (f32) lbl_8038755C;
                    M2C_FIELD(arg0, f32 *, 0x250) = (f32) ((lbl_803851E0 * lbl_80387560) + M2C_FIELD(arg0, f32 *, 0x250));
                    M2C_FIELD(arg0, f32 *, 0x254) = (f32) ((lbl_803851E0 * lbl_80387560) + M2C_FIELD(arg0, f32 *, 0x254));
                    M2C_FIELD(arg0, f32 *, 0x258) = (f32) (M2C_FIELD(arg0, f32 *, 0x258) - lbl_803851E0);
                    M2C_FIELD(arg0, f32 *, 0x25C) = (f32) (M2C_FIELD(arg0, f32 *, 0x25C) - lbl_803851E0);
                    break;
                }
                case 3:
                    if ((s32) temp_r5 < 2) {
                        M2C_FIELD(arg0, f32 *, 0x250) = (f32) (lbl_80387558 * (f32) (temp_r5 & 1));
                        M2C_FIELD(arg0, f32 *, 0x254) = (f32) lbl_80387544;
                    } else {
                        M2C_FIELD(arg0, f32 *, 0x250) = (f32) lbl_80387564;
                        M2C_FIELD(arg0, f32 *, 0x254) = (f32) lbl_80387568;
                    }
                    M2C_FIELD(arg0, f32 *, 0x258) = (f32) lbl_80387558;
                    M2C_FIELD(arg0, f32 *, 0x25C) = (f32) lbl_80387568;
                    M2C_FIELD(arg0, f32 *, 0x260) = (f32) lbl_80387540;
                    M2C_FIELD(arg0, f32 *, 0x250) = (f32) ((lbl_803851E0 * lbl_80387560) + M2C_FIELD(arg0, f32 *, 0x250));
                    M2C_FIELD(arg0, f32 *, 0x254) = (f32) ((lbl_803851E0 * lbl_80387560) + M2C_FIELD(arg0, f32 *, 0x254));
                    M2C_FIELD(arg0, f32 *, 0x258) = (f32) (M2C_FIELD(arg0, f32 *, 0x258) - lbl_803851E0);
                    M2C_FIELD(arg0, f32 *, 0x25C) = (f32) (M2C_FIELD(arg0, f32 *, 0x25C) - lbl_803851E0);
                    break;
                case 4: {
                    f32 m58 = lbl_80387558;
                    M2C_FIELD(arg0, f32 *, 0x250) = (f32) (m58 * (f32) (temp_r5 & 1));
                    M2C_FIELD(arg0, f32 *, 0x254) = (f32) (lbl_80387568 * (f32) ((s32) temp_r5 >> 1));
                    M2C_FIELD(arg0, f32 *, 0x258) = (f32) m58;
                    M2C_FIELD(arg0, f32 *, 0x25C) = (f32) lbl_80387568;
                    M2C_FIELD(arg0, f32 *, 0x260) = (f32) lbl_80387540;
                    M2C_FIELD(arg0, f32 *, 0x250) = (f32) ((lbl_803851E0 * lbl_80387560) + M2C_FIELD(arg0, f32 *, 0x250));
                    M2C_FIELD(arg0, f32 *, 0x254) = (f32) ((lbl_803851E0 * lbl_80387560) + M2C_FIELD(arg0, f32 *, 0x254));
                    M2C_FIELD(arg0, f32 *, 0x258) = (f32) (M2C_FIELD(arg0, f32 *, 0x258) - lbl_803851E0);
                    M2C_FIELD(arg0, f32 *, 0x25C) = (f32) (M2C_FIELD(arg0, f32 *, 0x25C) - lbl_803851E0);
                    break;
                }
                }
                M2C_FIELD(arg0, u32 *, 0x264) = 1U;
            } else if (temp_r4 == (s32) (lbl_80385D38 - 1)) {
                M2C_FIELD(arg0, f32 *, 0x250) = (f32) lbl_80387544;
                M2C_FIELD(arg0, f32 *, 0x254) = (f32) lbl_80387544;
                M2C_FIELD(arg0, f32 *, 0x258) = (f32) lbl_80387550;
                M2C_FIELD(arg0, f32 *, 0x25C) = (f32) lbl_80387554;
                M2C_FIELD(arg0, f32 *, 0x260) = (f32) lbl_80387540;
                M2C_FIELD(arg0, u32 *, 0x264) = 1U;
            } else {
                M2C_FIELD(arg0, u32 *, 0x264) = 0U;
            }
        } else if ((s32) lbl_80385D38 == 0) {
            M2C_FIELD(arg0, u32 *, 0x264) = 1U;
        } else if (temp_r4 == (s32) (lbl_80385D38 - 1)) {
            M2C_FIELD(arg0, u32 *, 0x264) = 1U;
        } else {
            M2C_FIELD(arg0, u32 *, 0x264) = 0U;
        }
    }
    if ((u32) M2C_FIELD(arg0, u32 *, 0x264) != 0U) {
        if ((s32) M2C_FIELD(arg0, s32 *, 0x114) < 4) {
            temp_f4 = M2C_FIELD(arg0, f32 *, 0x250);
            M2C_FIELD(arg0, f32 *, 0x6C) = (f32) ((-temp_f4 * lbl_80385D40) + temp_f4);
            temp_f4_2 = M2C_FIELD(arg0, f32 *, 0x254);
            M2C_FIELD(arg0, f32 *, 0x70) = (f32) ((-temp_f4_2 * lbl_80385D40) + temp_f4_2);
            temp_f3 = M2C_FIELD(arg0, f32 *, 0x258);
            M2C_FIELD(arg0, f32 *, 0x74) = (f32) (((lbl_80387550 - temp_f3) * lbl_80385D40) + temp_f3);
            temp_f2 = M2C_FIELD(arg0, f32 *, 0x25C);
            M2C_FIELD(arg0, f32 *, 0x78) = (f32) (((lbl_80387554 - temp_f2) * lbl_80385D40) + temp_f2);
        }
        fn_8017703C(lbl_80387544, lbl_80387544, lbl_80387550, lbl_80387554, lbl_80387544, lbl_80387540);
        fn_8003D9D4((s32) arg0);
        fn_8017703C(lbl_80387560 + M2C_FIELD(arg0, f32 *, 0x6C), lbl_80387560 + M2C_FIELD(arg0, f32 *, 0x70), M2C_FIELD(arg0, f32 *, 0x74), M2C_FIELD(arg0, f32 *, 0x78), lbl_80387544, lbl_80387540);
        temp_r0 = M2C_FIELD(arg0, s32 *, 0x114);
        if (temp_r0 < 4) {
            M2C_FIELD(((u8 *)&lbl_802A2B60 + (temp_r0 * 0x48)), s8 *, 0x10) = (s8) M2C_FIELD(arg0, f32 *, 0x7C);
        }
        fn_800182F0(arg0 + 0x40, (u32) M2C_FIELD(arg0, s32 *, 0x114));
        fn_801775E4();
        fn_8008ADC0((u32) M2C_FIELD(arg0, s32 *, 0x114));
        lbl_80385B10 = arg0;
        temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x114);
        lbl_80385B14 = temp_r0_2;
        lbl_80385B18 = lbl_8038756C * ((M2C_FIELD(arg0, f32 *, 0x74) / lbl_80387550) / (M2C_FIELD(arg0, f32 *, 0x78) / lbl_80387554));
        fn_80016560(2U, 1U, (u32) (s16) *((u16 *)((u8 *)&lbl_80226954 + (temp_r0_2 * 2))));
        fn_8003CA20(M2C_FIELD(arg0, u32 *, 0x118));
        fn_80016388(2U, 1U);
        fn_80177604();
    }
}
