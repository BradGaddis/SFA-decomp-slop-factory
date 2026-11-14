#include "types.h"





#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

typedef struct {
    u8 pad_00[0x8];
    u32 __attribute__((aligned(16))) f08;
    u8 pad_0C[0x16];
    u16 f22;
    u8 pad_24[0xC];
    u32 f30;
} CObj;

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8017C340(M2C_UNK);
extern "C" M2C_UNK fn_8017C434(M2C_UNK);
extern "C" M2C_UNK fn_8017D7F8(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8017DD58(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8017E0C0(M2C_UNK, M2C_UNK, M2C_UNK);

extern "C" s32 lbl_80386AA0;
extern "C" void *lbl_80386AA4;

extern "C" u32 fn_8017B748(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    s32 spC;
    s32 sp8;
    u32 temp_r3;
    u32 temp_r3_2;
    void **temp_r3_4;
    u8 *temp_r23;
    u8 *temp_r29;
    void *temp_r3_3;
    u32 phi_r3;
    u32 phi_r3_2;
    void **phi_r3_3;
    u32 phi_r27;
    s32 phi_r3_4;
    s32 phi_r0;
    s32 phi_r29;
    void **phi_r3_5;
    u32 phi_r26;
    u32 phi_r25;

    u32 saved_reg_r25;
    u32 saved_reg_r26;
    u32 saved_reg_r27;
    phi_r3 = arg0;
    phi_r27 = saved_reg_r27;
    phi_r26 = saved_reg_r26;
    phi_r25 = saved_reg_r25;
    if (arg0 < 0x10000000U) {
        phi_r3 = arg0 + lbl_80386AA0;
    }
    temp_r29 = (unsigned char *) (lbl_80386AA4);
    if (phi_r3 >= -0x10U) {
        temp_r3 = fn_8017C434(M2C_FIELD(temp_r29, s32 *, 0x10) + 0x90);
        phi_r3_2 = temp_r3;
        phi_r3_3 = (void **) temp_r3;
    } else {
        temp_r3_2 = fn_8017C434(M2C_FIELD(temp_r29, s32 *, 8) + 0x90);
        phi_r3_2 = temp_r3_2;
        phi_r3_3 = (void **) temp_r3_2;
    }
    if (phi_r3_2 == 0) {
        phi_r3_3 = (void **) (temp_r29 + 0x14);
    }
    if (M2C_FIELD(*phi_r3_3, u32 (**)(), 0x24)() == 0U) {
        return 0U;
    }
    phi_r29 = -1;
    switch (arg3) {                                 /* switch 1 */
    case 1:                                         /* switch 1 */
        phi_r27 = 4U;
        break;
    case 2:                                         /* switch 1 */
        phi_r27 = 5U;
        break;
    case 3:                                         /* switch 1 */
        phi_r27 = 6U;
        break;
    case 4:                                         /* switch 1 */
        phi_r27 = 0xEU;
        break;
    case 5:                                         /* switch 1 */
        phi_r27 = 8U;
        break;
    case 6:                                         /* switch 1 */
        phi_r27 = 9U;
        break;
    case 7:                                         /* switch 1 */
        phi_r27 = 0xAU;
        break;
    case 10:                                        /* switch 1 */
        phi_r27 = 1U;
        break;
    case 11:                                        /* switch 1 */
        phi_r27 = 3U;
        break;
    case 12:                                        /* switch 1 */
        phi_r27 = 0xEU;
        phi_r29 = 1;
        break;
    }
    if (phi_r27 == 9) {
        phi_r0 = 0x200;
    } else if (phi_r27 == 8) {
        phi_r0 = 0x20;
    } else {
        phi_r0 = 0x8000 & ((s32) ~((phi_r27 - 0xA) | (0xA - phi_r27)) >> 0x1F);
    }
    switch (phi_r27) {                              /* switch 2 */
    case 3:                                         /* switch 2 */
    case 4:                                         /* switch 2 */
    case 5:                                         /* switch 2 */
        phi_r3_4 = (((u32) (arg1 + 3) >> 2U) * ((u32) (arg2 + 3) >> 2U)) << 5;
        break;
    case 6:                                         /* switch 2 */
        phi_r3_4 = (((u32) (arg1 + 3) >> 2U) * ((u32) (arg2 + 3) >> 2U)) << 6;
        break;
    case 14:                                        /* switch 2 */
        phi_r3_4 = (((u32) (arg1 + 7) >> 3U) * ((u32) (arg2 + 7) >> 3U)) << 5;
        break;
    case 0:                                         /* switch 2 */
    case 8:                                         /* switch 2 */
        phi_r3_4 = (((u32) (arg1 + 7) >> 3U) * ((u32) (arg2 + 7) >> 3U)) << 5;
        break;
    case 1:                                         /* switch 2 */
    case 2:                                         /* switch 2 */
    case 9:                                         /* switch 2 */
        phi_r3_4 = (((u32) (arg1 + 7) >> 3U) * ((u32) (arg2 + 3) >> 2U)) << 5;
        break;
    case 10:                                        /* switch 2 */
        phi_r3_4 = (((u32) (arg1 + 3) >> 2U) * ((u32) (arg2 + 3) >> 2U)) << 5;
        break;
    default:                                        /* switch 2 */
        phi_r3_4 = -1;
        break;
    }
    sp8 = phi_r3_4;
    spC = phi_r0;
    temp_r3_3 = (void *) (fn_8017D7F8((u32) lbl_80386AA4, phi_r3, phi_r27, -1U, arg1, arg2, 0U, 0U));
    ((CObj *)(temp_r3_3))->f08 = arg3;
    if ((u32) (phi_r29 + 0x10000) != 0xFFFF) {
        ((CObj *)(temp_r3_3))->f30 = phi_r29;
    }
    ((CObj *)(temp_r3_3))->f22 = (s16) ((arg3 >> 0x10U) & 1);
    if (((u32) (arg3 - 5) <= 1U) || (arg3 == 7)) {
        temp_r23 = (unsigned char *) (lbl_80386AA4);
        temp_r3_4 = (void **) (fn_8017C340(M2C_FIELD(temp_r23, s32 *, 0xC) + 0x70));
        phi_r3_5 = temp_r3_4;
        if (temp_r3_4 == NULL) {
            phi_r3_5 = (void **) (temp_r23 + 0x4C);
        }
        if (M2C_FIELD(*phi_r3_5, u32 (**)(), 0x24)() == 0U) {
            return 0U;
        }
        switch ((s32) arg3) {                       /* switch 3; irregular */
        case 5:                                     /* switch 3 */
            phi_r25 = 0x10U;
            break;
        case 6:                                     /* switch 3 */
            phi_r25 = 0x100U;
            break;
        case 7:                                     /* switch 3 */
            phi_r25 = 0x4000U;
            break;
        }
        switch ((s32) arg4) {                       /* switch 4; irregular */
        case 1:                                     /* switch 4 */
            phi_r26 = 1U;
            break;
        case 2:                                     /* switch 4 */
            phi_r26 = 2U;
            break;
        case 11:                                    /* switch 4 */
            phi_r26 = 0U;
            break;
        }
        fn_8017DD58((u32) lbl_80386AA4, phi_r3, phi_r26, phi_r25, 1U, phi_r25 * 2);
        fn_8017E0C0((u32) lbl_80386AA4, phi_r3, phi_r3);
        goto block_62;
    }
block_62:
    return 1U;
}
