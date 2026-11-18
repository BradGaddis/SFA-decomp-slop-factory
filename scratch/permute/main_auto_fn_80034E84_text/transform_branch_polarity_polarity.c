#include "types.h"

void *fn_80024BF4(s32 *, s16);                      /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2E54;
extern f32 lbl_80385AF8;
extern const f32 lbl_8038736C;
extern const f32 lbl_80387370;
extern const f32 lbl_80387380;

u32 fn_80034E84(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, f32 farg0, f32 farg1) {
    u8 sp_frame[192] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s32 *)(sp_frame - 0x10))
#define arg_sp14 (*(M2C_UNK *)(sp_frame - 0xC))
#define arg_sp20 (*(M2C_UNK *)(sp_frame + 0x0))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp50 (*(f32 *)(sp_frame + 0x30))
#define arg_sp54 (*(f32 *)(sp_frame + 0x34))
#define arg_sp58 (*(f32 *)(sp_frame + 0x38))
#define arg_sp60 (*(M2C_UNK *)(sp_frame + 0x40))
#define arg_sp90 (*(u32 *)(sp_frame + 0x70))

    f32 temp_f1;
    s16 temp_r0_4;
    s16 temp_r30;
    s16 temp_r4_3;
    s32 temp_r10_2;
    u16 temp_r0;
    u16 temp_r0_2;
    u16 temp_r0_3;
    u16 temp_r3_2;
    u32 temp_ret;
    u8 temp_r0_5;
    u8 temp_r10;
    u8 temp_r4;
    u8 *temp_r23;
    u8 *temp_r3;
    u8 *temp_r3_3;
    u8 *temp_r3_4;
    u8 *temp_r4_2;
    u8 *temp_r8;
    u8 *temp_r8_2;
    u8 *temp_r8_3;
    u8 *temp_r9;
    u8 *temp_r9_2;
    s16 phi_r7;
    s16 phi_r7_2;
    s16 phi_r7_3;
    s16 phi_r7_4;
    s16 phi_r4;
    u16 phi_r6;
    f32 phi_f31;
    s32 phi_r5;
    u32 phi_r0;
    u8 *phi_r3;
    u16 phi_r6_2;
    u16 phi_r6_3;
    u16 phi_r6_4;

    f32 __m2c_bw1;
  phi_r4 = (s16) arg1;
     temp_r10 = M2C_FIELD(arg0, u8 *, 0xE6);
    phi_r6 = 0U;
    phi_r6_2 = 0U;
    phi_r6_3 = 0U;
    phi_r6_4 = 0U;
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) != 1) {
        phi_r6 = 0xFU;
    } else if (!(temp_r10 < 4U)) {
                return 1U;
            }
                temp_r4 = M2C_FIELD(((u8 *)&lbl_802A2E54 + temp_r10), u8 *, 0x14);
                temp_r10_2 = M2C_FIELD(&lbl_802A2E54, u8 *, 0) & 1;
                phi_r4 = (s16) temp_r4;
                if (temp_r10_2 != 0) {
                phi_r7 = M2C_FIELD(&lbl_802A2B60, s16 *, 0x18);
                } else {
                phi_r7 = M2C_FIELD(&lbl_802A2B60, s16 *, 0x1C);
                }
                if (((s32) temp_r4 == (s32) M2C_FIELD(&lbl_802A2E54, u8 *, 0x14)) || (phi_r7 <= 0)) {
                temp_r0 = 1 << 0;
                *((s32 *) &phi_r6) = temp_r0;
                phi_r6_2 = temp_r0;
                phi_r6_3 = temp_r0;
                phi_r6_4 = temp_r0;
                }
                temp_r8 = (u8 *)&lbl_802A2B60 + 0x48;
                temp_r9 = (u8 *)&lbl_802A2E54 + 1;
                if (temp_r10_2 != 0) {
                phi_r7_2 = M2C_FIELD(temp_r8, s16 *, 0x18);
                } else {
                phi_r7_2 = M2C_FIELD(temp_r8, s16 *, 0x1C);
                }
                if (((s32) temp_r4 == (s32) M2C_FIELD(temp_r9, u8 *, 0x14)) || (phi_r7_2 <= 0)) {
                temp_r0_2 = phi_r6_4 | (1 * 2);
                *((s32 *) &phi_r6) = temp_r0_2;
                phi_r6_2 = temp_r0_2;
                phi_r6_3 = temp_r0_2;
                }
                temp_r8_2 = temp_r8 + 0x48;
                temp_r9_2 = temp_r9 + 1;
                if (temp_r10_2 != 0) {
                phi_r7_3 = M2C_FIELD(temp_r8_2, s16 *, 0x18);
                } else {
                phi_r7_3 = M2C_FIELD(temp_r8_2, s16 *, 0x1C);
                }
                if (((s32) temp_r4 == (s32) M2C_FIELD(temp_r9_2, u8 *, 0x14)) || (phi_r7_3 <= 0)) {
                temp_r0_3 = phi_r6_3 | (1 * 4);
                phi_r6 = temp_r0_3;
                phi_r6_2 = temp_r0_3;
                }
                temp_r8_3 = temp_r8_2 + 0x48;
                if (temp_r10_2 != 0) {
                phi_r7_4 = M2C_FIELD(temp_r8_3, s16 *, 0x18);
                } else {
                phi_r7_4 = M2C_FIELD(temp_r8_3, s16 *, 0x1C);
                }
                if (((s32) temp_r4 == (s32) M2C_FIELD((temp_r9_2 + 1), u8 *, 0x14)) || (phi_r7_4 <= 0)) {
                phi_r6 = (u16) (phi_r6_2 | (1 * 8));
                }
                }
                arg_sp10 = 0;
                temp_r30 = -(s16) arg5;
                phi_f31 = lbl_80387380 + farg0;
                loop_42:
                temp_r3 = fn_80024BF4(&arg_sp10, phi_r4);
                if (temp_r3 != NULL) {
                temp_r4_2 = M2C_FIELD(temp_r3, void **, 0);
                temp_r3_2 = M2C_FIELD(temp_r4_2, u16 *, 0xC8);
                phi_r4 = (s16) temp_r4_2;
                if ((temp_r3_2 & 0x8000) && !(temp_r3_2 & phi_r6) && (arg0 != (u32) temp_r4_2)) {
                arg_sp40 = M2C_FIELD(temp_r3, f32 *, 0x40);
                arg_sp44 = M2C_FIELD(temp_r3, f32 *, 0x44);
                arg_sp48 = M2C_FIELD(temp_r3, f32 *, 0x48);
                fn_8015E8A8(&arg_sp30, &arg_sp40, (void *) arg4);
                temp_ret = fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0));
                temp_f1 = (*( f32 *)(void *)&(temp_ret));
                phi_r4 = (s16) (u32) (u64) temp_ret;
                if (!(temp_f1 > phi_f31)) {
                fn_8002045C((s32) &arg_sp40, (s32) &arg_sp40);
                ((s32)0);
                phi_r4 = (s16) (u32) (u64) fn_8002045C((s32) &arg_sp20, (s32) arg4);
                if (arg_sp48 != arg_sp28) {
                temp_r0_4 = (s16) (arg_sp40 - (f32) (s16) arg2);
                temp_r4_3 = (s16) (arg_sp44 - (f32) (s16) arg3);
                phi_r4 = temp_r4_3;
                if ((temp_r0_4 >= temp_r30) && (temp_r0_4 <= (s16) arg5) && (temp_r4_3 >= temp_r30) && (temp_r4_3 <= (s16) arg5) && !(arg_sp48 < lbl_80387370)) {
                M2C_FIELD(arg1, void **, 0) = (void *) M2C_FIELD(temp_r3, void **, 0);
                temp_r3_3 = M2C_FIELD(temp_r3, void **, 0);
                phi_f31 = temp_f1;
                if (temp_r3_3 != NULL) {
                phi_r5 = M2C_FIELD(temp_r3_3, s32 *, 0);
                } else {
                phi_r5 = 0;
                }
                M2C_FIELD(arg1, s32 *, 4) = phi_r5;
                M2C_FIELD(arg1, s16 *, 0xA) = (s16) (arg_sp40 - (f32) (s16) arg2);
                M2C_FIELD(arg1, s16 *, 0xC) = (s16) (arg_sp44 - (f32) (s16) arg3);
                arg_sp50 = arg_sp30;
                arg_sp54 = arg_sp34;
                arg_sp58 = arg_sp38;
                phi_r4 = (s16) arg2 ^ 0x80000000;
                }
                }
                }
                }
                goto loop_42;
                }
                if (phi_f31 > farg0) {
                M2C_FIELD(arg1, void **, 0) = NULL;
                M2C_FIELD(arg1, s32 *, 4) = 0;
                M2C_FIELD(arg1, s16 *, 8) = (s16) (lbl_8038736C * -lbl_80385AF8);
                M2C_FIELD(arg1, s16 *, 0xC) = 0;
                M2C_FIELD(arg1, s16 *, 0xA) = 0;
                M2C_FIELD(arg1, u8 *, 0x12) = 0xFFU;
                M2C_FIELD(arg1, s8 *, 0x13) = 0;
                return 0U;
                }
                temp_r23 = M2C_FIELD(arg1, void **, 0);
                fn_8015E904(&arg_sp14, &arg_sp50);
                __m2c_bw1 = (fn_80061F84(arg4, (u32) &arg_sp14, (u32) &arg_sp60, arg0, 0x40U, lbl_8038736C, phi_f31, ((s32)0), ((s32)0), ((s32)0)));
                if (((*( f32 *)(void *)&__m2c_bw1) > lbl_80387370) && (arg_sp90 != (u32) temp_r23)) {
                phi_r0 = 0U;
                } else {
                phi_r0 = 1U;
                }
                if (phi_r0 != 0U) {
                M2C_FIELD(arg1, u8 *, 0x12) = 0xFFU;
                temp_r3_4 = M2C_FIELD(arg1, void **, 0);
                phi_r3 = temp_r3_4;
                if (temp_r3_4 != NULL) {
                if ((u8) M2C_FIELD(temp_r3_4, u8 *, 4) == 0) {
                phi_r3 = M2C_FIELD(temp_r3_4, void **, 0x10);
                }
                temp_r0_5 = M2C_FIELD(phi_r3, u8 *, 4);
                if ((s32) temp_r0_5 < 8) {
                if ((s32) temp_r0_5 < 5) {
                } else {
                M2C_FIELD(arg1, u8 *, 0x12) = (u8) M2C_FIELD(phi_r3, u8 *, 0xE6);
                }
        }
        goto block_59;
    }
    M2C_FIELD(arg1, void **, 0) = NULL;
    M2C_FIELD(arg1, s32 *, 4) = 0;
    M2C_FIELD(arg1, s16 *, 8) = (s16) (lbl_8038736C * -lbl_80385AF8);
    M2C_FIELD(arg1, s16 *, 0xC) = 0;
    M2C_FIELD(arg1, s16 *, 0xA) = 0;
    M2C_FIELD(arg1, u8 *, 0x12) = 0xFFU;
    M2C_FIELD(arg1, s8 *, 0x13) = 0;
block_59:
    return 0U;
}
