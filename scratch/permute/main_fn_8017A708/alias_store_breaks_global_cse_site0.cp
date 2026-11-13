#include "types.h"




#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8017C434(M2C_UNK);
extern "C" M2C_UNK fn_8017D7F8(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

class CUnit {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual u32 v7();
};
typedef struct {
    u8 pad_00[0x8];
    u32 f08;
    u8 pad_0C[0x16];
    u16 f22;
    u8 pad_24[0xC];
    u32 f30;
} CObj;

extern "C" void *lbl_80386AA4;

extern "C" u32 fn_8017A708(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    s32 spC;
    s32 sp8;
    s32 var_r0;
    s32 var_r3_2;
    u32 temp_r0;
    u32 var_r29;
    u32 var_r30;
    u32 var_r3;
    u8 *temp_r25;
    void *temp_r3;

    u32 saved_reg_r30;
    *((s32 *) &var_r30) = saved_reg_r30;
    var_r29 = -1U;
    temp_r25 = (unsigned char *) (lbl_80386AA4);
    if (arg0 >= -0x10U) {
        var_r3 = fn_8017C434(M2C_FIELD(temp_r25, s32 *, 0x10) + 0x90);
    } else {
        var_r3 = fn_8017C434(M2C_FIELD(temp_r25, s32 *, 8) + 0x90);
    }
    if (var_r3 == 0) {
        var_r3 = (u32) (temp_r25 + 0x14);
    }
    if (((CUnit *)(var_r3))->v7() == 0U) {
        return 0U;
    }
    if (arg1 >= 0x10000000U) {
        var_r30 = arg1 + 0xF0000000;
    } else {
        temp_r0 = arg1 & 0xFFFEFFFF;
        switch (temp_r0) {                          /* switch 1 */
        case 1:                                     /* switch 1 */
            var_r30 = 4;
            break;
        case 2:                                     /* switch 1 */
            var_r30 = 5;
            break;
        case 3:                                     /* switch 1 */
            var_r30 = 6;
            break;
        case 4:                                     /* switch 1 */
            var_r30 = 0xE;
            break;
        case 5:                                     /* switch 1 */
            var_r30 = 8;
            break;
        case 6:                                     /* switch 1 */
            var_r30 = 9;
            break;
        case 7:                                     /* switch 1 */
            var_r30 = 0xA;
            break;
        case 10:                                    /* switch 1 */
            var_r30 = 1;
            break;
        case 11:                                    /* switch 1 */
            var_r30 = 3;
            break;
        case 12:                                    /* switch 1 */
            var_r30 = 0xE;
            var_r29 = 1;
            break;
        }
    }
    if (var_r30 == 9) {
        var_r0 = 0x200;
    } else if (var_r30 == 8) {
        var_r0 = 0x20;
    } else {
        var_r0 = 0x8000 & ((s32) ~((var_r30 - 0xA) | (0xA - var_r30)) >> 0x1F);
    }
    switch (var_r30) {                              /* switch 2 */
    case 3:                                         /* switch 2 */
    case 4:                                         /* switch 2 */
    case 5:                                         /* switch 2 */
        var_r3_2 = (((u32) (arg2 + 3) >> 2U) * ((u32) (arg3 + 3) >> 2U)) << 5;
        break;
    case 6:                                         /* switch 2 */
        var_r3_2 = (((u32) (arg2 + 3) >> 2U) * ((u32) (arg3 + 3) >> 2U)) << 6;
        break;
    case 14:                                        /* switch 2 */
        var_r3_2 = (((u32) (arg2 + 7) >> 3U) * ((u32) (arg3 + 7) >> 3U)) << 5;
        break;
    case 0:                                         /* switch 2 */
    case 8:                                         /* switch 2 */
        var_r3_2 = (((u32) (arg2 + 7) >> 3U) * ((u32) (arg3 + 7) >> 3U)) << 5;
        break;
    case 1:                                         /* switch 2 */
    case 2:                                         /* switch 2 */
    case 9:                                         /* switch 2 */
        var_r3_2 = (((u32) (arg2 + 7) >> 3U) * ((u32) (arg3 + 3) >> 2U)) << 5;
        break;
    case 10:                                        /* switch 2 */
        var_r3_2 = (((u32) (arg2 + 3) >> 2U) * ((u32) (arg3 + 3) >> 2U)) << 5;
        break;
    default:                                        /* switch 2 */
        var_r3_2 = -1;
        break;
    }
    *((s32 *) &sp8) = var_r3_2;
    *((s32 *) &spC) = var_r0;
    temp_r3 = (void *) (fn_8017D7F8((u32) lbl_80386AA4, arg0, var_r30, var_r29, arg2, arg3, 0U, 0U));
    ((CObj *)(temp_r3))->f08 = arg1;
    if ((u32) (var_r29 + 0x10000) != 0xFFFF) {
        ((CObj *)(temp_r3))->f30 = var_r29;
    }
    ((CObj *)(temp_r3))->f22 = (s16) ((arg1 >> 0x10U) & 1);
    return 1U;
}
