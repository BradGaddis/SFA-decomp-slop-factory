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

M2C_UNK fn_8_39BB0(M2C_UNK *, M2C_UNK);             /* extern */
s32 fn_8_39DA8(s32, s32);                           /* extern */
M2C_UNK fn_8_3B644(M2C_UNK *, f32, M2C_UNK *);      /* extern */
M2C_UNK fn_8_3B768(void *, M2C_UNK *, M2C_UNK, M2C_UNK *, M2C_UNK); /* extern */
M2C_UNK fn_8_3EE14(s32 *, s32, M2C_UNK, M2C_UNK *); /* extern */
M2C_UNK fn_8_40AD0(s32 *, M2C_UNK);                 /* extern */
u32 fn_8_41A4(void *, s32);                         /* extern */
void *fn_8_4AB4(M2C_UNK);                           /* extern */
M2C_UNK fn_8_7634(s32, void *);                     /* extern */
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
__declspec(section ".data") extern u32 lbl_8_bss_18;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
__declspec(section ".data") extern u8 lbl_8_bss_24[];
extern "C" void *lbl_8_bss_28;
extern "C" void *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_data_128C;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1334;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1900;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1D68;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1E2C;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

extern "C" void fn_8_31388(s32 arg0, void *arg1, void *arg3) {
extern "C" u8 sp38[];
    s32 sp34;
    s32 sp30;
    M2C_UNK sp24;
    M2C_UNK sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    M2C_UNK sp8;
    f32 temp_f1;
    s32 temp_r4;
    s32 var_r24;
    s32 var_r26;
    s32 var_r28;
    s32 var_r30;
    s32 var_r6;
    s8 var_r25;
    u32 temp_r3_3;
    u32 temp_r5;
    u32 temp_r7;
extern "C" u8 var_r27[];
    u8 *temp_r3_4;
    u8 temp_r0;
    u8 temp_r0_2;
    void **temp_r3;
    void **temp_r3_2;
    void **temp_r4_2;
    void **temp_r4_3;
    void *temp_r29;
    temp_r3_5 * void;
    void *temp_r3_6;
    u8 *temp_r3_7;
    void *temp_r4_4;

    var_r24 = 0;
    sp30 = 0;
    temp_r29 = (void *) (M2C_FIELD(arg1, s32 *, 0x38) + (M2C_FIELD(arg3, s32 *, 0xC) * 0x10));
    var_r28 = 0;
    var_r27 = 0U;
    sp34 = 0;
    sp38 = 0;
    temp_r4 = M2C_FIELD(arg1, s32 *, 0x30);
    if ((temp_r4 > 0) && ((u32) M2C_FIELD(temp_r29, u32 *, 4) != 0U)) {
        var_r26 = 0;
        var_r27 = (void *) fn_8_41A4(arg1, temp_r4 * 4);
        var_r30 = 0;
loop_13:
        if (var_r26 < (s32) M2C_FIELD(arg1, s32 *, 0x30)) {
            temp_r0 = *(M2C_FIELD(temp_r29, u32 *, 4) + var_r26);
            switch ((s8) temp_r0) {                 /* switch 1; irregular */
            case 0x49:                              /* switch 1 */
                temp_r3 = *(M2C_FIELD(arg1, s32 *, 0x34) + var_r30);
                M2C_FIELD(var_r27 + var_r24, M2C_UNK *, 0) = M2C_FIELD(*temp_r3, s32 (**)(void **), 0x60)(temp_r3);
                var_r28 += 1;
                var_r24 += 4;
block_12:
                var_r30 += 8;
                var_r26 += 1;
                goto loop_13;
            case 0x46:                              /* switch 1 */
                temp_r3_2 = *(M2C_FIELD(arg1, s32 *, 0x34) + var_r30);
                var_r28 += 1;
                sp10 = (f32) M2C_FIELD(*temp_r3_2, f64 (**)(void **), 0x64)(temp_r3_2);
                *((u8 *) (var_r27) + var_r24) = sp10;
                var_r24 += 4;
                goto block_12;
            case 0x53:                              /* switch 1 */
                temp_r4_2 = *(M2C_FIELD(arg1, s32 *, 0x34) + var_r30);
                M2C_FIELD(*temp_r4_2, M2C_UNK (**)(M2C_UNK *, void **), 0x58)(&sp24, temp_r4_2);
                fn_8_3EE14((s32 *)(&sp30),sp38 + (sp34 * (int) 0xC),1,(M2C_UNK *)(&sp24));
                fn_8_39BB0(&sp24, -1);
                *(var_r27 + var_r24) = (int) ((int) ((int) ((int) ((int) ((int) ((int) ((int) ((int) ((int) ((int) ((int) ((int) ((int) ((int) (fn_8_39DA8(sp38 + ((sp34 * 0xC) - 0xC), sp38))))))))))))))));
                var_r28 += 1;
                var_r24 += 4;
                goto block_12;
            }
        }
    }
    temp_f1 = (unsigned int) ((unsigned int) ((unsigned int) ((unsigned int) ((unsigned int) ((unsigned int) ((unsigned int) ((unsigned int) ((unsigned int) ((unsigned int) ((unsigned int) ((unsigned int) ((unsigned int) ((unsigned int) (M2C_FIELD(temp_r29, f32 (**)(s32, f32 *, s32, u32), 0xC)(M2C_FIELD(M2C_FIELD(arg1, void **, 0x28), s32 *, 4), &sp14, var_r28, var_r27)))))))))))))));
    if (var_r27 != 0U) {
        temp_r5 = var_r27 - 4;
        if (temp_r5 != 0U) {
            temp_r3_3 = temp_r5 - 0x10;
            if (temp_r3_3 & 0xF) {
                fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            } else if ((s32) ((CObj *)(temp_r3_3))->f0C != 0) {
                fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            } else if ((temp_r5 < (u32) lbl_8_bss_10) || (temp_r5 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            } else {
                temp_r4_3 = ((CObj *)(temp_r3_3))->f04;
                if (temp_r4_3 != NULL) {
                    *temp_r4_3 = ((CObj *)(temp_r3_3))->f00;
                }
                temp_r4_4 = ((CObj *)(temp_r3_3))->f00;
                if (temp_r4_4 != NULL) {
                    M2C_FIELD(temp_r4_4, void ***, 4) = (void **) ((CObj *)(temp_r3_3))->f04;
                }
                if ((void *) (u32) lbl_8_bss_2C == temp_r3_3) {
                    lbl_8_bss_2C = ((CObj *)(temp_r3_3))->f00;
                }
                temp_r7 = ((CObj *)(temp_r3_3))->f08;
                var_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
                if (temp_r7 >= (u32) lbl_8_bss_34) {
                    var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
                }
                if ((u32) lbl_8_bss_18 == (u32) (temp_r3_3 + var_r6)) {
                    lbl_8_bss_18 = temp_r3_3;
                    lbl_8_bss_1C += var_r6;
                } else if (temp_r7 >= (u32) lbl_8_bss_34) {
                    if ((void *) lbl_8_bss_28 != NULL) {
                        M2C_FIELD(lbl_8_bss_28, u32 *, 4) = temp_r3_3;
                    }
                    ((CObj *)(temp_r3_3))->f04 = (void *) 0;
                    ((CObj *)(temp_r3_3))->f00 = (void *) lbl_8_bss_28;
                    lbl_8_bss_28 = (void *) temp_r3_3;
                } else {
                    ((CObj *)(temp_r3_3))->f00 = (void *) M2C_FIELD(lbl_8_bss_24 + (temp_r7 * 4), M2C_UNK *, 0);
                    *(lbl_8_bss_24 + (((CObj *)(temp_r3_3))->f08 * 4)) = temp_r3_3;
                }
            }
        }
    }
    temp_r3_4 = M2C_FIELD(temp_r29, u8 **, 8);
    if (temp_r3_4 != NULL) {
        temp_r0_2 = *temp_r3_4;
        switch ((s8) temp_r0_2) {                   /* switch 2; irregular */
        case 0x49:                                  /* switch 2 */
            temp_r3_5 = fn_8_4AB4(0xC);
            if (temp_r3_5 != NULL) {
                M2C_FIELD(temp_r3_5, M2C_UNK **, 0) = &lbl_8_data_1334;
                M2C_FIELD(temp_r3_5, M2C_UNK **, 0) = &lbl_8_data_128C;
                M2C_FIELD(temp_r3_5, s32 *, 4) = 0;
                M2C_FIELD(temp_r3_5, M2C_UNK **, 0) = &lbl_8_data_1E2C;
                M2C_FIELD(temp_r3_5, f32 *, 8) = sp14;
            }
            fn_8_7634(arg0);
            fn_8_40AD0((s32 *)(&sp30),0);
            return;
        case 0x46:                                  /* switch 2 */
            spC = sp14;
            temp_r3_6 = fn_8_4AB4(0x10);
            if (temp_r3_6 != NULL) {
                M2C_FIELD(temp_r3_6, M2C_UNK **, 0) = &lbl_8_data_1334;
                M2C_FIELD(temp_r3_6, M2C_UNK **, 0) = &lbl_8_data_128C;
                M2C_FIELD(temp_r3_6, s32 *, 4) = 0;
                M2C_FIELD(temp_r3_6, M2C_UNK **, 0) = &lbl_8_data_1900;
                M2C_FIELD(temp_r3_6, f64 *, 8) = (f64) spC;
            }
            fn_8_7634(arg0);
            fn_8_40AD0((s32 *)(&sp30),0);
            return;
        case 0x53:                                  /* switch 2 */
            var_r25 = 0;
            temp_r3_7 = fn_8_4AB4(0x28);
            if (temp_r3_7 != NULL) {
                fn_8_3B644((M2C_UNK *)(&sp18),sp14,(M2C_UNK *)(&sp8));
                M2C_FIELD(temp_r3_7, M2C_UNK **, 0) = &lbl_8_data_1334;
                M2C_FIELD(temp_r3_7, M2C_UNK **, 0) = &lbl_8_data_128C;
                M2C_FIELD(temp_r3_7, s32 *, 4) = 0;
                var_r25 = 1;
                M2C_FIELD(temp_r3_7, M2C_UNK **, 0) = &lbl_8_data_1D68;
                M2C_FIELD(temp_r3_7, s8 *, 8) = 1;
                M2C_FIELD(temp_r3_7, s32 *, 0xC) = 0;
                M2C_FIELD(temp_r3_7, s32 *, 0x10) = -1;
                M2C_FIELD(temp_r3_7, s32 *, 0x14) = 0;
                M2C_FIELD(temp_r3_7, s32 *, 0x18) = 0;
                fn_8_3B768(temp_r3_7 + 0x1C,(M2C_UNK *)(&sp18),1,(M2C_UNK *)(&lbl_8_data_1D68),0);
            }
            fn_8_7634(arg0,(void *)(temp_r3_7));
            if (var_r25 != 0) {
                fn_8_39BB0(&sp18, -1);
            }
            fn_8_40AD0((s32 *)(&sp30),0);
            return;
        }
    } else {
        fn_8_7634(arg0, NULL);
        fn_8_40AD0((s32 *)(&sp30),0);
    }
}
