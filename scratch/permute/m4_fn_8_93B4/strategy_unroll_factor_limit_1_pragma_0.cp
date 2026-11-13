#pragma ppc_unroll_factor_limit 1
#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_801F75F0(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

typedef struct {
    void * f00;
    void * f04;
    u32 f08;
    u32 f0C;
} CObj;

M2C_UNK fn_8_4E9A8(void *, M2C_UNK);                /* extern */
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern "C" void *lbl_8_bss_18;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
__declspec(section ".data") extern u8 lbl_8_bss_24[];
extern "C" void *lbl_8_bss_28;
extern "C" void *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

extern "C" void fn_8_93B4(void *arg0, u8 *arg1) {
    f32 var_f1;
    s32 var_r6;
    u32 temp_r7;
    void **temp_r30;
    void **temp_r3;
    void **temp_r4_2;
    u8 *temp_r3_2;
    void *temp_r4;
    void *temp_r4_3;

    fn_8_4E9A8(arg1, 1);
    temp_r30 = M2C_FIELD(arg1, void ***, 0x10);
    var_f1 = M2C_FIELD(M2C_FIELD(arg1, void **, 8), f32 (**)(void *, M2C_UNK), 8)(arg1, -1);
    temp_r4 = M2C_FIELD(arg0, void **, 4);
    if ((M2C_FIELD(M2C_FIELD(temp_r4, void **, 0xC), s32 *, 0x28) & 1) && ((u32) M2C_FIELD(arg1, u32 *, 0x110) != 0U)) {
        temp_r3 = M2C_FIELD(temp_r4, void ***, 0xDC);
        var_f1 = M2C_FIELD(*temp_r3, f32 (**)(void **, void *), 0x1C)(temp_r3, arg1);
    }
    if (temp_r30 != NULL) {
        var_f1 = M2C_FIELD(*temp_r30, f32 (**)(void **, M2C_UNK), 8)(temp_r30, 1);
    }
    if (arg1 != NULL) {
        temp_r3_2 = arg1 - 0x10;
        if ((s32) temp_r3_2 & 0xF) {
            fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            return;
        }
        if ((s32) ((CObj *)(temp_r3_2))->f0C != 0) {
            fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            return;
        }
        if (((unsigned int) arg1 < (u32) (unsigned int) lbl_8_bss_10) || ((unsigned int) arg1 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
            fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            return;
        }
        temp_r4_2 = (void **) (((CObj *)(temp_r3_2))->f04);
        if (temp_r4_2 != NULL) {
            *temp_r4_2 = ((CObj *)(temp_r3_2))->f00;
        }
        temp_r4_3 = ((CObj *)(temp_r3_2))->f00;
        if (temp_r4_3 != NULL) {
            M2C_FIELD(temp_r4_3, void ***, 4) = (void **) ((CObj *)(temp_r3_2))->f04;
        }
        if ((void *) lbl_8_bss_2C == temp_r3_2) {
            lbl_8_bss_2C = ((CObj *)(temp_r3_2))->f00;
        }
        temp_r7 = ((CObj *)(temp_r3_2))->f08;
        var_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
        if (temp_r7 >= (u32) lbl_8_bss_34) {
            var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
        }
        if ((void *) lbl_8_bss_18 == (void *) (temp_r3_2 + var_r6)) {
            lbl_8_bss_18 = temp_r3_2;
            lbl_8_bss_1C += var_r6;
            return;
        }
        if (temp_r7 >= (u32) lbl_8_bss_34) {
            if ((void *) lbl_8_bss_28 != NULL) {
                M2C_FIELD(lbl_8_bss_28, void **, 4) = temp_r3_2;
            }
            ((CObj *)(temp_r3_2))->f04 = (void *) 0;
            ((CObj *)(temp_r3_2))->f00 = (void *) lbl_8_bss_28;
            lbl_8_bss_28 = temp_r3_2;
            return;
        }
        ((CObj *)(temp_r3_2))->f00 = (void *) M2C_FIELD(lbl_8_bss_24 + (temp_r7 * 4), M2C_UNK *, 0);
        M2C_FIELD(lbl_8_bss_24 + (M2C_FIELD(temp_r3_2, u32 *, 8) * 4), M2C_UNK *, 0) = (int) (temp_r3_2);
    }
}
