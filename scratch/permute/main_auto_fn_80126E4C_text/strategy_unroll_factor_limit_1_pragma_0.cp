#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

typedef struct {
    u32 f00;
    u32 f04;
    u8  pad_08[0x10];
} Entry18;
extern "C" M2C_UNK fn_8001A884(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80057E34(void *);
extern "C" M2C_UNK fn_800C53EC(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800C54D8();
extern "C" M2C_UNK fn_8015FFD4(M2C_UNK);
extern "C" M2C_UNK fn_80160030(M2C_UNK);

extern "C" u8 lbl_80386148;
extern "C" u8 *lbl_80386450;

extern "C" M2C_UNK fn_80127158();
extern "C" void fn_80126E4C(u32 arg0) {
    void *temp_r30;
    s32 var_r29;
    s32 var_r28;
    s32 temp_cr0_eq;
    s32 temp_r28;
    s32 var_ctr;
    s32 var_r3_2;
    s32 var_r3_3;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r3_5;
    u32 temp_r3_6;
    u32 var_r3;

    if (lbl_80386450 != NULL) {
    if (lbl_80386450 != NULL) {
        temp_r3 = M2C_FIELD(lbl_80386450, u32 *, 0x24C);
        if (temp_r3 != 0U) {
            fn_80160030((s32) temp_r3);
        }
        temp_r3_2 = M2C_FIELD(lbl_80386450, u32 *, 0x248);
        if (temp_r3_2 != 0U) {
            fn_80160030((s32) temp_r3_2);
        }
        temp_r3_3 = M2C_FIELD(lbl_80386450, u32 *, 0x240);
        if (temp_r3_3 != 0) {
            fn_80160030((s32) temp_r3_3);
        }
        var_r29 = 0;
        var_r28 = 0;
        do {
            temp_r30 = lbl_80386450 + var_r28;
            temp_r3_4 = M2C_FIELD(temp_r30, u32 *, 4);
            if (temp_r3_4 != 0U) {
                fn_80160030((s32) temp_r3_4);
            }
            temp_r3_5 = M2C_FIELD(temp_r30, u32 *, 8);
            if (temp_r3_5 != 0U) {
                fn_80160030((s32) temp_r3_5);
            }
            var_r29 += 1;
            var_r28 += 0x18;
        } while (var_r29 < 8);
        fn_80160030((s32) lbl_80386450);
        lbl_80386450 = (unsigned char *) (NULL);
    }
    }
    var_r3 = fn_8015FFD4(0x820);
    lbl_80386450 = (unsigned char *) ((void *) var_r3);
    if (var_r3 != 0) {
        for (var_ctr = 0x34; var_ctr != 0; var_ctr--) {
            M2C_FIELD(var_r3, s32 *, 0) = 0;
            M2C_FIELD(var_r3, s32 *, 4) = 0;
            M2C_FIELD(var_r3, s32 *, 8) = 0;
            M2C_FIELD(var_r3, s32 *, 0xC) = 0;
            M2C_FIELD(var_r3, s32 *, 0x10) = 0;
            M2C_FIELD(var_r3, s32 *, 0x14) = 0;
            M2C_FIELD(var_r3, s32 *, 0x18) = 0;
            M2C_FIELD(var_r3, s32 *, 0x1C) = 0;
            M2C_FIELD(var_r3, s32 *, 0x20) = 0;
            M2C_FIELD(var_r3, s32 *, 0x24) = 0;
            var_r3 += 0x28;
        }
        M2C_FIELD(lbl_80386450, s32 *, 0) = -1;
        M2C_FIELD(lbl_80386450, s32 *, 0x18) = -1;
        M2C_FIELD(lbl_80386450, s32 *, 0x30) = -1;
        M2C_FIELD(lbl_80386450, s32 *, 0x48) = -1;
        M2C_FIELD(lbl_80386450, s32 *, 0x60) = -1;
        M2C_FIELD(lbl_80386450, s32 *, 0x78) = -1;
        M2C_FIELD(lbl_80386450, s32 *, 0x90) = -1;
        M2C_FIELD(lbl_80386450, s32 *, 0xA8) = -1;
        if ((s8) lbl_80386148 != 0) {
            var_r3_2 = fn_800C54D8();
        } else {
            var_r3_2 = fn_80057E34( (void *)(M2C_UNK)(NULL) );
        }
        temp_r28 = (var_r3_2 + 0x1F) & 0xFFFFFFE0;
        if ((temp_r28 != 0) && (temp_r3_6 = fn_8015FFD4(temp_r28), ((temp_r3_6 == 0) == 0))) {
            if ((s8) lbl_80386148 != 0) {
                var_r3_3 = fn_800C53EC((s32) temp_r3_6, (s32) fn_80127158);
            } else {
                var_r3_3 = fn_8001A884((s32) temp_r3_6, 0, temp_r28, (s32) fn_80127158);
            }
            if (var_r3_3 >= 0) {
                if ((s32) arg0 == 0) {
                    M2C_FIELD(lbl_80386450, u32 *, 0x240) = temp_r3_6;
                    M2C_FIELD(lbl_80386450, s32 *, 0xC0) = 0;
                    return;
                }
                { u8 *p = lbl_80386450; p += M2C_FIELD(lbl_80386450, s32 *, 0xC0) * 0x18; M2C_FIELD(p, u32 *, 4) = temp_r3_6; }
                M2C_FIELD(lbl_80386450, s32 *, 0xC0) = (s32) (M2C_FIELD(lbl_80386450, s32 *, 0xC0) + 1);
            }
        }
    }
}
