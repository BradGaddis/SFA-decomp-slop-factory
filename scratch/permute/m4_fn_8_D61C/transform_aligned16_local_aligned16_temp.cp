#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_801F75F0(M2C_UNK, M2C_UNK);

extern "C" s32 fn_8_2BB0(M2C_UNK, M2C_UNK, M2C_UNK);                   /* extern */
extern "C" M2C_UNK fn_8_39790(void *, void *, void *);     /* extern */
extern "C" f32 fn_8_39BB0(void *, M2C_UNK);                 /* extern */
extern "C" s32 fn_8_39DA8(void *);                          /* extern */
extern "C" f32 fn_8_50610(M2C_UNK, M2C_UNK);                           /* extern */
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

extern "C" s32 fn_8_D61C(u8 *arg0) {
    M2C_UNK sp18;
    s32 *sp14;
    void **sp10;
    void *spC;
    M2C_UNK sp8;
    f32 temp_ret;
    f32 __attribute__((aligned(16))) temp_ret_2;
    s32 *temp_r4;
    s32 temp_r0;
    s32 temp_r29;
    u32 temp_r30;
    u32 temp_r7;
    void **temp_r3_2;
    void **temp_r4_2;
    void *temp_r3;
    u8 *temp_r3_3;
    void *temp_r4_3;
    f32 phi_f1;
    s32 phi_r6;
    s32 phi_r31;

    temp_r3 = M2C_FIELD(arg0, void **, 0x138);
    temp_r4 = M2C_FIELD(temp_r3, s32 **, 0xC);
    sp14 = temp_r4;
    sp10 = M2C_FIELD(temp_r3, void ***, 8);
    if (temp_r4 != NULL) {
        *temp_r4 += 1;
    }
    spC = M2C_FIELD(arg0, void **, 0x138);
    fn_8_39790(&sp8, (void *)(M2C_UNK)(arg0 + 0x134) , &spC);
    temp_r3_2 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x148), void ***, 8);
    temp_r30 = M2C_FIELD(*temp_r3_2, u32 (**)(void **), 0x28)(temp_r3_2);
    phi_r31 = -1;
    if (M2C_FIELD(*sp10, s32 (**)(void **), 0x1C)(sp10) == 7) {
        M2C_FIELD(*sp10, M2C_UNK (**)(M2C_UNK *, void **), 0x58)(&sp18, sp10);
        temp_r29 = fn_8_2BB0(M2C_FIELD(arg0, s32 *, 4), 0, fn_8_39DA8(&sp18));
        phi_f1 = fn_8_39BB0(&sp18, -1);
        if ((temp_r29 != -1) && (temp_r30 != 0U)) {
            temp_ret = fn_8_50610(temp_r30, temp_r29);
            phi_f1 = temp_ret;
            phi_r31 = (*( s32 *)(void *)&(temp_ret));
        }
    } else {
        temp_ret_2 = M2C_FIELD(*sp10, f32 (**)(void **), 0x60)(sp10);
        phi_f1 = temp_ret_2;
        phi_r31 = (*( s32 *)(void *)&(temp_ret_2)) - 1;
    }
    if (sp14 != NULL) {
        temp_r0 = *sp14 - 1;
        *sp14 = temp_r0;
        if (temp_r0 == 0) {
            if (sp14 != NULL) {
                temp_r3_3 = (unsigned char *) (sp14 - 0x10);
                if ((s32) temp_r3_3 & 0xF) {
                    fn_801F75F0((u32) &lbl_8_rodata_304, phi_f1);
                } else if ((s32) M2C_FIELD(temp_r3_3, s32 *, 0xC) != 0) {
                    fn_801F75F0((u32) &lbl_8_rodata_330, phi_f1);
                } else if (((unsigned int) (u32) sp14 < (u32) lbl_8_bss_10) || ((unsigned int) (u32) sp14 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    fn_801F75F0((u32) &lbl_8_rodata_364, phi_f1);
                } else {
                    temp_r4_2 = M2C_FIELD(temp_r3_3, void ***, 4);
                    if (temp_r4_2 != NULL) {
                        *temp_r4_2 = M2C_FIELD(temp_r3_3, void **, 0);
                    }
                    temp_r4_3 = M2C_FIELD(temp_r3_3, void **, 0);
                    if (temp_r4_3 != NULL) {
                        M2C_FIELD(temp_r4_3, void ***, 4) = (void **) M2C_FIELD(temp_r3_3, void ***, 4);
                    }
                    if ((void *) lbl_8_bss_2C == temp_r3_3) {
                        lbl_8_bss_2C = M2C_FIELD(temp_r3_3, void **, 0);
                    }
                    temp_r7 = M2C_FIELD(temp_r3_3, u32 *, 8);
                    phi_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7 >= (u32) lbl_8_bss_34) {
                        phi_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((void *) lbl_8_bss_18 == (void *) (temp_r3_3 + phi_r6)) {
                        lbl_8_bss_18 = temp_r3_3;
                        lbl_8_bss_1C += phi_r6;
                    } else if (temp_r7 >= (u32) lbl_8_bss_34) {
                        if ((void *) lbl_8_bss_28 != NULL) {
                            M2C_FIELD(lbl_8_bss_28, void **, 4) = temp_r3_3;
                        }
                        M2C_FIELD(temp_r3_3, void ***, 4) = (void **) (NULL);
                        M2C_FIELD(temp_r3_3, void **, 0) = (void *) lbl_8_bss_28;
                        lbl_8_bss_28 = temp_r3_3;
                    } else {
                        M2C_FIELD(temp_r3_3, void **, 0) = (void *) M2C_FIELD(lbl_8_bss_24 + (temp_r7 * 4), M2C_UNK *, 0);
                        *(lbl_8_bss_24 + (M2C_FIELD((u32) temp_r3_3, u32 *, 8) * 4)) = (unsigned char) (temp_r3_3);
                    }
                }
            }
            if (sp10 != NULL) {
                M2C_FIELD(*sp10, M2C_UNK (**)(M2C_UNK), 8)(1);
            }
        }
        sp14 = (s32 *) 0;
        sp10 = (void **) 0;
    }
    return phi_r31;
}
