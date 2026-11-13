#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8003CE84(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8003CFD0(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80133E58(void *);
extern "C" M2C_UNK fn_80160030(M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_8029E220;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;

extern "C" u32 fn_8001B098(u32 arg0) {
    M2C_UNK *var_r5;
    s32 var_ctr;
    s32 var_r4;
    u32 *temp_r4;
    u32 temp_r31;
    u32 var_r3;
    void *__restrict temp_r3;
    void *__restrict temp_r3_2;

    var_r3 = arg0;
    *((s32 *) &temp_r31) = var_r3;
    if ((void *) M2C_FIELD(var_r3, void **, 0x38) != NULL) {
        if ((s32) M2C_FIELD(temp_r31, s32 *, 0x4C) == 2) {
            temp_r4 = M2C_FIELD(temp_r31, u32 **, 0x40);
            if ((u32) *temp_r4 == (u32) M2C_FIELD(temp_r31, u32 *, 0x44)) {
                fn_8003CE84((u32) &lbl_802B2900, (u32) temp_r4);
                fn_8003CFD0((u32) &lbl_802B2900, (M2C_UNK)((u32) M2C_FIELD(temp_r31, u32 **, 0x40)) );
            }
        }
        temp_r3_2 = M2C_FIELD(temp_r31, void **, 0x38);
        M2C_FIELD(temp_r3_2, M2C_UNK (**)(void *), 0x38)(temp_r3_2);
        fn_80133E58(M2C_FIELD(temp_r31, void **, 0x38));
        var_r3 = fn_80160030(M2C_FIELD(temp_r31, s32 *, 0x3C));
        if ((s32) M2C_FIELD(temp_r31, s32 *, 0x4C) != 1) {
            fn_80160030(M2C_FIELD(temp_r31, s32 *, 0x38));
            var_r5 = &lbl_8029E220;
            var_r3 = (u32) M2C_FIELD(temp_r31, s32 *, 0x38);
            var_r4 = 0;
            var_ctr = 0xA;
loop_6:
            if ((u32) M2C_FIELD(var_r5, u32 *, 4) == var_r3) {
                temp_r3 = (u8 *)&lbl_8029E220 + (var_r4 * 0x10);
                M2C_FIELD(temp_r3, s32 *, 4) = 0;
                return (u32) temp_r3;
            }
            var_r5 += 0x10;
            var_r4 += 1;
            var_ctr -= 1;
            if (var_ctr == 0) {
                /* Duplicate return node #9. Try simplifying control flow for better match */
                        }
            goto loop_6;
        }
        /* Duplicate return node #9. Try simplifying control flow for better match */
        }
}
