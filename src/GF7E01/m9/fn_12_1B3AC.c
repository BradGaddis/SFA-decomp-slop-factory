#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_12_rodata_AE0;
__declspec(section ".data") extern const f32 lbl_12_rodata_B00;
__declspec(section ".data") extern const f32 lbl_12_rodata_B04;
__declspec(section ".data") extern f32 lbl_12_rodata_B08;
extern M2C_UNK lbl_802B2900;

typedef struct {
    u32 x;
    u32 y;
    u32 z;
} Vec3s;

extern void fn_80123974(void *, void *, u8);
extern void *fn_80108CD8(u8, u8);
extern u8 fn_80108DA4(u8);
extern void fn_8003CFD0(void *, void *);
extern void fn_800159AC(void *, void *);
extern void fn_80067D2C(u32, void *, u32, void *, u32);
extern void fn_8011E7C4(void *, void *, void *, u32, s8);

void fn_12_1B3AC(u8 *arg0, u8 *arg1) {
    f32 sp10[4] __attribute__((aligned(16)));
    f32 var_f31;
    s8 var_r0;
    s8 var_r0_2;
    s32 var_r29;

    M2C_FIELD(arg0, u16 *, 0x100) = 0x9000U;
    M2C_FIELD(arg0, f32 *, 0x80) = M2C_FIELD(arg1, f32 *, 0x10);
    M2C_FIELD(arg0, f32 *, 0x84) = M2C_FIELD(arg1, f32 *, 0x14);
    M2C_FIELD(arg0, f32 *, 0x88) = M2C_FIELD(arg1, f32 *, 0x18);
    M2C_FIELD(arg0, s32 *, 0x90) = M2C_FIELD(arg1, s32 *, 0x20);
    M2C_FIELD(arg0, s32 *, 0x94) = M2C_FIELD(arg1, s32 *, 0x24);
    M2C_FIELD(arg0, s32 *, 0x98) = M2C_FIELD(arg1, s32 *, 0x28);
    M2C_FIELD(arg0, f32 *, 0x150) = M2C_FIELD(arg1, f32 *, 0x10);
    M2C_FIELD(arg0, f32 *, 0x154) = M2C_FIELD(arg1, f32 *, 0x14);
    M2C_FIELD(arg0, f32 *, 0x158) = M2C_FIELD(arg1, f32 *, 0x18);
    M2C_FIELD(arg0, s32 *, 0x160) = M2C_FIELD(arg1, s32 *, 0x20);
    M2C_FIELD(arg0, s32 *, 0x164) = M2C_FIELD(arg1, s32 *, 0x24);
    M2C_FIELD(arg0, s32 *, 0x168) = M2C_FIELD(arg1, s32 *, 0x28);
    M2C_FIELD(arg0, u8 *, 0xAC) = 2U;
    fn_80123974(arg0 + 0x120, arg0 + 0x90, M2C_FIELD(arg0, u8 *, 0xAC));
    M2C_FIELD(arg0, s32 *, 0x264) = 0;
    M2C_FIELD(arg0, f32 *, 0x19C) = lbl_12_rodata_B00;
    M2C_FIELD(arg0, u8 *, 0x258) = (u8) ((M2C_FIELD(arg1, u8 *, 0x30) >> 6) & 3);
    if (M2C_FIELD(arg0, u8 *, 0x258) != 0) {
        f32 var_f1 = lbl_12_rodata_B04;
        M2C_FIELD(arg0, u8 *, 0x259) = (u8) ((M2C_FIELD(arg1, u16 *, 0x30) >> 4) & 0xFF);
        M2C_FIELD(arg0, u8 *, 0x25B) = 0U;
        M2C_FIELD(arg0, f32 *, 0x25C) = var_f1;
        M2C_FIELD(arg0, void **, 0x260) = fn_80108CD8(M2C_FIELD(arg0, u8 *, 0x259), M2C_FIELD(arg0, u8 *, 0x25B));
        M2C_FIELD(arg0, s8 *, 0x25A) = fn_80108DA4(M2C_FIELD(arg0, u8 *, 0x259));
        if (M2C_FIELD(arg0, void **, 0x260) == NULL) {
            fn_8003CFD0(&lbl_802B2900, arg0);
            return;
        }
    }
    fn_800159AC(arg0 + 0x1E0, arg0 + 0x40);
    fn_80067D2C(0x19DU, arg0, 0U, arg0 + 0x1E0, 0x1011U);
    *(Vec3s *) sp10 = M2C_FIELD(&lbl_12_rodata_AE0, Vec3s *, 0);
    if ((M2C_FIELD(arg1, u8 *, 0x31) & 0xF) == 1U) {
        var_r0 = 0x12;
    } else if ((M2C_FIELD(arg1, u8 *, 0x31) & 0xF) == 2U) {
        var_r0 = 0x11;
    } else {
        var_r0 = -1;
    }
    var_f31 = lbl_12_rodata_B08;
    var_r29 = 0;
loop:
    var_r0_2 = (var_r29 & 1) ? -1 : var_r0;
    fn_8011E7C4(arg0, sp10, arg0 + 0x90, 2U, var_r0_2);
    var_r29 += 1;
    sp10[2] *= var_f31;
    if (var_r29 < 2) {
        goto loop;
    }
}
