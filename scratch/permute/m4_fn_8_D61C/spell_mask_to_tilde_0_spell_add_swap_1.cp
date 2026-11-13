#include "types.h"




#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_801F75F0(M2C_UNK, M2C_UNK, void *, void *, void *, void *, void *, void *, void *);

class CUnit {
public:
    virtual M2C_UNK v0(M2C_UNK);
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual s32 v5(void **);
    virtual void v6();
    virtual void v7();
    virtual u32 v8(void **);
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual M2C_UNK v20(M2C_UNK *, void **);
    virtual void v21();
    virtual f32 v22(void **);
};
typedef struct {
    void * f00;
    void * f04;
    u32 f08;
    u32 f0C;
} CObj;

s32 fn_8_2BB0(s32, M2C_UNK, s32);                   /* extern */
M2C_UNK fn_8_39790(M2C_UNK *, void *, void **);     /* extern */
f32 fn_8_39BB0(M2C_UNK *, M2C_UNK);                 /* extern */
s32 fn_8_39DA8(M2C_UNK *);                          /* extern */
f32 fn_8_50610(u32, s32);                           /* extern */
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern "C" M2C_UNK *lbl_8_bss_18;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
__declspec(section ".data") extern u8 lbl_8_bss_24[];
extern "C" M2C_UNK *lbl_8_bss_28;
extern "C" M2C_UNK *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

extern "C" s32 fn_8_D61C(u8 *arg0) {
    M2C_UNK sp18;
    M2C_UNK *sp14;
    void **sp10;
    void *spC;
    M2C_UNK sp8;
    M2C_UNK **temp_r4_2;
    M2C_UNK *temp_r0;
    M2C_UNK *temp_r3_3;
    M2C_UNK *temp_r4;
    M2C_UNK *temp_r4_3;
    f32 temp_ret;
    f32 temp_ret_2;
    f32 var_f1;
    s32 temp_r29;
    s32 var_r31;
    s32 var_r6;
    u32 temp_r30;
    u32 temp_r7;
    void **temp_r3_2;
    void *temp_r3;

    temp_r3 = M2C_FIELD(arg0, void **, 0x138);
    temp_r4 = M2C_FIELD(temp_r3, M2C_UNK **, 0xC);
    sp14 = temp_r4;
    sp10 = M2C_FIELD(temp_r3, void ***, 8);
    if (temp_r4 != NULL) {
        *temp_r4 += 1;
    }
    spC = M2C_FIELD(arg0, void **, 0x138);
    fn_8_39790((M2C_UNK *)(&sp8),arg0 + 0x134,(void **)(&spC));
    temp_r3_2 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x148), void ***, 8);
    temp_r30 = ((CUnit *)(temp_r3_2))->v8(temp_r3_2);
    var_r31 = -1;
    if (((CUnit *)(sp10))->v5(sp10) == 7) {
        ((CUnit *)(sp10))->v20(&sp18, sp10);
        temp_r29 = fn_8_2BB0(M2C_FIELD(arg0, s32 *, 4), 0, fn_8_39DA8((M2C_UNK *)(&sp18)));
        var_f1 = fn_8_39BB0((M2C_UNK *)(&sp18),-1);
        if ((temp_r29 != -1) && (temp_r30 != 0U)) {
            temp_ret = fn_8_50610(temp_r30, temp_r29);
            var_f1 = temp_ret;
            var_r31 = M2C_BITWISE(s32, temp_ret);
        }
    } else {
        temp_ret_2 = ((CUnit *)(sp10))->v22(sp10);
        var_f1 = temp_ret_2;
        var_r31 = M2C_BITWISE(s32, temp_ret_2) - 1;
    }
    if (sp14 != NULL) {
        temp_r0 = (int *) (*sp14 - 1);
        *sp14 = (int) (temp_r0);
        if (temp_r0 == NULL) {
            if (sp14 != NULL) {
                temp_r3_3 = sp14 - 0x10;
                if ((s32) temp_r3_3 & ~0xFFFFFFF0) {
                    fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if ((s32) ((CObj *)(temp_r3_3))->f0C != 0) {
                    fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if (((unsigned int) sp14 < (u32) lbl_8_bss_10) || ((unsigned int) sp14 >= (u32) (lbl_8_bss_14 + lbl_8_bss_10))) {
                    fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else {
                    temp_r4_2 = (int **) (((CObj *)(temp_r3_3))->f04);
                    if (temp_r4_2 != NULL) {
                        *temp_r4_2 = (int *) (((CObj *)(temp_r3_3))->f00);
                    }
                    temp_r4_3 = (int *) (((CObj *)(temp_r3_3))->f00);
                    if (temp_r4_3 != NULL) {
                        M2C_FIELD(temp_r4_3, M2C_UNK ***, 4) = (M2C_UNK **) ((CObj *)(temp_r3_3))->f04;
                    }
                    if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_3) {
                        lbl_8_bss_2C = (int *) (((CObj *)(temp_r3_3))->f00);
                    }
                    temp_r7 = ((CObj *)(temp_r3_3))->f08;
                    var_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7 >= (u32) lbl_8_bss_34) {
                        var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_3 + var_r6)) {
                        lbl_8_bss_18 = temp_r3_3;
                        lbl_8_bss_1C += var_r6;
                    } else if (temp_r7 >= (u32) lbl_8_bss_34) {
                        if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                            M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_3;
                        }
                        ((CObj *)(temp_r3_3))->f04 = (void *) 0;
                        ((CObj *)(temp_r3_3))->f00 = lbl_8_bss_28;
                        lbl_8_bss_28 = temp_r3_3;
                    } else {
                        ((CObj *)(temp_r3_3))->f00 = (int *) (M2C_FIELD(lbl_8_bss_24 + (temp_r7 * 4), M2C_UNK *, 0));
                        *((u8 *) (lbl_8_bss_24) + (((CObj *)(temp_r3_3))->f08 * 4)) = (unsigned char) (temp_r3_3);
                    }
                }
            }
            if (sp10 != NULL) {
                ((CUnit *)(sp10))->v0(1);
            }
        }
        sp14 = (int *) (NULL);
        sp10 = (void **) (NULL);
    }
    return var_r31;
}
