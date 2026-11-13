#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802C0370;
extern M2C_UNK lbl_80385EE4;
extern void *lbl_80385EEC;

s32 fn_8008D454(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0) = (s16) M2C_FIELD(&lbl_80385EE4, s16 *, 0);
    M2C_FIELD(arg0, s16 *, 2) = (s16) M2C_FIELD(&lbl_80385EE4, s16 *, 2);
    M2C_FIELD(arg0, s16 *, 4) = (s16) M2C_FIELD(&lbl_80385EE4, s16 *, 4);
    return 0;
}

s32 fn_8008D478(void *arg0, void arg1[0], void *arg2) {
    void *temp_r6;
    void *temp_r7;

    temp_r7 = (u8 *)&lbl_802C0370 + 0x278;
    temp_r6 = (u8 *)&lbl_802C0370 + 0x290;
    M2C_FIELD(arg0, s32 *, 0) = (s32) M2C_FIELD(&lbl_802C0370, s32 *, 0x260);
    M2C_FIELD(arg0, s32 *, 4) = (s32) M2C_FIELD(&lbl_802C0370, s32 *, 0x264);
    M2C_FIELD(arg0, s32 *, 8) = (s32) M2C_FIELD(&lbl_802C0370, s32 *, 0x268);
    M2C_STRUCT_COPY(arg0, (u8 *)&lbl_802C0370 + 0x260, 0xC);
    M2C_FIELD(arg1, f32 *, 0) = (f32) M2C_FIELD(&lbl_802C0370, f32 *, 0x278);
    M2C_FIELD(arg1, f32 *, 4) = (f32) M2C_FIELD(temp_r7, f32 *, 4);
    M2C_FIELD(arg1, f32 *, 8) = (f32) M2C_FIELD(temp_r7, f32 *, 8);
    M2C_FIELD(arg2, f32 *, 0) = (f32) M2C_FIELD(&lbl_802C0370, f32 *, 0x290);
    M2C_FIELD(arg2, f32 *, 4) = (f32) M2C_FIELD(temp_r6, f32 *, 4);
    M2C_FIELD(arg2, f32 *, 8) = (f32) M2C_FIELD(temp_r6, f32 *, 8);
    M2C_FIELD(arg2, f32 *, 0xC) = (f32) M2C_FIELD(temp_r6, f32 *, 0xC);
    return 0;
}

u32 fn_8008D4FC(u32 arg0, u32 arg1) {
    s32 var_r7;
    void *var_r6;

    if ((void *) lbl_80385EEC == NULL) {
        goto block_8;
    }
    var_r6 = M2C_FIELD(lbl_80385EEC, void **, 0x18);
    var_r7 = 0;
    goto loop_5;
block_2:
    if ((u32) M2C_FIELD(var_r6, u32 *, 0xC0) != arg0) {
        goto block_4;
    }
    M2C_FIELD(var_r6, u8 *, 0x100) = (u8) (M2C_FIELD(var_r6, u8 *, 0x100) & 0xFFFFFFFE);
    M2C_FIELD(var_r6, u8 *, 0x100) = (u8) (M2C_FIELD(var_r6, u8 *, 0x100) | (arg1 & 1));
block_4:
    var_r6 = M2C_FIELD(var_r6, void **, 0x18);
    var_r7 += 1;
loop_5:
    if (var_r7 < (s32) M2C_FIELD(lbl_80385EEC, u16 *, 8)) {
        goto block_2;
    }
    return arg0;
block_8:
    return arg0;
}
