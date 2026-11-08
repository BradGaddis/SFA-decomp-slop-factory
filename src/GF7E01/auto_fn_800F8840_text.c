#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802D7B8C;
extern f32 lbl_80385B08;
extern const f32 lbl_80389BA8;
extern const f32 lbl_80389BB0;
extern f32 lbl_80389BB4;
extern f64 lbl_80389BC8;
extern const f32 lbl_80389BD8;
void fn_800FA944(u32, u32, u32, u32, u32, f32);
u32 fn_800F9378(u32);

u32 fn_800F8840(u32 arg0) {
    f32 temp_f6;
    f32 temp_f7;
    f32 var_f1;
    f32 var_f1_2;
    f64 var_f2;
    s32 temp_r0;
    u32 temp_r31;
    u32 var_r3;

    var_r3 = arg0;
    temp_r31 = var_r3;
    M2C_FIELD(var_r3, f32 *, 0x1D0) = (f32) M2C_FIELD(var_r3, f32 *, 0x80);
    M2C_FIELD(var_r3, f32 *, 0x1D4) = (f32) M2C_FIELD(var_r3, f32 *, 0x84);
    M2C_FIELD(var_r3, f32 *, 0x1D8) = (f32) M2C_FIELD(var_r3, f32 *, 0x88);
    temp_r0 = M2C_FIELD(var_r3, s32 *, 0x1EC);
    switch (temp_r0) {
    case 3:
        M2C_FIELD(temp_r31, f32 *, 0x1E8) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x1E8) - lbl_80385B08);
        if (!(M2C_FIELD(temp_r31, f32 *, 0x1E8) < lbl_80389BA8)) {
            break;
        }
        M2C_FIELD(temp_r31, s32 *, 0x1EC) = 0;
        M2C_FIELD(temp_r31, f32 *, 0x1D0) = (f32) M2C_FIELD(&lbl_802D7B8C, f32 *, 0);
        M2C_FIELD(temp_r31, f32 *, 0x1D4) = (f32) M2C_FIELD(&lbl_802D7B8C, f32 *, 4);
        M2C_FIELD(temp_r31, f32 *, 0x1D8) = (f32) M2C_FIELD(&lbl_802D7B8C, f32 *, 8);
        /* fall through */
    case 0:
        if ((s32) M2C_FIELD(temp_r31, s32 *, 0x214) == 0) {
            if (M2C_FIELD(temp_r31, f32 *, 0x1E8) > lbl_80389BA8) {
            M2C_FIELD(temp_r31, s32 *, 0x1EC) = 3;
            M2C_FIELD(&lbl_802D7B8C, f32 *, 0) = (f32) M2C_FIELD(temp_r31, f32 *, 0x1D0);
            M2C_FIELD(&lbl_802D7B8C, f32 *, 4) = (f32) M2C_FIELD(temp_r31, f32 *, 0x1D4);
            M2C_FIELD(&lbl_802D7B8C, f32 *, 8) = (f32) M2C_FIELD(temp_r31, f32 *, 0x1D8);
            return (u32) &lbl_802D7B8C;
            }
        }
        M2C_FIELD(temp_r31, u32 *, 0x214) = (u32) (M2C_FIELD(temp_r31, u32 *, 0x214) + 1);
        temp_f6 = M2C_FIELD(temp_r31, f32 *, 0x21C);
        if (temp_f6 == M2C_FIELD(temp_r31, f32 *, 0x220)) {
            var_f2 = lbl_80389BC8;
            { f32 d2 = lbl_80389BB4 / (f32) M2C_FIELD(temp_r31, s32 *, 0x210); var_f1 = d2 * (f32) M2C_FIELD(temp_r31, s32 *, 0x214); }
        } else {
            temp_f7 = M2C_FIELD(temp_r31, f32 *, 0x218);
            var_f1_2 = (((f32) M2C_FIELD(temp_r31, s32 *, 0x214) * (M2C_FIELD(temp_r31, f32 *, 0x224) * (f32) M2C_FIELD(temp_r31, s32 *, 0x214))) * lbl_80389BB0) + (temp_f6 * (f32) M2C_FIELD(temp_r31, s32 *, 0x214));
            if (var_f1_2 >= (lbl_80389BD8 * temp_f7)) {
                var_f1_2 = temp_f7;
                M2C_FIELD(temp_r31, s32 *, 0x214) = (s32) M2C_FIELD(temp_r31, s32 *, 0x210);
            }
            var_f1 = var_f1_2 / M2C_FIELD(temp_r31, f32 *, 0x218);
            if ((s32) M2C_FIELD(temp_r31, s32 *, 0x214) == (s32) M2C_FIELD(temp_r31, s32 *, 0x210)) {
                var_f1 = lbl_80389BB4;
            }
        }
        M2C_FIELD(temp_r31, f32 *, 0x234) = var_f1;
        fn_800FA944(temp_r31 + 0x80, temp_r31 + 0x130, temp_r31 + 0x150, temp_r31 + 0x160, temp_r31 + 0x140, var_f1);
        var_r3 = (u32) M2C_FIELD(temp_r31, s32 *, 0x214);
        if ((s32) var_r3 == (s32) M2C_FIELD(temp_r31, s32 *, 0x210)) {
            M2C_FIELD(temp_r31, s32 *, 0x20C) = (s32) (M2C_FIELD(temp_r31, s32 *, 0x20C) + 1);
            if ((s32) M2C_FIELD(temp_r31, s32 *, 0x20C) >= (s32) M2C_FIELD(M2C_FIELD(temp_r31, void **, 0x120), s32 *, 8)) {
                M2C_FIELD(temp_r31, s32 *, 0x20C) = 0;
            }
            var_r3 = fn_800F9378(temp_r31);
        }
        break;
    }
    return var_r3;
}
