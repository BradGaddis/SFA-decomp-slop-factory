#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A65A0;
extern const f32 lbl_80387088;
extern const f32 lbl_80387098;

u32 fn_8002478C(u32 arg0, u32 arg1) {
    u8 sp_frame[288] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp40 (*(s16 *)(sp_frame + 0x20))
#define arg_sp140 (*(u16 *)(sp_frame + 0x120))
#define arg_sp144 (*(u16 *)(sp_frame + 0x124))
#define arg_sp148 (*(u16 *)(sp_frame + 0x128))
#define arg_sp14C (*(u16 *)(sp_frame + 0x12C))
#define arg_sp150 (*(s16 *)(sp_frame + 0x130))

    s16 *temp_r4_3;
    s16 *temp_r4_4;
    s16 temp_r28;
    s16 temp_r7_3;
    s32 (*temp_r12)(u32, u32);
    s32 temp_ctr;
    s32 temp_r3;
    s32 temp_r5;
    s32 temp_r7;
    s32 temp_r7_2;
    u16 temp_r31;
    u16 temp_r3_2;
    u32 temp_ctr_2;
    u32 temp_ctr_3;
    u32 temp_r0_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u8 temp_r0;
    u8 temp_r4;
    u8 *temp_r30;
    u8 *temp_r3_5;
    u8 *temp_r3_6;
    u8 *temp_r3_7;
    u8 *temp_r4_2;
    u8 *temp_r8;
    s32 phi_r29;
    u8 *phi_r30;
    s32 phi_r3;
    s16 *phi_r5;
    s32 phi_ctr;
    s32 phi_r7;
    s16 *phi_r4;
    u32 phi_ctr_2;
    s16 *phi_r4_2;
    u32 phi_ctr_3;
    s16 phi_r6;
    s16 phi_r7_2;
    s32 phi_r30_2;
    u8 *phi_r4_3;
    s32 phi_r3_2;
    s32 phi_r7_3;
    u32 phi_r3_3;
    s16 *phi_r31;

    arg_sp140 = 0;
    arg_sp140 = 1;
    arg_sp144 = 2;
    arg_sp144 = 3;
    arg_sp148 = 4;
    arg_sp148 = 5;
    arg_sp14C = 6;
    arg_sp14C = 7;
    arg_sp150 = 0;
    M2C_FIELD(arg1, void **, 0) = NULL;
    M2C_FIELD(arg1, f32 *, 4) = (f32) lbl_80387088;
    temp_r28 = M2C_FIELD(&lbl_802A65A0, s16 *, 8);
    temp_r30 = M2C_FIELD(&lbl_802A65A0, void **, 0);
    fn_8015CD34();
    temp_r4 = M2C_FIELD(arg0, u8 *, 0x2A);
    temp_r3 = temp_r4 - 4;
    arg_sp10 = lbl_80387098;
    temp_r31 = (u16) ((1 << temp_r4) & ((temp_r3 - temp_r3) - !M2C_CARRY)) | 0x2000;
    phi_r29 = 0;
    phi_r30 = temp_r30;
loop_30:
    if ((phi_r29 < temp_r28) != 0) {
        temp_r4_2 = M2C_FIELD(phi_r30, void **, 0);
        if (((u32) temp_r4_2 != 0) && ((u32) M2C_FIELD((u32) temp_r4_2, u32 *, 0) == (u32) M2C_FIELD((u32) phi_r30, u32 *, 4)) && ((u32) M2C_FIELD(arg0, u32 *, 0) != (u32) temp_r4_2)) {
            temp_r3_2 = M2C_FIELD(temp_r4_2, u16 *, 0xC8);
            if (!(temp_r31 & temp_r3_2) && (M2C_FIELD(arg0, s32 *, 0x24) & temp_r3_2)) {
                temp_r8 = M2C_FIELD(temp_r4_2, void **, 0xC0);
                temp_r0 = M2C_FIELD(temp_r8, u8 *, 0x1C);
                phi_r3 = 0;
                switch ((s32) temp_r0) {            /* irregular */
                case 1:
                    phi_r3 = fn_80023914((u32) &arg_sp10, (u32) &arg_sp30, (u32) &arg_sp20, arg0 + 4, (u32) (phi_r30 + 0x10), (u32) temp_r8, (u32) (phi_r30 + 0x50), 0U, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    break;
                case 2:
                    phi_r3 = fn_80023E60((u32) &arg_sp10, (u32) &arg_sp30, (u32) &arg_sp20, arg0 + 4, (u32) (phi_r30 + 0x10), (u32) temp_r8, (u32) (phi_r30 + 0x50), 0U, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    break;
                }
                if (phi_r3 != 0) {
                    if (arg_sp150 > 0) {
                        temp_r7 = arg_sp150 - 1;
                        phi_r5 = &(&arg_sp40)[temp_r7];
                        phi_ctr = temp_r7 + 1;
                        phi_r7 = temp_r7;
                        phi_r7_3 = temp_r7;
                        if (temp_r7 >= 0) {
loop_15:
                            if (!(*(&arg_sp40 + (M2C_FIELD(phi_r5, s16 *, 0x100) << 5)) < arg_sp10)) {
                                temp_r7_2 = phi_r7_3 - 1;
                                temp_ctr = phi_ctr - 1;
                                phi_r5 -= 2;
                                phi_ctr = temp_ctr;
                                phi_r7 = temp_r7_2;
                                phi_r7_3 = temp_r7_2;
                                if (temp_ctr != 0) {
                                    goto loop_15;
                                }
                            }
                        }
                        temp_r7_3 = phi_r7 + 1;
                        phi_r7_2 = temp_r7_3;
                        if (temp_r7_3 < 8) {
                            if (arg_sp150 < 8) {
                                arg_sp150 += 1;
                            }
                            temp_r5 = arg_sp150 - 1;
                            temp_r4_3 = &(&arg_sp40)[temp_r5];
                            temp_r3_3 = temp_r5 - temp_r7_3;
                            phi_r4 = temp_r4_3;
                            phi_r4_2 = temp_r4_3;
                            phi_r6 = M2C_FIELD(&(&arg_sp40)[arg_sp150], s16 *, 0xFE);
                            phi_r3_3 = temp_r3_3;
                            if (temp_r7_3 < temp_r5) {
                                temp_r0_2 = temp_r3_3 >> 3U;
                                phi_ctr_2 = temp_r0_2;
                                if (temp_r0_2 != 0) {
                                    do {
                                        M2C_FIELD(phi_r4, s16 *, 0x100) = (s16) M2C_FIELD(phi_r4, s16 *, 0xFE);
                                        M2C_FIELD(phi_r4, s16 *, 0xFE) = (s16) M2C_FIELD(phi_r4, s16 *, 0xFC);
                                        M2C_FIELD(phi_r4, s16 *, 0xFC) = (s16) M2C_FIELD(phi_r4, s16 *, 0xFA);
                                        M2C_FIELD(phi_r4, s16 *, 0xFA) = (s16) M2C_FIELD(phi_r4, s16 *, 0xF8);
                                        M2C_FIELD(phi_r4, s16 *, 0xF8) = (s16) M2C_FIELD(phi_r4, s16 *, 0xF6);
                                        M2C_FIELD(phi_r4, s16 *, 0xF6) = (s16) M2C_FIELD(phi_r4, s16 *, 0xF4);
                                        M2C_FIELD(phi_r4, s16 *, 0xF4) = (s16) M2C_FIELD(phi_r4, s16 *, 0xF2);
                                        M2C_FIELD(phi_r4, s16 *, 0xF2) = (s16) M2C_FIELD(phi_r4, s16 *, 0xF0);
                                        temp_r4_4 = phi_r4 - 0x10;
                                        temp_ctr_2 = phi_ctr_2 - 1;
                                        phi_r4 = temp_r4_4;
                                        phi_ctr_2 = temp_ctr_2;
                                        phi_r4_2 = temp_r4_4;
                                    } while (temp_ctr_2 != 0);
                                    temp_r3_4 = temp_r3_3 & 7;
                                    phi_r3_3 = temp_r3_4;
                                    if (temp_r3_4 != 0) {
                                        goto block_24;
                                    }
                                } else {
block_24:
                                    phi_ctr_3 = phi_r3_3;
                                    do {
                                        M2C_FIELD(phi_r4_2, s16 *, 0x100) = (s16) M2C_FIELD(phi_r4_2, s16 *, 0xFE);
                                        temp_ctr_3 = phi_ctr_3 - 1;
                                        phi_r4_2 -= 2;
                                        phi_ctr_3 = temp_ctr_3;
                                    } while (temp_ctr_3);
                                }
                            }
                            goto block_28;
                        }
                    } else {
                        arg_sp150 = 1;
                        phi_r6 = 0;
                        phi_r7_2 = 0;
block_28:
                        M2C_FIELD(&(&arg_sp40)[phi_r7_2], s16 *, 0x100) = phi_r6;
                        temp_r3_5 = (unsigned char *) (&arg_sp40 + (phi_r6 << 5));
                        M2C_FIELD(temp_r3_5, f32 *, 0) = arg_sp10;
                        M2C_FIELD(temp_r3_5, f32 *, 4) = arg_sp20;
                        M2C_FIELD(temp_r3_5, f32 *, 8) = arg_sp24;
                        M2C_FIELD(temp_r3_5, f32 *, 0xC) = arg_sp28;
                        M2C_FIELD(temp_r3_5, f32 *, 0x10) = arg_sp30;
                        M2C_FIELD(temp_r3_5, f32 *, 0x14) = arg_sp34;
                        M2C_FIELD(temp_r3_5, f32 *, 0x18) = arg_sp38;
                        M2C_FIELD(temp_r3_5, void **, 0x1C) = phi_r30;
                    }
                }
            }
        }
        phi_r29 += 1;
        phi_r30 += 0xA0;
        goto loop_30;
    }
    fn_8015CD98();
    phi_r30_2 = 0;
    phi_r31 = &arg_sp40;
loop_32:
    if ((phi_r30_2 < 0) || (phi_r30_2 >= arg_sp150)) {
        phi_r4_3 = NULL;
    } else {
        phi_r4_3 = (unsigned char *) (&arg_sp40 + (M2C_FIELD(phi_r31, s16 *, 0x100) << 5));
    }
    if (phi_r4_3 != NULL) {
        temp_r3_6 = *M2C_FIELD(phi_r4_3, void ***, 0x1C);
        M2C_FIELD(arg1, void **, 0) = temp_r3_6;
        M2C_FIELD(arg1, f32 *, 8) = (f32) M2C_FIELD(phi_r4_3, f32 *, 0x10);
        M2C_FIELD(arg1, f32 *, 0xC) = (f32) M2C_FIELD(phi_r4_3, f32 *, 0x14);
        M2C_FIELD(arg1, f32 *, 0x10) = (f32) M2C_FIELD(phi_r4_3, f32 *, 0x18);
        M2C_FIELD(arg1, f32 *, 0x14) = (f32) M2C_FIELD(phi_r4_3, f32 *, 4);
        M2C_FIELD(arg1, f32 *, 0x18) = (f32) M2C_FIELD(phi_r4_3, f32 *, 8);
        M2C_FIELD(arg1, f32 *, 0x1C) = (f32) M2C_FIELD(phi_r4_3, f32 *, 0xC);
        M2C_FIELD(arg1, f32 *, 4) = (f32) M2C_FIELD(phi_r4_3, f32 *, 0);
        M2C_FIELD(arg1, u8 *, 0x20) = (u8) M2C_FIELD(temp_r3_6, u8 *, 0xCC);
        temp_r3_7 = M2C_FIELD(arg1, void **, 0);
        if ((temp_r3_7 == NULL) || !(M2C_FIELD(temp_r3_7, u8 *, 5) & 2)) {
            phi_r3_2 = 0;
        } else if ((u32) (M2C_FIELD(temp_r3_7, s32 *, 0) + 0x10000) == 0xFFFF) {
            phi_r3_2 = 0;
        } else {
            temp_r12 = M2C_FIELD(temp_r3_7, s32 (**)(u32, u32), 0xC4);
            if (temp_r12 == NULL) {
                phi_r3_2 = 0;
            } else if ((u16) M2C_FIELD(arg0, u16 *, 0x28) < 0xA8U) {
                phi_r3_2 = temp_r12(arg0, arg1);
            } else {
                phi_r3_2 = 0;
            }
        }
        if (phi_r3_2 == 0) {
            return 1U;
        }
        phi_r30_2 += 1;
        phi_r31 += 2;
        goto loop_32;
    }
    return 0U;
}
