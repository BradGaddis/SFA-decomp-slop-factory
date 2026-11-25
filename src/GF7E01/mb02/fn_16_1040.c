#include "types.h"
#include "m2c_macros.h"

extern void *fn_8003D1D4(void *, void *, s32, u32);
extern void fn_8002010C(void *, u32, s32);
extern s32 fn_80110754(u32);
extern void fn_80020BC4(void *);
extern void *fn_800554C8(void *, u32, u32, u32);

extern void fn_16_994(void);
extern void fn_16_99C(void);
extern void fn_16_D4C(void);
extern u8 lbl_802B2900[];
extern s32 lbl_16_rodata_228[];
extern f32 lbl_16_rodata_288;
extern f32 lbl_16_rodata_28C;
extern f32 lbl_16_rodata_290;

void fn_16_1040(void *arg0) {
    u8 sp_frame[16] __attribute__((aligned(16)));
#define sp10 (*(s32 *)(sp_frame + 0x0))
#define sp14 (*(s32 *)(sp_frame + 0x4))
#define sp18 (*(s32 *)(sp_frame + 0x8))
#define sp10f (*(f32 *)(sp_frame + 0x0))
#define sp14f (*(f32 *)(sp_frame + 0x4))
#define sp18f (*(f32 *)(sp_frame + 0x8))

    void *temp_r31;
    u8 *var_r30;
    void *temp_r29;
    s32 var_r28;

    temp_r29 = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400);
    if (temp_r29 == NULL) {
        return;
    }
    fn_8002010C(temp_r29, 1U, -1);
    M2C_FIELD(temp_r29, void **, 0x20) = (void *) fn_16_D4C;
    M2C_FIELD(temp_r29, s32 *, 0x2C) = 0;
    M2C_FIELD(temp_r29, void **, 0xC8) = arg0;
    if (arg0 != NULL) {
        M2C_FIELD(temp_r29, s32 *, 0xCC) = *(s32 *) arg0;
    }

    var_r28 = 0;
    var_r30 = (u8 *) temp_r29;
    do {
        if (fn_80110754((u8) (var_r28 + 1)) == 0) {
            s32 *rp = (s32 *)((u8 *)lbl_16_rodata_228 + (*(volatile u32 *)sp_frame & 0));
            sp10 = rp[0];
            sp14 = rp[1];
            sp18 = rp[2];

            temp_r31 = fn_8003D1D4(lbl_802B2900, temp_r29, -1, 0x400);
            if (temp_r31 != NULL) {
                void *tmp;

                fn_8002010C(temp_r31, 4U, 0x1B);
                M2C_FIELD(temp_r31, u8 *, 0xAC) = 2;
                M2C_FIELD(temp_r31, void **, 0x20) = (void *) fn_16_99C;
                M2C_FIELD(temp_r31, s32 *, 0x2C) = 0;
                M2C_FIELD(temp_r31, void **, 0xC4) = (void *) fn_16_994;
                M2C_FIELD(temp_r31, f32 *, 0x80) = sp10f;
                M2C_FIELD(temp_r31, f32 *, 0x84) = sp14f;
                M2C_FIELD(temp_r31, f32 *, 0x88) = sp18f;
                M2C_FIELD(temp_r31, f32 *, 0x160) = sp10f;
                M2C_FIELD(temp_r31, f32 *, 0x164) = sp14f;
                M2C_FIELD(temp_r31, f32 *, 0x168) = sp18f;
                M2C_FIELD(temp_r31, f32 *, 0x164) = lbl_16_rodata_288;
                M2C_FIELD(temp_r31, s32 *, 0x150) = 0;
                goto after154;
                M2C_FIELD(temp_r31, void **, 0x154) = (void *) fn_16_994;
            after154:
                fn_80020BC4((u8 *) temp_r31 + 0x100);
                M2C_FIELD(temp_r31, f32 *, 0x114) = lbl_16_rodata_28C;
                M2C_FIELD(temp_r31, f32 *, 0x118) = lbl_16_rodata_290;
                M2C_FIELD(temp_r31, s32 *, 0x12C) = 0x3000;
                M2C_FIELD(temp_r31, s32 *, 0x130) = 0x400;
                M2C_FIELD(temp_r31, s32 *, 0x134) = 0x10;
                M2C_FIELD(temp_r31, s32 *, 0x138) = 0x2000;
                M2C_FIELD(temp_r31, s32 *, 0x13C) = -0x2000;
                M2C_FIELD(temp_r31, s16 *, 0xDE) = 0x96;

                tmp = fn_800554C8(temp_r31, 0U, 0U, 0U);
                M2C_FIELD(temp_r31, void **, 0x174) = tmp;
                if (tmp != NULL) {
                    M2C_FIELD(temp_r31, s32 *, 0x178) = *(s32 *) tmp;
                }

                tmp = M2C_FIELD(temp_r31, void **, 0x10);
                M2C_FIELD(temp_r31, void **, 0x17C) = tmp;
                if (tmp != NULL) {
                    M2C_FIELD(temp_r31, s32 *, 0x180) = *(s32 *) tmp;
                }

                switch (var_r28 + 1) {
                case 3:
                    M2C_FIELD(temp_r31, s16 *, 0x184) = 1;
                    M2C_FIELD(temp_r31, s16 *, 0x186) = 0xD;
                    break;
                case 2:
                    M2C_FIELD(temp_r31, s16 *, 0x184) = 2;
                    M2C_FIELD(temp_r31, s16 *, 0x186) = 0xE;
                    break;
                default:
                    M2C_FIELD(temp_r31, s16 *, 0x184) = 0;
                    M2C_FIELD(temp_r31, s16 *, 0x186) = 0xC;
                    break;
                }
            }

            M2C_FIELD(var_r30, void **, 0xD0) = temp_r31;
            if (temp_r31 != NULL) {
                M2C_FIELD(var_r30, s32 *, 0xD4) = *(s32 *) temp_r31;
            }
        }
        var_r28++;
        var_r30 += 8;
    } while (var_r28 < 3);
}