#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8025FB34;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;
extern const f32 lbl_8038A6D8;
extern const f32 lbl_8038A6E0;
extern const f32 lbl_8038A6F8;
extern f32 lbl_8038A73C;
extern f32 lbl_8038A770;
extern const f32 lbl_8038A774;

u32 fn_8011D4B8(u32 arg0) {
    u8 sp_frame[176] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp20 (*(M2C_UNK *)(sp_frame + 0x0))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp40 (*(M2C_UNK *)(sp_frame + 0x20))
#define arg_spAC (*(s32 *)(sp_frame + 0x8C))

    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_ret;
    s32 temp_ctr;
    s32 temp_r19;
    s32 temp_r30;
    s32 temp_r4_2;
    s32 temp_r6;
    u32 *temp_r3;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u8 temp_r4;
    u8 *temp_r31;
    u8 *temp_r31_2;
    u8 *temp_r3_2;
    u8 *temp_r5;
    u8 *phi_r8;
    s32 phi_r6;
    u8 *phi_r7;
    s32 phi_ctr;
    u8 *phi_r28;
    s32 phi_r30;
    u8 *phi_r31;
    s32 phi_r4;

    f32 __m2c_bw1;
    temp_r3 = M2C_FIELD(arg0, u32 **, 0x10);
    temp_r31 = M2C_FIELD(arg0, void **, 0xC0);
    if (temp_r3 != NULL) {
        if (((u32) temp_r3 != (u32) M2C_FIELD(arg0, u32 *, 0xD0)) || ((u32) *temp_r3 != (u32) M2C_FIELD(arg0, u32 *, 0xD4))) {
            return fn_8003CFD0((u32) &lbl_802B2900, arg0);
        }
        fn_80106FBC(&arg_sp40);
        if ((arg_spAC < 0x1B) && ((s8) M2C_FIELD(arg0, u8 *, 0xED) != 0)) {
            M2C_FIELD(arg0, u8 *, 0xED) = 0U;
            temp_r5 = (u8 *)&lbl_8025FB34 + ((M2C_FIELD(arg0, u8 *, 0xF1) % 6) * 0x34);
            phi_r8 = (unsigned char *) (arg0 + 4);
            phi_r6 = 1;
            phi_r7 = M2C_FIELD(arg0, u8 **, 0xC0) + 0xC0;
            phi_ctr = 2;
            do {
                M2C_FIELD(phi_r8, f32 *, 0xD8) = (f32) lbl_8038A6D8;
                switch (phi_r6) {                   /* switch 1; irregular */
                case 1:                             /* switch 1 */
                    M2C_FIELD(phi_r7, f32 *, 0x84) = (f32) M2C_FIELD(temp_r5, f32 *, 4);
                    break;
                case 2:                             /* switch 1 */
                    M2C_FIELD(phi_r7, s32 *, 0x94) = (s32) M2C_FIELD(temp_r5, s32 *, 0x14);
                    break;
                case 3:                             /* switch 1 */
                    M2C_FIELD(phi_r7, s32 *, 0x98) = (s32) M2C_FIELD(temp_r5, s32 *, 0x24);
                    break;
                }
                temp_r6 = phi_r6 + 1;
                M2C_FIELD(phi_r8, f32 *, 0xDC) = (f32) lbl_8038A6D8;
                switch (temp_r6) {                  /* switch 2; irregular */
                case 1:                             /* switch 2 */
                    M2C_FIELD(phi_r7, f32 *, 0x144) = (f32) M2C_FIELD(temp_r5, f32 *, 4);
                    break;
                case 2:                             /* switch 2 */
                    M2C_FIELD(phi_r7, s32 *, 0x154) = (s32) M2C_FIELD(temp_r5, s32 *, 0x14);
                    break;
                case 3:                             /* switch 2 */
                    M2C_FIELD(phi_r7, s32 *, 0x158) = (s32) M2C_FIELD(temp_r5, s32 *, 0x24);
                    break;
                }
                temp_ctr = phi_ctr - 1;
                phi_r8 += 8;
                phi_r6 = temp_r6 + 1;
                phi_r7 += 0x180;
                phi_ctr = temp_ctr;
            } while (temp_ctr != 0);
        }
        temp_r19 = M2C_FIELD(arg0, u8 *, 0xF1) % 6;
        if (((u8) M2C_FIELD(temp_r31, u8 *, 0x2F1) >> 2U) & 1) {
            M2C_FIELD(arg0, f32 *, 0xFC) = (f32) (M2C_FIELD(arg0, f32 *, 0xFC) + lbl_80385B08);
            ((s32)0);
            temp_r31_2 = temp_r31 + 0xC0;
            phi_r31 = temp_r31_2;
            if (M2C_FIELD(arg0, f32 *, 0xFC) == lbl_8038A6F8) {
                if (M2C_FIELD(arg0, u8 *, 0x100) & 1) {
                    arg_sp30 = lbl_8038A6D8;
                    arg_sp34 = lbl_8038A6E0;
                    arg_sp38 = lbl_8038A770;
                } else {
                    arg_sp30 = lbl_8038A6D8;
                    arg_sp34 = lbl_8038A6E0;
                    arg_sp38 = lbl_8038A774;
                }
                arg_sp30 += M2C_FIELD(temp_r31_2, f32 *, 0x70);
                arg_sp34 += M2C_FIELD(temp_r31_2, f32 *, 0x74);
                arg_sp38 += M2C_FIELD(temp_r31_2, f32 *, 0x78);
                fn_800D335C((u32) &arg_sp10, 0U, 0U, 0x27CU, (u32) &arg_sp30, 0U, 0U, 1U, lbl_8038A6E0);
                M2C_FIELD(arg0, f32 *, 0xFC) = (f32) lbl_8038A6D8;
                M2C_FIELD(arg0, u8 *, 0x100) = (u8) (M2C_FIELD(arg0, u8 *, 0x100) ^ 1);
            }
            fn_8001DA20(0U, (u32) &arg_sp20);
            fn_8015E8A8(&arg_sp20, &arg_sp20, temp_r31_2 + 0x70);
            __m2c_bw1 = (fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
            temp_f1 = (*( f32 *)(void *)&__m2c_bw1);
            temp_r4 = M2C_FIELD(arg0, u8 *, 0xED);
            if (((s8) temp_r4 != 0) || !(*((u8 *)&lbl_8025FB34 + (temp_r19 * 0x34)) < temp_f1) || ((s8) temp_r4 != 0)) {
                temp_r4_2 = temp_r19 * 0x34;
                M2C_FIELD(arg0, u8 *, 0xED) = 1U;
                temp_r3_2 = (u8 *)&lbl_8025FB34 + temp_r4_2;
                phi_r28 = (unsigned char *) (arg0 + 4);
                phi_r30 = 1;
                phi_r4 = temp_r4_2;
                do {
                    M2C_FIELD(phi_r28, f32 *, 0xD8) = (f32) (M2C_FIELD(phi_r28, f32 *, 0xD8) + lbl_80385B08);
                    switch (phi_r30) {              /* switch 3; irregular */
                    case 1:                         /* switch 3 */
                        temp_f1_2 = M2C_FIELD(temp_r3_2, f32 *, 0xC);
                        ((s32)0);
                        if (M2C_FIELD(phi_r28, f32 *, 0xD8) == temp_f1_2) {
                            M2C_FIELD(phi_r28, f32 *, 0xD8) = temp_f1_2;
                            temp_ret = fn_800317AC(M2C_FIELD(temp_r3_2, s32 *, 0x10), phi_r4, ((s32)0), ((s32)0));
                            M2C_FIELD(phi_r31, f32 *, 0x84) = temp_ret;
                            phi_r4 = (s32) (u32) (*( u64 *)(void *)&(temp_ret));
                        }
                        break;
                    case 2:                         /* switch 3 */
                        temp_f1_3 = M2C_FIELD(temp_r3_2, f32 *, 0x1C);
                        ((s32)0);
                        if (M2C_FIELD(phi_r28, f32 *, 0xD8) == temp_f1_3) {
                            M2C_FIELD(phi_r28, f32 *, 0xD8) = temp_f1_3;
                            temp_ret_2 = fn_80031934(M2C_FIELD(phi_r31, u32 *, 0x94), M2C_FIELD(temp_r3_2, u32 *, 0x18), M2C_FIELD(temp_r3_2, u32 *, 0x20), 0x100U);
                            M2C_FIELD(phi_r31, u32 *, 0x94) = temp_ret_2;
                            phi_r4 = (s32) (u32) (u64) temp_ret_2;
                        }
                        break;
                    case 3:                         /* switch 3 */
                        temp_f1_4 = M2C_FIELD(temp_r3_2, f32 *, 0x2C);
                        ((s32)0);
                        if (M2C_FIELD(phi_r28, f32 *, 0xD8) == temp_f1_4) {
                            M2C_FIELD(phi_r28, f32 *, 0xD8) = temp_f1_4;
                            temp_ret_3 = fn_80031934(M2C_FIELD(phi_r31, u32 *, 0x98), M2C_FIELD(temp_r3_2, u32 *, 0x28), M2C_FIELD(temp_r3_2, u32 *, 0x30), 0x100U);
                            M2C_FIELD(phi_r31, u32 *, 0x98) = temp_ret_3;
                            phi_r4 = (s32) (u32) (u64) temp_ret_3;
                        }
                        break;
                    case 4:                         /* switch 3 */
                        M2C_FIELD(phi_r31, u32 *, 0x94) = (u32) (s32) ((lbl_8038A73C * lbl_80385B08) + (f32) M2C_FIELD(phi_r31, u32 *, 0x94));
                        break;
                    }
                    temp_r30 = phi_r30 + 1;
                    phi_r28 += 4;
                    phi_r30 = temp_r30;
                    phi_r31 += 0xC0;
                } while (temp_r30 < 5);
            }
        }
        return fn_8008C92C((u32) (M2C_FIELD(arg0, u8 **, 0xC0) + 0x80), arg0 + 0x120, arg0 + 0x138, arg0 + 0x110, arg0, 6U, -1U, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    }
    return fn_8003CFD0((u32) &lbl_802B2900, arg0);
}
