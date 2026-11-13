#include "types.h"

void *fn_11_34440(u8, s16);                         /* extern */
extern M2C_UNK fn_11_3C948(); /* extern */
extern M2C_UNK fn_800463B4();                              /* extern */
extern void fn_11_3EDB4();
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_802B2900;
extern M2C_UNK lbl_80385C90;
extern u32 lbl_80386450;

u32 fn_11_3E944(s32 arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    u8 sp_frame[16] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(s32 *)(sp_frame - 0x8))
#define arg_sp1C (*(s32 *)(sp_frame - 0x4))
#define arg_sp20 (*(s32 *)(sp_frame + 0x0))
#define arg_sp30 (*(M2C_UNK *)(sp_frame + 0x10))

    s32 temp_ctr;
    s32 temp_r23;
    s32 temp_r27;
    s32 temp_r6_2;
    s32 temp_r6_3;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r5;
    u32 temp_r5_2;
    u8 *temp_r3_4;
    u8 *temp_r3_5;
    u8 *temp_r6;
    u8 *phi_r3;
    s32 phi_ctr;
    s32 phi_r0;
    s32 phi_r23;
    u8 *phi_r31;
    s32 phi_r27;
    u8 *phi_r3_2;

    phi_r27 = arg3;
    if ((u32) lbl_80386450 == 0U) {
        return 0U;
    }
    phi_r31 = NULL;
    switch (arg2) {                                 /* irregular */
    case 2:
        temp_r27 = arg3 & 3;
        temp_r23 = temp_r27 * 2;
        phi_r27 = temp_r27;
        if ((s16) M2C_FIELD((lbl_80386450 + temp_r23), s16 *, 0xE8) >= 1) {
            return 0U;
        }
        temp_r3_2 = fn_8003AB80(arg4, arg5, temp_r27);
        phi_r31 = (void *) temp_r3_2;
        if (temp_r3_2 != 0) {
            temp_r6 = (unsigned char *) (lbl_80386450 + temp_r23);
            M2C_FIELD(temp_r6, s16 *, 0xE8) = (s16) (M2C_FIELD(temp_r6, s16 *, 0xE8) + 1);
            if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0x14) && (temp_r3_2 != 0) && ((u8) M2C_FIELD(temp_r3_2, u8 *, 4) == 6)) {
                fn_800463B4();
            }
        }
    default:
block_65:
        if (phi_r31 == NULL) {
            return 0U;
        }
        temp_r3_3 = fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x80);
        if (temp_r3_3 != 0) {
            fn_80020288((s32) temp_r3_3, 0);
            M2C_FIELD(temp_r3_3, M2C_UNK **, 0x20) = (int *) (&fn_11_3EDB4);
            M2C_FIELD(temp_r3_3, void **, 0x3C) = arg1;
            M2C_FIELD(temp_r3_3, s32 *, 0x40) = phi_r27;
            M2C_FIELD(temp_r3_3, s32 *, 0x44) = arg2;
            M2C_FIELD(temp_r3_3, s32 *, 0x48) = (s32) M2C_FIELD(phi_r31, u8 *, 4);
            M2C_FIELD(temp_r3_3, s32 *, 0x4C) = (s32) M2C_FIELD(phi_r31, s32 *, 0);
            M2C_FIELD(temp_r3_3, void **, 0x50) = phi_r31;
            M2C_FIELD(temp_r3_3, s32 *, 0x54) = arg6;
            M2C_FIELD(temp_r3_3, f32 *, 0x60) = (f32) M2C_FIELD(arg4, f32 *, 0);
            M2C_FIELD(temp_r3_3, f32 *, 0x64) = (f32) M2C_FIELD(arg4, f32 *, 4);
            M2C_FIELD(temp_r3_3, f32 *, 0x68) = (f32) M2C_FIELD(arg4, f32 *, 8);
            M2C_FIELD(temp_r3_3, s32 *, 0x70) = (s32) M2C_FIELD(arg5, s32 *, 0);
            M2C_FIELD(temp_r3_3, s32 *, 0x74) = (s32) M2C_FIELD(arg5, s32 *, 4);
            M2C_FIELD(temp_r3_3, s32 *, 0x78) = (s32) M2C_FIELD(arg5, s32 *, 8);
            M2C_FIELD(temp_r3_3, s32 *, 0x7C) = 0;
        }
        return (u32) phi_r31;
    case 3:
        if ((arg3 == 0x19) || (arg3 == 0x1A)) {
            if ((u8) M2C_FIELD(&lbl_80385C90, u8 *, 1) == 2) {
                /* add `extern f32 fn_11_34440(s32);` at file scope if retail shows a bare `bl` with no conversion */
                temp_r3_4 = fn_11_34440(M2C_FIELD(arg1, u8 *, 0xE), M2C_FIELD(arg1, s16 *, 0xA));
                M2C_FIELD(temp_r3_4, u8 *, 4) = (u8) (M2C_FIELD(temp_r3_4, u8 *, 4) | 4);
                return 0U;
            }
            if (arg1 != NULL) {
                phi_r3 = (unsigned char *) (lbl_80386450 + 0x714);
                phi_ctr = 0x10;
loop_24:
                temp_r5 = M2C_FIELD(phi_r3, u32 *, 0);
                if ((temp_r5 != 0U) || ((s32) M2C_FIELD(phi_r3, s32 *, 4) != 0)) {
                    temp_r6_2 = M2C_FIELD(phi_r3, s32 *, 4);
                    if ((temp_r6_2 == -1) && (temp_r5 == (u32) arg1)) {
                        phi_r0 = 1;
                    } else if (((u32) (temp_r5 + 0x10000) == 0xFFFF) && (temp_r6_2 == -1)) {
                        phi_r0 = 1;
                    } else {
                        temp_r5_2 = M2C_FIELD(phi_r3, u32 *, 8);
                        if ((temp_r5_2 != 0U) || ((s32) M2C_FIELD(phi_r3, s32 *, 0xC) != 0)) {
                            temp_r6_3 = M2C_FIELD(phi_r3, s32 *, 0xC);
                            if ((temp_r6_3 == -1) && (temp_r5_2 == (u32) arg1)) {
                                phi_r0 = 1;
                            } else if (((u32) (temp_r5_2 + 0x10000) == 0xFFFF) && (temp_r6_3 == -1)) {
                                phi_r0 = 1;
                            } else {
                                temp_ctr = phi_ctr - 1;
                                phi_r3 += 0x10;
                                phi_ctr = temp_ctr;
                                if (temp_ctr == 0) {
                                    goto block_41;
                                }
                                goto loop_24;
                            }
                        } else {
                            goto block_41;
                        }
                    }
                } else {
block_41:
                    phi_r0 = 0;
                }
                if (phi_r0 != 0) {
                    temp_r3_5 = fn_11_34440(M2C_FIELD(arg1, u8 *, 0xE), M2C_FIELD(arg1, s16 *, 0xA));
                    M2C_FIELD(temp_r3_5, u8 *, 4) = (u8) (M2C_FIELD(temp_r3_5, u8 *, 4) | 4);
                    return 0U;
                }
                goto block_44;
            }
            goto block_44;
        }
block_44:
        phi_r23 = 0;
        if ((arg1 != NULL) && (M2C_FIELD(fn_11_34440(M2C_FIELD(arg1, u8 *, 0xE), M2C_FIELD(arg1, s16 *, 0xA)), u8 *, 4) & 0x10)) {
            phi_r23 = 1;
        }
        if (phi_r23 != 0) {
            phi_r3_2 = (unsigned char *) (fn_8001F46C(arg4, (s32) (u8) arg3));
        } else {
            phi_r3_2 = (unsigned char *) (fn_80022DC4(arg4, (s32) (u8) arg3));
        }
        phi_r31 = phi_r3_2;
        if (arg1 != NULL) {
            if (((u32) (arg3 - 0x19) <= 1U) || (arg3 == 0x17) || (arg3 == 0x18)) {
                M2C_FIELD(arg1, s16 *, 0xC) = 0;
            } else if (arg6 == 0) {
                M2C_FIELD(arg1, s16 *, 0xC) = 0xF;
            }
        }
        goto block_65;
    case 6:
        fn_11_3C948(arg1, &arg_sp30, &arg_sp14, &arg_sp10);
        if (fn_80110754((s32) (u8) arg3) != 0) {
            return 0U;
        }
        phi_r31 = (unsigned char *) (fn_800550A0(arg0, arg3 >= 5, arg3, (s32) &arg_sp30, ((s32)0), ((s32)0)));
        goto block_65;
    case 7:
        if (fn_80110754((s32) (u8) arg3) != 0) {
            return 0U;
        }
        fn_8005520C((void *) arg0, (void *) (arg3 >= 5), (void *) arg3, (void *) M2C_FIELD(arg1, s16 *, 0x10), NULL, NULL);
        phi_r31 = ((s32)0);
        goto block_65;
    case 4:
        arg_sp18 = arg4;
        arg_sp1C = arg5;
        arg_sp20 = (int) (arg1);
        temp_r3 = fn_8002075C(arg3, arg0, (s32) &arg_sp18);
        phi_r31 = (void *) temp_r3;
        if ((u32) (arg3 - 0x11) > 1U) {
            return temp_r3;
        }
        goto block_65;
    }
}
