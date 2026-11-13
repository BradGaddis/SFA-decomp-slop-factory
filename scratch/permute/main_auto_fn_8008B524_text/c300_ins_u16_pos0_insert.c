#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802C0370;
extern s16 lbl_80385EE4;
extern const f32 lbl_8038850C;
extern const f32 lbl_80388524;

u32 fn_8008B524(u32 arg0) {
    u16 s0;
    u16 s0;
    u32 *temp_r4;
    u32 *temp_r4_2;
    u32 var_r3;
    void *temp_r5;
    void *temp_r6;
    void *temp_r7;
    u32 b0;

    temp_r6 = (u8 *)&lbl_802C0370 + 0x260;
    temp_r5 = (u8 *)&lbl_802C0370 + 0x290;
    temp_r7 = (u8 *)&lbl_802C0370 + 0x278;
    lbl_80385EE4 = -0x4000;
    lbl_80385EE4 = 0;
    M2C_FIELD(&lbl_802C0370, f32 *, 0x278) = (f32) lbl_8038850C;
    M2C_FIELD(temp_r7, f32 *, 4) = (f32) lbl_80388524;
    M2C_FIELD(temp_r7, f32 *, 8) = (f32) lbl_8038850C;
    lbl_80385EE4 = 0;
    M2C_FIELD(&lbl_802C0370, f32 *, 0x260) = (f32) lbl_8038850C;
    M2C_FIELD(temp_r6, f32 *, 4) = (f32) lbl_8038850C;
    M2C_FIELD(temp_r6, f32 *, 8) = (f32) lbl_8038850C;
    M2C_FIELD(temp_r6, f32 *, 0xC) = (f32) lbl_8038850C;
    M2C_FIELD(temp_r6, f32 *, 0x10) = (f32) lbl_8038850C;
    M2C_FIELD(temp_r6, f32 *, 0x14) = (f32) lbl_8038850C;
    M2C_FIELD(&lbl_802C0370, f32 *, 0x290) = (f32) lbl_8038850C;
    M2C_FIELD(temp_r5, f32 *, 4) = (f32) lbl_8038850C;
    M2C_FIELD(temp_r5, f32 *, 8) = (f32) lbl_8038850C;
    M2C_FIELD(temp_r5, f32 *, 0xC) = (f32) lbl_8038850C;
    fn_8008B614(M2C_FIELD(arg0, u32 *, 0x38), arg0 + 0x44);
    var_r3 = fn_8008B614(M2C_FIELD(arg0, u32 *, 0x3C), arg0 + 0x84);
    temp_r4 = (unsigned int *)(M2C_FIELD(arg0, u32 *, 0x38));
    if (temp_r4 != 0) {
        var_r3 = (u32) M2C_FIELD(arg0, s16 *, 0x40);
        if (var_r3 != (u32) *temp_r4) {
            M2C_FIELD(arg0, u32 *, 0x38) = 0U;
        }
    }
    temp_r4_2 = (unsigned int *)(M2C_FIELD(arg0, u32 *, 0x3C));
    if (temp_r4_2 != 0) {
        var_r3 = (u32) M2C_FIELD(arg0, s16 *, 0x42);
        if (var_r3 != (u32) *temp_r4_2) {
            M2C_FIELD(arg0, u32 *, 0x3C) = 0U;
        }
    }
    return var_r3;
}
