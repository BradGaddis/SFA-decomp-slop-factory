#include "types.h"

extern const f32 lbl_80389F64;
extern const f32 lbl_80389F70;
extern const f32 lbl_80389F88;
extern s32 fn_8003BD40(s32, s32, s32, f32);

u32 fn_80106A28(u32 arg0) {
    void *temp_r3;
    void *temp_r31;
    u8 temp_r30;
    u8 temp_r0;
    s32 var_r3_2;
    s32 var_r3;
    s16 temp_r28_3;
    s16 temp_r28_2;
    s16 temp_r28;
    s16 temp_r27_3;
    s16 temp_r27_2;
    s16 temp_r27;

    temp_r30 = M2C_FIELD(arg0, u8 *, 0x28A);
    temp_r31 = (void *)(M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(arg0, s32 *, 0x1C0) * 0x6C));
    M2C_FIELD(arg0, f32 *, 0x100) = (f32) M2C_FIELD(temp_r31, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x104) = (f32) M2C_FIELD(temp_r31, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x108) = (f32) M2C_FIELD(temp_r31, f32 *, 8);
    M2C_FIELD(arg0, f32 *, 0x110) = (f32) M2C_FIELD(temp_r31, f32 *, 0x24);
    M2C_FIELD(arg0, f32 *, 0x114) = (f32) M2C_FIELD(temp_r31, f32 *, 0x28);
    M2C_FIELD(arg0, f32 *, 0x118) = (f32) M2C_FIELD(temp_r31, f32 *, 0x2C);
    M2C_FIELD(arg0, f32 *, 0x120) = (f32) M2C_FIELD(temp_r31, f32 *, 0xC);
    M2C_FIELD(arg0, f32 *, 0x124) = (f32) M2C_FIELD(temp_r31, f32 *, 0x10);
    M2C_FIELD(arg0, f32 *, 0x128) = (f32) M2C_FIELD(temp_r31, f32 *, 0x14);
    M2C_FIELD(arg0, f32 *, 0x130) = (f32) M2C_FIELD(temp_r31, f32 *, 0x18);
    M2C_FIELD(arg0, f32 *, 0x134) = (f32) M2C_FIELD(temp_r31, f32 *, 0x1C);
    M2C_FIELD(arg0, f32 *, 0x138) = (f32) M2C_FIELD(temp_r31, f32 *, 0x20);
    M2C_FIELD(arg0, f32 *, 0x13C) = (f32) M2C_FIELD(arg0, f32 *, 0x14C);
    M2C_FIELD(arg0, f32 *, 0x140) = (f32) M2C_FIELD(arg0, f32 *, 0x150);
    M2C_FIELD(arg0, f32 *, 0x144) = (f32) M2C_FIELD(arg0, f32 *, 0x154);
    M2C_FIELD(arg0, f32 *, 0x148) = (f32) M2C_FIELD(arg0, f32 *, 0x158);
    M2C_FIELD(arg0, f32 *, 0x1C8) = (f32) M2C_FIELD(temp_r31, f32 *, 0x64);
    M2C_FIELD(arg0, s32 *, 0xF0) = (s32) M2C_FIELD(temp_r31, s32 *, 0x68);
    M2C_FIELD(arg0, s8 *, 0x28B) = (s8) M2C_FIELD(temp_r31, s16 *, 0x5A);
    M2C_FIELD(arg0, f32 *, 0x28C) = (f32) M2C_FIELD(temp_r31, s16 *, 0x5C);
    M2C_FIELD(arg0, f32 *, 0x290) = (f32) M2C_FIELD(temp_r31, s16 *, 0x5E);
    var_r3_2 = M2C_FIELD(arg0, s32 *, 0x1C0) + 1;
    if (var_r3_2 >= (s32) M2C_FIELD(arg0, s32 *, 0xEC)) {
        var_r3_2 = 0;
    }
    temp_r3 = (void *)(M2C_FIELD(arg0, s32 *, 0xE4) + (var_r3_2 * 0x6C));
    M2C_FIELD(arg0, f32 *, 0x14C) = (f32) M2C_FIELD(temp_r3, f32 *, 0x30);
    M2C_FIELD(arg0, f32 *, 0x150) = (f32) M2C_FIELD(temp_r3, f32 *, 0x34);
    M2C_FIELD(arg0, f32 *, 0x154) = (f32) M2C_FIELD(temp_r3, f32 *, 0x38);
    M2C_FIELD(arg0, f32 *, 0x158) = (f32) M2C_FIELD(temp_r3, f32 *, 0x3C);
    temp_r27 = M2C_FIELD(temp_r31, s16 *, 0x40);
    temp_r28 = M2C_FIELD(temp_r31, s16 *, 0x52);
    M2C_FIELD(arg0, s32 *, 0x1E0) = fn_8003BD40((s32) temp_r27, (s32) temp_r28, 0, lbl_80389F70);
    M2C_FIELD(arg0, s32 *, 0x200) = fn_8003BD40((s32) temp_r27, (s32) temp_r28, 0, lbl_80389F64);
    M2C_FIELD(arg0, s32 *, 0x1F0) = (s32) M2C_FIELD(arg0, s32 *, 0x1E0);
    M2C_FIELD(arg0, s32 *, 0x210) = (s32) M2C_FIELD(arg0, s32 *, 0x200);
    temp_r28_2 = M2C_FIELD(temp_r31, s16 *, 0x42);
    temp_r27_2 = M2C_FIELD(temp_r31, s16 *, 0x54);
    M2C_FIELD(arg0, s32 *, 0x1E4) = fn_8003BD40((s32) temp_r28_2, (s32) temp_r27_2, 0, lbl_80389F70);
    M2C_FIELD(arg0, s32 *, 0x204) = fn_8003BD40((s32) temp_r28_2, (s32) temp_r27_2, 0, lbl_80389F64);
    M2C_FIELD(arg0, s32 *, 0x1F4) = (s32) M2C_FIELD(arg0, s32 *, 0x1E4);
    M2C_FIELD(arg0, s32 *, 0x214) = (s32) M2C_FIELD(arg0, s32 *, 0x204);
    temp_r28_3 = M2C_FIELD(temp_r31, s16 *, 0x44);
    temp_r27_3 = M2C_FIELD(temp_r31, s16 *, 0x56);
    M2C_FIELD(arg0, s32 *, 0x1E8) = fn_8003BD40((s32) temp_r28_3, (s32) temp_r27_3, 0, lbl_80389F70);
    var_r3 = fn_8003BD40((s32) temp_r28_3, (s32) temp_r27_3, 0, lbl_80389F64);
    M2C_FIELD(arg0, s32 *, 0x208) = var_r3;
    M2C_FIELD(arg0, s32 *, 0x1F8) = (s32) M2C_FIELD(arg0, s32 *, 0x1E8);
    M2C_FIELD(arg0, s32 *, 0x218) = (s32) M2C_FIELD(arg0, s32 *, 0x208);
    M2C_FIELD(arg0, f32 *, 0x294) = (f32) M2C_FIELD(temp_r31, f32 *, 0x60);
    M2C_FIELD(arg0, s16 *, 0x298) = (s16) M2C_FIELD(temp_r31, s16 *, 0x5E);
    M2C_FIELD(arg0, u8 *, 0x28A) = (u8) M2C_FIELD(temp_r31, u8 *, 0x58);
    temp_r0 = M2C_FIELD(arg0, u8 *, 0x28A);
    if (temp_r0 != temp_r30) {
        if (temp_r0 != 0) {
            return fn_800F27C4(0U, 1U, lbl_80389F88);
        }
        var_r3 = fn_800F27C4(0U, 0U, lbl_80389F88);
        /* Duplicate return node #6. Try simplifying control flow for better match */
        return (u32) var_r3;
    }
    return (u32) var_r3;
}
