#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A3050;
extern const f32 lbl_803870BC;
extern const f32 lbl_803870E8;

void fn_80027AD4(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5) {
    u16 s0;
    s16 temp_r0;
    u32 var_r31;
    void *temp_r27;

    var_r31 = arg5;
    if ((var_r31 < 0) || ((s32) var_r31 >= 0xA8)) {
        var_r31 = 0;
    }
    temp_r27 = (u8 *)&lbl_802A3050 + (var_r31 * 0x28);
    fn_8015E8DC((void *) arg0, (void *) arg4, (s32) arg2);
    fn_8015E874((void *) arg0, (void *) arg0, (void *) arg3);
    M2C_FIELD(arg0, u32 *, 0x74) = var_r31;
    fn_8015E904(arg0 + 0x10, (void *) arg4);
    M2C_FIELD(arg0, f32 *, 0x1C) = (f32) ((f32) M2C_FIELD(temp_r27, s16 *, 0) / lbl_803870BC);
    M2C_FIELD(arg0, f32 *, 0x20) = (f32) ((f32) M2C_FIELD(temp_r27, s16 *, 2) / M2C_FIELD(arg0, f32 *, 0x1C));
    M2C_FIELD(arg0, s16 *, 0x78) = (s16) arg2;
    M2C_FIELD(arg0, u32 *, 0x24) = arg1;
    M2C_FIELD(arg0, s16 *, 0x4C) = (s16) var_r31;
    M2C_FIELD(arg0, s8 *, 0x4E) = (s8) arg2;
    M2C_FIELD(arg0, s8 *, 0x44) = 3;
    M2C_FIELD(arg0, f32 *, 0x40) = (f32) ((f32) M2C_FIELD(temp_r27, s16 *, 0xC) / lbl_803870E8);
    temp_r0 = M2C_FIELD(temp_r27, s16 *, 0x1A);
    M2C_FIELD(arg0, s32 *, 0x48) = (s32) (~(temp_r0 | temp_r0) & 0x7F0);
    if ((u16) arg2 < 4U) {
        M2C_FIELD(arg0, s32 *, 0x48) = (s32) (M2C_FIELD(arg0, s32 *, 0x48) & ~(1 << (u16) arg2));
        return;
    }
    if ((u16) arg2 == 5) {
        M2C_FIELD(arg0, s32 *, 0x48) = (s32) (M2C_FIELD(arg0, s32 *, 0x48) & 0xFFFFFEFF);
    }
}
