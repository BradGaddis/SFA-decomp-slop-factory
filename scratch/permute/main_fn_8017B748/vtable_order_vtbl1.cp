#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8017C340(M2C_UNK);
extern "C" M2C_UNK fn_8017C434(M2C_UNK);
extern "C" M2C_UNK fn_8017D7F8(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8017DD58(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8017E0C0(M2C_UNK, M2C_UNK, M2C_UNK);

class CUnit {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual u32 v7();
    virtual void v6();
};
typedef struct {
    u8 pad_00[0x8];
    u32 f08;
    u8 pad_0C[0x16];
    u16 f22;
    u8 pad_24[0xC];
    u32 f30;
} CObj;

extern "C" s32 lbl_80386AA0;
extern "C" void *lbl_80386AA4;

extern "C" u32 fn_8017B748(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    s32 spC;
    s32 sp8;
    s32 var_r0;
    s32 var_r29;
    s32 var_r3_3;
    s32 var_r3_4;
    u32 var_r25;
    u32 var_r26;
    u32 var_r27;
    u32 var_r3;
    u32 var_r3_2;
    u8 *temp_r23;
    u8 *temp_r29;
    void *temp_r3;

    u32 saved_reg_r27;
    u32 saved_reg_r26;
    u32 saved_reg_r25;
    var_r25 = saved_reg_r25;
    var_r26 = saved_reg_r26;
    var_r27 = saved_reg_r27;
    var_r3 = arg0;
    if (var_r3 < 0x10000000U) {
        var_r3 += lbl_80386AA0;
    }
    temp_r29 = (unsigned char *) (lbl_80386AA4);
    if (var_r3 >= -0x10U) {
        var_r3_2 = fn_8017C434(M2C_FIELD(temp_r29, s32 *, 0x10) + 0x90);
    } else {
        var_r3_2 = fn_8017C434(M2C_FIELD(temp_r29, s32 *, 8) + 0x90);
    }
    if (var_r3_2 == 0) {
        var_r3_2 = (u32) (temp_r29 + 0x14);
    }
    if (((CUnit *)(var_r3_2))->v7() == 0U) {
        return 0U;
    }
    var_r29 = -1;
    switch (arg3) {                                 /* switch 1 */
    case 1:                                         /* switch 1 */
        var_r27 = 4;
        break;
    case 2:                                         /* switch 1 */
        var_r27 = 5;
        break;
    case 3:                                         /* switch 1 */
        var_r27 = 6;
        break;
    case 4:                                         /* switch 1 */
        var_r27 = 0xE;
        break;
    case 5:                                         /* switch 1 */
        var_r27 = 8;
        break;
    case 6:                                         /* switch 1 */
        var_r27 = 9;
        break;
    case 7:                                         /* switch 1 */
        var_r27 = 0xA;
        break;
    case 10:                                        /* switch 1 */
        var_r27 = 1;
        break;
    case 11:                                        /* switch 1 */
        var_r27 = 3;
        break;
    case 12:                                        /* switch 1 */
        var_r27 = 0xE;
        var_r29 = 1;
        break;
    }
    if (var_r27 == 9) {
        var_r0 = 0x200;
    } else if (var_r27 == 8) {
        var_r0 = 0x20;
    } else {
        var_r0 = 0x8000 & ((s32) ~((var_r27 - 0xA) | (0xA - var_r27)) >> 0x1F);
    }
    switch (var_r27) {                              /* switch 2 */
    case 3:                                         /* switch 2 */
    case 4:                                         /* switch 2 */
    case 5:                                         /* switch 2 */
        var_r3_3 = (((u32) (arg1 + 3) >> 2U) * ((u32) (arg2 + 3) >> 2U)) << 5;
        break;
    case 6:                                         /* switch 2 */
        var_r3_3 = (((u32) (arg1 + 3) >> 2U) * ((u32) (arg2 + 3) >> 2U)) << 6;
        break;
    case 14:                                        /* switch 2 */
        var_r3_3 = (((u32) (arg1 + 7) >> 3U) * ((u32) (arg2 + 7) >> 3U)) << 5;
        break;
    case 0:                                         /* switch 2 */
    case 8:                                         /* switch 2 */
        var_r3_3 = (((u32) (arg1 + 7) >> 3U) * ((u32) (arg2 + 7) >> 3U)) << 5;
        break;
    case 1:                                         /* switch 2 */
    case 2:                                         /* switch 2 */
    case 9:                                         /* switch 2 */
        var_r3_3 = (((u32) (arg1 + 7) >> 3U) * ((u32) (arg2 + 3) >> 2U)) << 5;
        break;
    case 10:                                        /* switch 2 */
        var_r3_3 = (((u32) (arg1 + 3) >> 2U) * ((u32) (arg2 + 3) >> 2U)) << 5;
        break;
    default:                                        /* switch 2 */
        var_r3_3 = -1;
        break;
    }
    sp8 = var_r3_3;
    spC = var_r0;
    temp_r3 = (void *) (fn_8017D7F8((u32) lbl_80386AA4, var_r3, var_r27, -1U, arg1, arg2, 0U, 0U));
    ((CObj *)(temp_r3))->f08 = arg3;
    if ((u32) (var_r29 + 0x10000) != -1U) {
        ((CObj *)(temp_r3))->f30 = var_r29;
    }
    ((CObj *)(temp_r3))->f22 = (s16) ((arg3 >> 0x10U) & 1);
    if (((u32) (arg3 - 5) <= 1U) || (arg3 == 7)) {
        temp_r23 = (unsigned char *) (lbl_80386AA4);
        var_r3_4 = fn_8017C340(M2C_FIELD(temp_r23, s32 *, 0xC) + 0x70);
        if ((u32) var_r3_4 == 0U) {
            var_r3_4 = (s32) (temp_r23 + 0x4C);
        }
        if (((CUnit *)(var_r3_4))->v7() == 0U) {
            return 0U;
        }
        switch ((s32) arg3) {                       /* switch 3; irregular */
        case 5:                                     /* switch 3 */
            var_r25 = 0x10;
            break;
        case 6:                                     /* switch 3 */
            var_r25 = 0x100;
            break;
        case 7:                                     /* switch 3 */
            var_r25 = 0x4000;
            break;
        }
        switch ((s32) arg4) {                       /* switch 4; irregular */
        case 1:                                     /* switch 4 */
            var_r26 = 1;
            break;
        case 2:                                     /* switch 4 */
            var_r26 = 2;
            break;
        case 11:                                    /* switch 4 */
            var_r26 = 0;
            break;
        }
        fn_8017DD58((u32) lbl_80386AA4, var_r3, var_r26, var_r25, 1U, var_r25 * 2);
        fn_8017E0C0((u32) lbl_80386AA4, var_r3, var_r3);
        goto block_62;
    }
block_62:
    return 1U;
}
