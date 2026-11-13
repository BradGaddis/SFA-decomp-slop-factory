#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802158C0;
extern f32 lbl_80385AF8;
extern const f32 lbl_80389BA8;
extern const f32 lbl_80389BB8;
extern const f32 lbl_80389BBC;
extern s32 fn_8003BD40(s32, s32, s32, f32);
extern const f32 lbl_80389BB4;
extern const f32 lbl_80389BC0;

void fn_800F9378(u32 arg0) {
    u8 sp_frame[8] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s32 *)(sp_frame + 0x0))
#define arg_sp14 (*(s32 *)(sp_frame + 0x4))
#define arg_sp18 (*(s32 *)(sp_frame + 0x8))

    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f3;
    s16 temp_r27_2;
    s16 temp_r28;
    s16 temp_r28_2;
    s16 temp_r28_3;
    s16 temp_r29;
    s16 temp_r29_2;
    s32 temp_r0;
    s32 temp_r4;
    s32 temp_r6;
    u8 *temp_r27;
    u8 *temp_r31;
    u8 *var_r3;

    temp_r31 = M2C_FIELD(arg0, u8 **, 0x124) + (M2C_FIELD(arg0, s32 *, 0x20C) * 0x50);
    arg_sp10 = M2C_FIELD(&lbl_802158C0, s32 *, 0);
    arg_sp14 = M2C_FIELD(&lbl_802158C0, s32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x130) = (f32) M2C_FIELD(temp_r31, f32 *, 0);
    arg_sp18 = M2C_FIELD(&lbl_802158C0, s32 *, 8);
    M2C_FIELD(arg0, f32 *, 0x134) = (f32) M2C_FIELD(temp_r31, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x138) = (f32) M2C_FIELD(temp_r31, f32 *, 8);
    M2C_FIELD(arg0, f32 *, 0x140) = (f32) M2C_FIELD(temp_r31, f32 *, 0x24);
    M2C_FIELD(arg0, f32 *, 0x144) = (f32) M2C_FIELD(temp_r31, f32 *, 0x28);
    M2C_FIELD(arg0, f32 *, 0x148) = (f32) M2C_FIELD(temp_r31, f32 *, 0x2C);
    M2C_FIELD(arg0, f32 *, 0x150) = (f32) M2C_FIELD(temp_r31, f32 *, 0xC);
    M2C_FIELD(arg0, f32 *, 0x154) = (f32) M2C_FIELD(temp_r31, f32 *, 0x10);
    M2C_FIELD(arg0, f32 *, 0x158) = (f32) M2C_FIELD(temp_r31, f32 *, 0x14);
    M2C_FIELD(arg0, f32 *, 0x160) = (f32) M2C_FIELD(temp_r31, f32 *, 0x18);
    M2C_FIELD(arg0, f32 *, 0x164) = (f32) M2C_FIELD(temp_r31, f32 *, 0x1C);
    M2C_FIELD(arg0, f32 *, 0x168) = (f32) M2C_FIELD(temp_r31, f32 *, 0x20);
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x130);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x134);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x138);
    temp_r27 = M2C_FIELD(arg0, u8 **, 0x124) + (M2C_FIELD(arg0, s32 *, 0x20C) * 0x50);
    temp_r28 = M2C_FIELD(temp_r27, s16 *, 0x36);
    temp_r29 = M2C_FIELD(temp_r27, s16 *, 0x3C);
    M2C_FIELD(arg0, s32 *, 0x180) = fn_8003BD40((s32) temp_r28, (s32) temp_r29, 0, lbl_80389BA8);
    M2C_FIELD(arg0, s32 *, 0x190) = fn_8003BD40((s32) temp_r28, (s32) temp_r29, 0, lbl_80389BB4);
    temp_r28_2 = M2C_FIELD(temp_r27, s16 *, 0x38);
    temp_r29_2 = M2C_FIELD(temp_r27, s16 *, 0x3E);
    M2C_FIELD(arg0, s32 *, 0x184) = fn_8003BD40((s32) temp_r28_2, (s32) temp_r29_2, 0, lbl_80389BA8);
    M2C_FIELD(arg0, s32 *, 0x194) = fn_8003BD40((s32) temp_r28_2, (s32) temp_r29_2, 0, lbl_80389BB4);
    temp_r28_3 = M2C_FIELD(temp_r27, s16 *, 0x3A);
    temp_r27_2 = M2C_FIELD(temp_r27, s16 *, 0x40);
    M2C_FIELD(arg0, s32 *, 0x188) = fn_8003BD40((s32) temp_r28_3, (s32) temp_r27_2, 0, lbl_80389BA8);
    M2C_FIELD(arg0, s32 *, 0x198) = fn_8003BD40((s32) temp_r28_3, (s32) temp_r27_2, 0, lbl_80389BB4);
    M2C_FIELD(arg0, f32 *, 0x1E8) = (f32) M2C_FIELD(temp_r31, s16 *, 0x42);
    if ((s32) M2C_FIELD(arg0, u8 *, 0x1A0) == 2) {
        M2C_FIELD(arg0, s32 *, 0x210) = (s32) M2C_FIELD(temp_r31, s32 *, 0x4C);
        M2C_FIELD(arg0, f32 *, 0x21C) = (f32) (((lbl_80389BB8 * M2C_FIELD(temp_r31, f32 *, 0x44)) / lbl_80389BBC) / lbl_80385AF8);
        M2C_FIELD(arg0, f32 *, 0x218) = (f32) M2C_FIELD(temp_r31, f32 *, 0x48);
        if ((s32) (M2C_FIELD(arg0, s32 *, 0x20C) + 1) < (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x120), s32 *, 8)) {
            var_r3 = temp_r31 + 0x50;
        } else {
            var_r3 = M2C_FIELD(arg0, void **, 0x124);
        }
        M2C_FIELD(arg0, f32 *, 0x220) = (f32) (((lbl_80389BB8 * M2C_FIELD(var_r3, f32 *, 0x44)) / lbl_80389BBC) / lbl_80385AF8);
        M2C_FIELD(arg0, s32 *, 0x214) = 0;
        M2C_FIELD(arg0, f32 *, 0x234) = (f32) lbl_80389BA8;
        temp_f1 = M2C_FIELD(arg0, f32 *, 0x21C);
        temp_f2 = M2C_FIELD(arg0, f32 *, 0x220);
        if (temp_f1 != temp_f2) {
            temp_f3 = M2C_FIELD(arg0, f32 *, 0x218);
            if (lbl_80389BA8 != temp_f3) {
                {
                    f32 s2 = temp_f2 * temp_f2;
                    f32 s1 = temp_f1 * temp_f1;
                    M2C_FIELD(arg0, f32 *, 0x224) = (f32) ((s2 - s1) / (lbl_80389BC0 * temp_f3));
                }
            }
        } else {
            M2C_FIELD(arg0, f32 *, 0x224) = (f32) lbl_80389BA8;
        }
    }
    if ((s32) M2C_FIELD(arg0, u8 *, 0x1A1) == 1) {
        temp_r6 = M2C_FIELD(arg0, s32 *, 0x170) + M2C_FIELD(arg0, s32 *, 0x90);
        temp_r4 = M2C_FIELD(arg0, s32 *, 0x174) + M2C_FIELD(arg0, s32 *, 0x94);
        arg_sp10 = temp_r6;
        temp_r0 = M2C_FIELD(arg0, s32 *, 0x178) + M2C_FIELD(arg0, s32 *, 0x98);
        M2C_FIELD(arg0, s32 *, 0x90) = temp_r6;
        M2C_FIELD(arg0, s32 *, 0x94) = temp_r4;
        arg_sp14 = temp_r4;
        arg_sp18 = temp_r0;
        M2C_FIELD(arg0, s32 *, 0x98) = temp_r0;
    }
}
