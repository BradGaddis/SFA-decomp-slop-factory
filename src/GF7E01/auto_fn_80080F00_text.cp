#include "types.h"

typedef struct Elem802A2B60 {
    u8 pad_00[0x16];
    s8 f16;                  /* 0x16 */
    u8 pad_17[0x48 - 0x17];
} Elem802A2B60;

extern "C" {
__declspec(section ".data") extern Elem802A2B60 lbl_802A2B60[];
extern s32 lbl_80385AFC;
extern f32 lbl_80385B00;
extern const f32 lbl_803882D0;
extern const f32 lbl_803882D4;
extern f32 lbl_803882FC;
extern f32 lbl_80388320;
extern const f32 lbl_80388324;
extern const f32 lbl_80388328;
extern const f32 lbl_8038832C;
extern f32 fn_8015EFD0(s32, f32);
extern s32 fn_80015AFC(u32);
}

extern "C" void fn_80080F00(u32 arg0) {
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    s32 temp_r3_2;
    u32 temp_r31;
    u32 temp_ret;
    u32 var_r3;
    void *temp_r3;
    void *temp_r3_3;
    void *temp_r4;

    var_r3 = arg0;
    temp_r31 = var_r3;
    temp_f2 = M2C_FIELD(var_r3, f32 *, 0x254);
    if (temp_f2 > lbl_803882D4) {
        M2C_FIELD(temp_r31, f32 *, 0x254) = (f32) (temp_f2 - lbl_80385B00);
        if (M2C_FIELD(temp_r31, f32 *, 0x254) < lbl_803882D4) {
            M2C_FIELD(temp_r31, f32 *, 0x254) = (f32) lbl_803882D4;
        }
    }
    temp_f2_2 = M2C_FIELD(temp_r31, f32 *, 0x260);
    if (temp_f2_2 > lbl_803882D4) {
        M2C_FIELD(temp_r31, f32 *, 0x260) = (f32) (temp_f2_2 - lbl_80385B00);
        if (M2C_FIELD(temp_r31, f32 *, 0x260) < lbl_803882D4) {
            M2C_FIELD(temp_r31, f32 *, 0x260) = (f32) lbl_803882D4;
        }
    }
    temp_f2_3 = M2C_FIELD(temp_r31, f32 *, 0x25C);
    if (temp_f2_3 > lbl_803882D4) {
        M2C_FIELD(temp_r31, f32 *, 0x25C) = (f32) (temp_f2_3 - lbl_80385B00);
        if (M2C_FIELD(temp_r31, f32 *, 0x25C) < lbl_803882D4) {
            M2C_FIELD(temp_r31, f32 *, 0x25C) = (f32) lbl_803882D4;
        }
    }
    temp_f2_4 = M2C_FIELD(temp_r31, f32 *, 0x250);
    if (temp_f2_4 > lbl_803882D4) {
        M2C_FIELD(temp_r31, f32 *, 0x250) = (f32) (temp_f2_4 - lbl_80385B00);
        if (M2C_FIELD(temp_r31, f32 *, 0x250) < lbl_803882D4) {
            M2C_FIELD(temp_r31, f32 *, 0x250) = (f32) lbl_803882D4;
        }
    }
    if (((s8) M2C_FIELD(temp_r31, u8 *, 0x1FC) != 0) && ((s8) M2C_FIELD(temp_r31, u8 *, 0x118) != 0)) {
        M2C_FIELD(temp_r31, f32 *, 0x264) = (f32) (lbl_80385B00 + M2C_FIELD(temp_r31, f32 *, 0x264));
        if (M2C_FIELD(temp_r31, f32 *, 0x264) > lbl_80388320) {
            M2C_FIELD(temp_r31, f32 *, 0x264) = (f32) lbl_80388320;
        }
    } else {
        M2C_FIELD(temp_r31, f32 *, 0x264) = (f32) lbl_803882D4;
    }
    if (M2C_FIELD(temp_r31, f32 *, 0x268) > lbl_803882D4) {
        M2C_FIELD(temp_r31, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r31, u16 *, 0xC8) & 0x7FFF);
        M2C_FIELD(temp_r31, f32 *, 0x268) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x268) - lbl_80385B00);
        if (M2C_FIELD(temp_r31, f32 *, 0x268) <= lbl_803882D4) {
            M2C_FIELD(temp_r31, f32 *, 0x268) = (f32) lbl_803882D4;
            lbl_802A2B60[(s8) M2C_FIELD(temp_r31, u8 *, 0x1FA)].f16 = 0;
        }
        if (M2C_FIELD(temp_r31, f32 *, 0x268) > lbl_80388324) {
            f32 p = lbl_80388328 * (lbl_803882D0 - M2C_FIELD(temp_r31, f32 *, 0x26C));
            M2C_FIELD(temp_r31, f32 *, 0x26C) = (f32) ((p * lbl_80385B00) + M2C_FIELD(temp_r31, f32 *, 0x26C));
        } else {
            M2C_FIELD(temp_r31, f32 *, 0x26C) = (f32) -((lbl_803882FC * fn_8015EFD0((s32) (lbl_8038832C * M2C_FIELD(temp_r31, f32 *, 0x268)), M2C_FIELD(temp_r31, f32 *, 0x268))) - lbl_803882D0);
        }
    } else {
        M2C_FIELD(temp_r31, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r31, u16 *, 0xC8) | 0x8000);
        M2C_FIELD(temp_r31, f32 *, 0x26C) = (f32) lbl_803882D4;
    }
    temp_r4 = M2C_FIELD(temp_r31, void **, 0x104);
    if (temp_r4 != NULL) {
        temp_r3_2 = M2C_FIELD(temp_r4, s16 *, 0x210);
        if (temp_r3_2 > 0) {
            M2C_FIELD(temp_r4, s16 *, 0x210) = (s16) (temp_r3_2 - ((s32) lbl_80385AFC >> 8));
            temp_r3_3 = M2C_FIELD(temp_r31, void **, 0x104);
            if (M2C_FIELD(temp_r3_3, s16 *, 0x210) <= 0) {
                M2C_FIELD(temp_r3_3, s16 *, 0x210) = 0;
            }
        } else {
            M2C_FIELD(M2C_FIELD(temp_r31, void **, 0x104), s16 *, 0x210) = (s16) ((fn_80015AFC(0U) >> 1) + 0xF);
        }
        if ((s32) M2C_FIELD(temp_r31, u8 *, 0x1FB) == 2) {
            temp_r3 = M2C_FIELD(temp_r31, void **, 0x104);
            M2C_FIELD(temp_r3, f32 *, 0x214) = (f32) lbl_803882D0;
        } else {
            var_r3 = (u32) M2C_FIELD(temp_r31, void **, 0x104);
            M2C_FIELD(var_r3, f32 *, 0x214) = (f32) lbl_803882D4;
        }
    }
}
