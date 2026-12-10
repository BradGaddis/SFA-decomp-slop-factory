#include "types.h"

extern void fn_801F75F0(u32, ...);

extern u8 *fn_801EF850(u32, u32, u32, u32, u32);

extern u8 fn_8_28ACC(); /* extern */
u8 *fn_8_2B64(s32, u8, s32);              /* extern */
extern s32 fn_8_2BB0();             /* extern */
extern f32 fn_8_3B7DC();               /* extern */
void *fn_8_47CCC(void *, void **);                  /* extern */
extern s32 fn_8_49698();                    /* extern */
extern f32 fn_8_4A1C4();                 /* extern */
extern s32 fn_8_4AB4();                             /* extern */
extern u8 *fn_8_4DA48(); /* extern */
extern u8 fn_8_4E02C();                               /* extern */
void *fn_8_4E060(s32, s32);                         /* extern */
extern u8 fn_8_7634();                   /* extern */
extern u32 lbl_8_bss_10[];
extern s32 lbl_8_bss_14;
extern u32 lbl_8_bss_18[];
extern u32 lbl_8_bss_1C[];
extern u8 *lbl_8_bss_24[];
extern void *lbl_8_bss_28[];
extern void *lbl_8_bss_2C;
extern u32 lbl_8_bss_30[];
extern u32 lbl_8_bss_34;
__declspec(section ".data") extern u8 lbl_8_data_A40[];
__declspec(section ".data") extern u8 lbl_8_rodata_304;
__declspec(section ".data") extern u8 lbl_8_rodata_330;
__declspec(section ".data") extern u8 lbl_8_rodata_364;
__declspec(section ".data") extern u8 lbl_8_rodata_AB1;

void fn_8_48750(u8 *arg0, u32 arg1, void *arg2, void *arg3, s32 arg4, u32 *arg5) {
    struct {
    s32 sp8;
    void * spC;
    void * sp10;
    s32 sp14;
    void ** sp18;
    u8 * sp1C;
    void ** sp20;
    u8 * sp24;
    void ** sp28;
    u8 * sp2C;
    void ** sp30;
    u8 * sp34;
    s32 sp38;
    s32 sp3C;
    s32 sp40;
    s32 sp44;
    s32 sp48;
    s32 sp4C;
    s32 sp50;
    s32 sp54;
    void ** sp58;
    u8 * sp5C;
    } frame;



    u8 **temp_r4_10;
    u8 **temp_r4_12;
    u8 **temp_r4_14;
    u8 **temp_r4_2;
    u8 **temp_r4_5;
    u8 **temp_r4_8;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r0_6;
    s32 temp_r0_7;
    u8 *temp_r3_10;
    u8 *temp_r3_3;
    u8 *temp_r3_5;
    u8 *temp_r3_7;
    u8 *temp_r3_8;
    u8 *temp_r3_9;
    u8 *temp_r4;
    u8 *temp_r4_11;
    u8 *temp_r4_13;
    u8 *temp_r4_15;
    u8 *temp_r4_3;
    u8 *temp_r4_4;
    u8 *temp_r4_6;
    u8 *temp_r4_7;
    u8 *temp_r4_9;
    u8 *temp_r5;
    u8 *var_r5;
    u8 var_r5_2;
    u8 var_r6_6;
    f32 temp_f1;
    f32 var_f1;
    f32 var_f1_2;
    s32 temp_r0;
    s32 temp_r24;
    s32 temp_r3;
    s32 temp_r6;
    s32 temp_r7_2;
    s32 temp_r7_7;
    s32 temp_r8;
    u8 *temp_ret_2;
    s32 var_r29;
    s32 var_r4;
    s32 var_r6;
    s32 var_r6_2;
    s32 var_r6_3;
    s32 var_r6_4;
    s32 var_r6_5;
    s32 var_r6_7;
    u8 *temp_r3_2;
    u32 temp_r5_2;
    u32 temp_r6_2;
    u32 temp_r7;
    u32 temp_r7_3;
    u32 temp_r7_4;
    u32 temp_r7_5;
    u32 temp_r7_6;
    u32 temp_r7_8;
    u32 var_r3;
    void **temp_r3_6;
    u8 *temp_r3_4;
    void *temp_ret;
    void *var_r3_2;
    void *var_r3_3;
    void *var_r4_2;
    u8 *var_r7;

    f32 __m2c_bw1;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    f32 __m2c_bw4;
    f32 __m2c_bw5;
    f32 __m2c_bw6;
    f32 __m2c_bw7;
    f32 __m2c_bw8;
    f32 __m2c_bw9;
    u8 *base_A40 = lbl_8_data_A40;
    var_r29 = arg4;
    if (var_r29 < 0x4000) {
        goto block_2;
    }
    var_r29 -= 0x4000;
block_2:
    temp_r0 = M2C_FIELD(arg2, s32 *, 4);
    if (temp_r0 != -1) {
        goto block_5;
    }
    var_r5 = M2C_FIELD(M2C_FIELD(arg2, void **, 0xC), u8 **, 8);
    if (var_r5 != NULL) {
        goto block_6;
    }
    var_r5 = &lbl_8_rodata_AB1;
    goto block_6;
block_5:
    var_r5 = fn_8_2B64(M2C_FIELD(M2C_FIELD(arg2, void **, 0), s32 *, 4), 7, temp_r0);
block_6:
    temp_r3 = fn_8_2BB0(M2C_FIELD(arg0, s32 *, 4), 4, var_r5);
    if (temp_r3 == -1) {
        goto block_209;
    }
    temp_r3_2 = fn_801EF850(arg1, 0U, (u32) (base_A40 + 0x964), (u32) (base_A40 + 0x5B0), 0U);
    if (temp_r3_2 == 0) {
        goto block_209;
    }
    temp_r24 = M2C_FIELD(M2C_FIELD(temp_r3_2, void **, 0), s32 (**)(), 0x28)();
    if ((u32) var_r29 >= (u32) M2C_FIELD(temp_r3_2, u32 *, 0x24)) {
        goto block_10;
    }
    var_r3 = M2C_FIELD(temp_r3_2, s32 **, 0x28)[var_r29];
    goto block_11;
block_10:
    var_r3 = 0U;
block_11:
    if (var_r3 == 0U) {
        goto block_13;
    }
    fn_8_4E02C();
block_13:
    frame.spC = fn_8_4E060(temp_r24, temp_r3);
    var_r4 = fn_8_4AB4(0x3C);
    if (var_r4 == 0) {
        goto block_15;
    }
    var_r4 = fn_8_49698(frame.spC, 1);
block_15:
    fn_8_7634(&frame.sp30, var_r4);
    M2C_FIELD(frame.spC, void ***, 0x110) = frame.sp30;
    frame.sp28 = M2C_FIELD(arg0, void ***, 0x16C);
    temp_r4 = M2C_FIELD(arg0, u8 **, 0x170);
    frame.sp2C = temp_r4;
    if (temp_r4 == NULL) {
        goto block_17;
    }
    *(u32 *)temp_r4 += 1;
block_17:
    temp_f1 = M2C_FIELD(*frame.sp30, f32 (**)(void **, void *, void ***), 0x3C)(frame.sp30, arg0 + 0x94, &frame.sp28);
    if (frame.sp2C == NULL) {
        goto block_45;
    }
    temp_r0_2 = *(u32 *)frame.sp2C - 1;
    *(u32 *)frame.sp2C = temp_r0_2;
    if (temp_r0_2 != 0) {
        goto block_44;
    }
    if (frame.sp2C == NULL) {
        goto block_42;
    }
    temp_r3_3 = frame.sp2C - 0x10;
    if (!((s32) temp_r3_3 & 0xF)) {
        goto block_22;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, frame.sp2C);
    goto block_42;
block_22:
    if ((s32) M2C_FIELD(temp_r3_3, s32 *, 0xC) == 0) {
        goto block_24;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, M2C_FIELD(temp_r3_3, s32 *, 0xC), 0);
    goto block_42;
block_24:
    if ((u32) frame.sp2C < (u32) lbl_8_bss_10[0]) {
        goto block_26;
    }
    if ((u32) frame.sp2C < (u32) (lbl_8_bss_10[0] + lbl_8_bss_14)) {
        goto block_27;
    }
block_26:
    fn_801F75F0((u32) &lbl_8_rodata_364);
    goto block_42;
block_27:
    temp_r4_2 = M2C_FIELD(temp_r3_3, u8 ***, 4);
    if (temp_r4_2 == NULL) {
        goto block_29;
    }
    *temp_r4_2 = M2C_FIELD(temp_r3_3, u8 **, 0);
block_29:
    temp_r4_3 = M2C_FIELD(temp_r3_3, u8 **, 0);
    if (temp_r4_3 == NULL) {
        goto block_31;
    }
    M2C_FIELD(temp_r4_3, u8 ***, 4) = (u8 **) M2C_FIELD(temp_r3_3, u8 ***, 4);
block_31:
    if ((u8 *) lbl_8_bss_2C != temp_r3_3) {
        goto block_33;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3_3, u8 **, 0);
block_33:
    temp_r7 = M2C_FIELD(temp_r3_3, u32 *, 8);
    var_r6 = (1 << (temp_r7 + (lbl_8_bss_30[0] + 1))) + 0x10;
    if (temp_r7 < (u32) lbl_8_bss_34) {
        goto block_35;
    }
    var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
block_35:
    if ((u8 *) lbl_8_bss_18[0] != (void *) (temp_r3_3 + var_r6)) {
        goto block_37;
    }
    lbl_8_bss_18[0] = (u32) temp_r3_3;
    lbl_8_bss_1C[0] += var_r6;
    goto block_42;
block_37:
    if (temp_r7 < (u32) lbl_8_bss_34) {
        goto block_41;
    }
    if ((u8 *) lbl_8_bss_28[0] == NULL) {
        goto block_40;
    }
    M2C_FIELD(lbl_8_bss_28[0], u8 **, 4) = temp_r3_3;
block_40:
    M2C_FIELD(temp_r3_3, u8 ***, 4) = NULL;
    M2C_FIELD(temp_r3_3, u8 **, 0) = lbl_8_bss_28[0];
    lbl_8_bss_28[0] = temp_r3_3;
    goto block_42;
block_41:
    M2C_FIELD(temp_r3_3, u8 **, 0) = lbl_8_bss_24[temp_r7];
    lbl_8_bss_24[M2C_FIELD(temp_r3_3, u32 *, 8)] = temp_r3_3;
block_42:
    if (frame.sp28 == NULL) {
        goto block_44;
    }
    M2C_FIELD(*frame.sp28, u8 (**)(u8), 8)(1);
block_44:
    frame.sp2C = NULL;
    frame.sp28 = NULL;
block_45:
    if ((u32) *arg5 == 0U) {
        goto block_47;
    }
    M2C_FIELD(*frame.sp30, u8 (**)(void **), 0x48)(frame.sp30);
block_47:
    frame.sp24 = frame.sp34;
    frame.sp20 = frame.sp30;
    if (frame.sp34 == NULL) {
        goto block_49;
    }
    *(u32 *)frame.sp34 += 1;
block_49:
    temp_r8 = M2C_FIELD(arg3, s32 *, 0);
    temp_r7_2 = M2C_FIELD(arg3, s32 *, 4);
    temp_r6 = M2C_FIELD(arg3, s32 *, 8);
    frame.sp38 = temp_r8;
    frame.sp3C = temp_r7_2;
    frame.sp40 = temp_r6;
    frame.sp44 = M2C_FIELD(arg3, s32 *, 0xC);
    fn_8_28ACC(&frame.sp48, &frame.sp38, &frame.sp20, temp_r6, temp_r7_2, temp_r8);
    temp_ret = fn_8_47CCC(arg0 + 0x150, &frame.spC);
    var_f1 = (*( f32 *)(void *)&(temp_ret));
    temp_r3_4 = temp_ret;
    M2C_FIELD(temp_r3_4, s32 *, 0) = frame.sp48;
    M2C_FIELD(temp_r3_4, s32 *, 4) = frame.sp4C;
    M2C_FIELD(temp_r3_4, s32 *, 8) = frame.sp50;
    M2C_FIELD(temp_r3_4, s32 *, 0xC) = frame.sp54;
    if ((u32) (temp_r3_4 + 0x10) == (u32) &frame.sp58) {
        goto block_80;
    }
    temp_r4_4 = M2C_FIELD(temp_r3_4, u8 **, 0x14);
    if (temp_r4_4 == NULL) {
        goto block_78;
    }
    temp_r0_3 = *(u32 *)temp_r4_4 - 1;
    *(u32 *)temp_r4_4 = temp_r0_3;
    if (temp_r0_3 != 0) {
        goto block_77;
    }
    temp_r5 = M2C_FIELD(temp_r3_4, u8 **, 0x14);
    if (temp_r5 == NULL) {
        goto block_75;
    }
    temp_r3_5 = temp_r5 - 0x10;
    if (!((s32) temp_r3_5 & 0xF)) {
        goto block_55;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, temp_r5);
    goto block_75;
block_55:
    if ((s32) M2C_FIELD(temp_r3_5, s32 *, 0xC) == 0) {
        goto block_57;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, M2C_FIELD(temp_r3_5, s32 *, 0xC), 0);
    goto block_75;
block_57:
    if ((u32) temp_r5 < (u32) lbl_8_bss_10[0]) {
        goto block_59;
    }
    if ((u32) temp_r5 < (u32) (lbl_8_bss_10[0] + lbl_8_bss_14)) {
        goto block_60;
    }
block_59:
    fn_801F75F0((u32) &lbl_8_rodata_364);
    goto block_75;
block_60:
    temp_r4_5 = M2C_FIELD(temp_r3_5, u8 ***, 4);
    if (temp_r4_5 == NULL) {
        goto block_62;
    }
    *temp_r4_5 = M2C_FIELD(temp_r3_5, u8 **, 0);
block_62:
    temp_r4_6 = M2C_FIELD(temp_r3_5, u8 **, 0);
    if (temp_r4_6 == NULL) {
        goto block_64;
    }
    M2C_FIELD(temp_r4_6, u8 ***, 4) = (u8 **) M2C_FIELD(temp_r3_5, u8 ***, 4);
block_64:
    if ((u8 *) lbl_8_bss_2C != temp_r3_5) {
        goto block_66;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3_5, u8 **, 0);
block_66:
    temp_r7_3 = M2C_FIELD(temp_r3_5, u32 *, 8);
    var_r6_2 = (1 << (temp_r7_3 + (lbl_8_bss_30[0] + 1))) + 0x10;
    if (temp_r7_3 < (u32) lbl_8_bss_34) {
        goto block_68;
    }
    var_r6_2 = ((temp_r7_3 + 0xF) & 0xFFFFFFF0) + 0x10;
block_68:
    if ((u8 *) lbl_8_bss_18[0] != (void *) (temp_r3_5 + var_r6_2)) {
        goto block_70;
    }
    lbl_8_bss_18[0] = (u32) temp_r3_5;
    lbl_8_bss_1C[0] += var_r6_2;
    goto block_75;
block_70:
    if (temp_r7_3 < (u32) lbl_8_bss_34) {
        goto block_74;
    }
    if ((u8 *) lbl_8_bss_28[0] == NULL) {
        goto block_73;
    }
    M2C_FIELD(lbl_8_bss_28[0], u8 **, 4) = temp_r3_5;
block_73:
    M2C_FIELD(temp_r3_5, u8 ***, 4) = NULL;
    M2C_FIELD(temp_r3_5, u8 **, 0) = lbl_8_bss_28[0];
    lbl_8_bss_28[0] = temp_r3_5;
    goto block_75;
block_74:
    M2C_FIELD(temp_r3_5, u8 **, 0) = lbl_8_bss_24[temp_r7_3];
    lbl_8_bss_24[M2C_FIELD(temp_r3_5, u32 *, 8)] = temp_r3_5;
block_75:
    temp_r3_6 = M2C_FIELD(temp_r3_4, void ***, 0x10);
    if (temp_r3_6 == NULL) {
        goto block_77;
    }
    var_f1 = M2C_FIELD(*temp_r3_6, f32 (**)(u8), 8)(1);
block_77:
    M2C_FIELD(temp_r3_4, u8 **, 0x14) = NULL;
    M2C_FIELD(temp_r3_4, void ***, 0x10) = NULL;
block_78:
    M2C_FIELD(temp_r3_4, void ***, 0x10) = frame.sp58;
    M2C_FIELD(temp_r3_4, u8 **, 0x14) = frame.sp5C;
    temp_r4_7 = M2C_FIELD(temp_r3_4, u8 **, 0x14);
    if (temp_r4_7 == NULL) {
        goto block_80;
    }
    *(u32 *)temp_r4_7 += 1;
block_80:
    if (&frame.sp58 == NULL) {
        goto block_109;
    }
    if (frame.sp5C == NULL) {
        goto block_109;
    }
    temp_r0_4 = *(u32 *)frame.sp5C - 1;
    *(u32 *)frame.sp5C = temp_r0_4;
    if (temp_r0_4 != 0) {
        goto block_108;
    }
    if (frame.sp5C == NULL) {
        goto block_106;
    }
    temp_r3_7 = frame.sp5C - 0x10;
    if (!((s32) temp_r3_7 & 0xF)) {
        goto block_86;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, frame.sp5C);
    goto block_106;
block_86:
    if ((s32) M2C_FIELD(temp_r3_7, s32 *, 0xC) == 0) {
        goto block_88;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, M2C_FIELD(temp_r3_7, s32 *, 0xC), 0);
    goto block_106;
block_88:
    if ((u32) frame.sp5C < (u32) lbl_8_bss_10[0]) {
        goto block_90;
    }
    if ((u32) frame.sp5C < (u32) (lbl_8_bss_10[0] + lbl_8_bss_14)) {
        goto block_91;
    }
block_90:
    fn_801F75F0((u32) &lbl_8_rodata_364);
    goto block_106;
block_91:
    temp_r4_8 = M2C_FIELD(temp_r3_7, u8 ***, 4);
    if (temp_r4_8 == NULL) {
        goto block_93;
    }
    *temp_r4_8 = M2C_FIELD(temp_r3_7, u8 **, 0);
block_93:
    temp_r4_9 = M2C_FIELD(temp_r3_7, u8 **, 0);
    if (temp_r4_9 == NULL) {
        goto block_95;
    }
    M2C_FIELD(temp_r4_9, u8 ***, 4) = (u8 **) M2C_FIELD(temp_r3_7, u8 ***, 4);
block_95:
    if ((u8 *) lbl_8_bss_2C != temp_r3_7) {
        goto block_97;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3_7, u8 **, 0);
block_97:
    temp_r7_4 = M2C_FIELD(temp_r3_7, u32 *, 8);
    var_r6_3 = (1 << (temp_r7_4 + (lbl_8_bss_30[0] + 1))) + 0x10;
    if (temp_r7_4 < (u32) lbl_8_bss_34) {
        goto block_99;
    }
    var_r6_3 = ((temp_r7_4 + 0xF) & 0xFFFFFFF0) + 0x10;
block_99:
    if ((u8 *) lbl_8_bss_18[0] != (void *) (temp_r3_7 + var_r6_3)) {
        goto block_101;
    }
    lbl_8_bss_18[0] = (u32) temp_r3_7;
    lbl_8_bss_1C[0] += var_r6_3;
    goto block_106;
block_101:
    if (temp_r7_4 < (u32) lbl_8_bss_34) {
        goto block_105;
    }
    if ((u8 *) lbl_8_bss_28[0] == NULL) {
        goto block_104;
    }
    M2C_FIELD(lbl_8_bss_28[0], u8 **, 4) = temp_r3_7;
block_104:
    M2C_FIELD(temp_r3_7, u8 ***, 4) = NULL;
    M2C_FIELD(temp_r3_7, u8 **, 0) = lbl_8_bss_28[0];
    lbl_8_bss_28[0] = temp_r3_7;
    goto block_106;
block_105:
    M2C_FIELD(temp_r3_7, u8 **, 0) = lbl_8_bss_24[temp_r7_4];
    lbl_8_bss_24[M2C_FIELD(temp_r3_7, u32 *, 8)] = temp_r3_7;
block_106:
    if (frame.sp58 == NULL) {
        goto block_108;
    }
    var_f1 = M2C_FIELD(*frame.sp58, f32 (**)(u8), 8)(1);
block_108:
    frame.sp5C = NULL;
    frame.sp58 = NULL;
block_109:
    if (frame.sp24 == NULL) {
        goto block_137;
    }
    temp_r0_5 = *(u32 *)frame.sp24 - 1;
    *(u32 *)frame.sp24 = temp_r0_5;
    if (temp_r0_5 != 0) {
        goto block_136;
    }
    if (frame.sp24 == NULL) {
        goto block_134;
    }
    temp_r3_8 = frame.sp24 - 0x10;
    if (!((s32) temp_r3_8 & 0xF)) {
        goto block_114;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, frame.sp24);
    goto block_134;
block_114:
    if ((s32) M2C_FIELD(temp_r3_8, s32 *, 0xC) == 0) {
        goto block_116;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, M2C_FIELD(temp_r3_8, s32 *, 0xC), 0);
    goto block_134;
block_116:
    if ((u32) frame.sp24 < (u32) lbl_8_bss_10[0]) {
        goto block_118;
    }
    if ((u32) frame.sp24 < (u32) (lbl_8_bss_10[0] + lbl_8_bss_14)) {
        goto block_119;
    }
block_118:
    fn_801F75F0((u32) &lbl_8_rodata_364);
    goto block_134;
block_119:
    temp_r4_10 = M2C_FIELD(temp_r3_8, u8 ***, 4);
    if (temp_r4_10 == NULL) {
        goto block_121;
    }
    *temp_r4_10 = M2C_FIELD(temp_r3_8, u8 **, 0);
block_121:
    temp_r4_11 = M2C_FIELD(temp_r3_8, u8 **, 0);
    if (temp_r4_11 == NULL) {
        goto block_123;
    }
    M2C_FIELD(temp_r4_11, u8 ***, 4) = (u8 **) M2C_FIELD(temp_r3_8, u8 ***, 4);
block_123:
    if ((u8 *) lbl_8_bss_2C != temp_r3_8) {
        goto block_125;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3_8, u8 **, 0);
block_125:
    temp_r7_5 = M2C_FIELD(temp_r3_8, u32 *, 8);
    var_r6_4 = (1 << (temp_r7_5 + (lbl_8_bss_30[0] + 1))) + 0x10;
    if (temp_r7_5 < (u32) lbl_8_bss_34) {
        goto block_127;
    }
    var_r6_4 = ((temp_r7_5 + 0xF) & 0xFFFFFFF0) + 0x10;
block_127:
    if ((u8 *) lbl_8_bss_18[0] != (void *) (temp_r3_8 + var_r6_4)) {
        goto block_129;
    }
    lbl_8_bss_18[0] = (u32) temp_r3_8;
    lbl_8_bss_1C[0] += var_r6_4;
    goto block_134;
block_129:
    if (temp_r7_5 < (u32) lbl_8_bss_34) {
        goto block_133;
    }
    if ((u8 *) lbl_8_bss_28[0] == NULL) {
        goto block_132;
    }
    M2C_FIELD(lbl_8_bss_28[0], u8 **, 4) = temp_r3_8;
block_132:
    M2C_FIELD(temp_r3_8, u8 ***, 4) = NULL;
    M2C_FIELD(temp_r3_8, u8 **, 0) = lbl_8_bss_28[0];
    lbl_8_bss_28[0] = temp_r3_8;
    goto block_134;
block_133:
    M2C_FIELD(temp_r3_8, u8 **, 0) = lbl_8_bss_24[temp_r7_5];
    lbl_8_bss_24[M2C_FIELD(temp_r3_8, u32 *, 8)] = temp_r3_8;
block_134:
    if (frame.sp20 == NULL) {
        goto block_136;
    }
    M2C_FIELD(*frame.sp20, u8 (**)(u8), 8)(1);
block_136:
    frame.sp24 = NULL;
    frame.sp20 = NULL;
block_137:
    frame.sp1C = frame.sp34;
    frame.sp18 = frame.sp30;
    if (frame.sp34 == NULL) {
        goto block_139;
    }
    *(u32 *)frame.sp34 += 1;
block_139:
    var_f1_2 = M2C_FIELD(M2C_FIELD(temp_r3_2, void **, 0), f32 (**)(void *, void *, void ***), 0x3C)(temp_r3_2, arg3, &frame.sp18);
    if (frame.sp1C == NULL) {
        goto block_167;
    }
    temp_r0_6 = *(u32 *)frame.sp1C - 1;
    *(u32 *)frame.sp1C = temp_r0_6;
    if (temp_r0_6 != 0) {
        goto block_166;
    }
    if (frame.sp1C == NULL) {
        goto block_164;
    }
    temp_r3_9 = frame.sp1C - 0x10;
    if (!((s32) temp_r3_9 & 0xF)) {
        goto block_144;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, frame.sp1C);
    goto block_164;
block_144:
    if ((s32) M2C_FIELD(temp_r3_9, s32 *, 0xC) == 0) {
        goto block_146;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, M2C_FIELD(temp_r3_9, s32 *, 0xC), 0);
    goto block_164;
block_146:
    if ((u32) frame.sp1C < (u32) lbl_8_bss_10[0]) {
        goto block_148;
    }
    if ((u32) frame.sp1C < (u32) (lbl_8_bss_10[0] + lbl_8_bss_14)) {
        goto block_149;
    }
block_148:
    fn_801F75F0((u32) &lbl_8_rodata_364);
    goto block_164;
block_149:
    temp_r4_12 = M2C_FIELD(temp_r3_9, u8 ***, 4);
    if (temp_r4_12 == NULL) {
        goto block_151;
    }
    *temp_r4_12 = M2C_FIELD(temp_r3_9, u8 **, 0);
block_151:
    temp_r4_13 = M2C_FIELD(temp_r3_9, u8 **, 0);
    if (temp_r4_13 == NULL) {
        goto block_153;
    }
    M2C_FIELD(temp_r4_13, u8 ***, 4) = (u8 **) M2C_FIELD(temp_r3_9, u8 ***, 4);
block_153:
    if ((u8 *) lbl_8_bss_2C != temp_r3_9) {
        goto block_155;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3_9, u8 **, 0);
block_155:
    temp_r7_6 = M2C_FIELD(temp_r3_9, u32 *, 8);
    var_r6_5 = (1 << (temp_r7_6 + (lbl_8_bss_30[0] + 1))) + 0x10;
    if (temp_r7_6 < (u32) lbl_8_bss_34) {
        goto block_157;
    }
    var_r6_5 = ((temp_r7_6 + 0xF) & 0xFFFFFFF0) + 0x10;
block_157:
    if ((u8 *) lbl_8_bss_18[0] != (void *) (temp_r3_9 + var_r6_5)) {
        goto block_159;
    }
    lbl_8_bss_18[0] = (u32) temp_r3_9;
    lbl_8_bss_1C[0] += var_r6_5;
    goto block_164;
block_159:
    if (temp_r7_6 < (u32) lbl_8_bss_34) {
        goto block_163;
    }
    if ((u8 *) lbl_8_bss_28[0] == NULL) {
        goto block_162;
    }
    M2C_FIELD(lbl_8_bss_28[0], u8 **, 4) = temp_r3_9;
block_162:
    M2C_FIELD(temp_r3_9, u8 ***, 4) = NULL;
    M2C_FIELD(temp_r3_9, u8 **, 0) = lbl_8_bss_28[0];
    lbl_8_bss_28[0] = temp_r3_9;
    goto block_164;
block_163:
    M2C_FIELD(temp_r3_9, u8 **, 0) = lbl_8_bss_24[temp_r7_6];
    lbl_8_bss_24[M2C_FIELD(temp_r3_9, u32 *, 8)] = temp_r3_9;
block_164:
    if (frame.sp18 == NULL) {
        goto block_166;
    }
    var_f1_2 = M2C_FIELD(*frame.sp18, f32 (**)(u8), 8)(1);
block_166:
    frame.sp1C = NULL;
    frame.sp18 = NULL;
block_167:
    if ((u32) var_r29 < (u32) M2C_FIELD(temp_r3_2, u32 *, 0x24)) {
        goto block_172;
    }
    temp_r5_2 = var_r29 + 1;
    frame.sp8 = 0;
    temp_r6_2 = M2C_FIELD(temp_r3_2, u32 *, 0x24);
    if (temp_r5_2 <= temp_r6_2) {
        goto block_170;
    }
    var_f1_2 = fn_8_3B7DC(temp_r3_2 + 0x20, M2C_FIELD(temp_r3_2, s32 *, 0x28) + (temp_r6_2 * 4), temp_r5_2 - temp_r6_2, &frame.sp8);
    goto block_172;
block_170:
    if (temp_r5_2 >= temp_r6_2) {
        goto block_172;
    }
    temp_r7_7 = M2C_FIELD(temp_r3_2, s32 *, 0x28);
    var_f1_2 = fn_8_4A1C4(temp_r3_2 + 0x20, temp_r7_7 + (temp_r5_2 * 4), temp_r7_7 + (temp_r6_2 * 4), temp_r7_7);
block_172:
    var_r5_2 = 1;
    var_r4_2 = temp_r3_2 + 0x30;
    ((void **) M2C_FIELD(temp_r3_2, u8 **, 0x28))[var_r29] = frame.spC;
    var_r6_6 = 1;
    var_r7 = NULL;
    var_r3_2 = M2C_FIELD(temp_r3_2, void **, 0x30);
    goto loop_176;
block_173:
    var_r4_2 = var_r3_2;
    if ((u32) frame.spC >= (u32) M2C_FIELD(var_r3_2, u32 *, 0xC)) {
        goto block_175;
    }
    var_r3_2 = M2C_FIELD(var_r3_2, void **, 0);
    var_r5_2 = 1;
    goto loop_176;
block_175:
    var_r7 = var_r3_2;
    var_r5_2 = 0;
    var_r3_2 = M2C_FIELD(var_r3_2, void **, 4);
    var_r6_6 = 0;
loop_176:
    if (var_r3_2 != NULL) {
        goto block_173;
    }
    if (var_r7 == NULL) {
        goto block_179;
    }
    if ((u32) M2C_FIELD(var_r7, u32 *, 0xC) >= (u32) frame.spC) {
        goto block_180;
    }
block_179:
    frame.sp10 = frame.spC;
    frame.sp14 = M2C_FIELD(base_A40, s32 *, 0x1BEC);
    temp_ret_2 = fn_8_4DA48(temp_r3_2 + 0x2C, var_r4_2, var_r5_2, var_r6_6, &frame.sp10);
    var_f1_2 = (*( f32 *)(void *)&(temp_ret_2));
    var_r3_3 = temp_ret_2 + 0xC;
    goto block_181;
block_180:
    var_r3_3 = var_r7 + 0xC;
block_181:
    M2C_FIELD(var_r3_3, s32 *, 4) = var_r29;
    if (frame.sp34 == NULL) {
        goto block_209;
    }
    temp_r0_7 = *(u32 *)frame.sp34 - 1;
    *(u32 *)frame.sp34 = temp_r0_7;
    if (temp_r0_7 != 0) {
        goto block_208;
    }
    if (frame.sp34 == NULL) {
        goto block_206;
    }
    temp_r3_10 = frame.sp34 - 0x10;
    if (!((s32) temp_r3_10 & 0xF)) {
        goto block_186;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, frame.sp34);
    goto block_206;
block_186:
    if ((s32) M2C_FIELD(temp_r3_10, s32 *, 0xC) == 0) {
        goto block_188;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, M2C_FIELD(temp_r3_10, s32 *, 0xC), 0);
    goto block_206;
block_188:
    if ((u32) frame.sp34 < (u32) lbl_8_bss_10[0]) {
        goto block_190;
    }
    if ((u32) frame.sp34 < (u32) (lbl_8_bss_10[0] + lbl_8_bss_14)) {
        goto block_191;
    }
block_190:
    fn_801F75F0((u32) &lbl_8_rodata_364);
    goto block_206;
block_191:
    temp_r4_14 = M2C_FIELD(temp_r3_10, u8 ***, 4);
    if (temp_r4_14 == NULL) {
        goto block_193;
    }
    *temp_r4_14 = M2C_FIELD(temp_r3_10, u8 **, 0);
block_193:
    temp_r4_15 = M2C_FIELD(temp_r3_10, u8 **, 0);
    if (temp_r4_15 == NULL) {
        goto block_195;
    }
    M2C_FIELD(temp_r4_15, u8 ***, 4) = (u8 **) M2C_FIELD(temp_r3_10, u8 ***, 4);
block_195:
    if ((u8 *) lbl_8_bss_2C != temp_r3_10) {
        goto block_197;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3_10, u8 **, 0);
block_197:
    temp_r7_8 = M2C_FIELD(temp_r3_10, u32 *, 8);
    var_r6_7 = (1 << (temp_r7_8 + (lbl_8_bss_30[0] + 1))) + 0x10;
    if (temp_r7_8 < (u32) lbl_8_bss_34) {
        goto block_199;
    }
    var_r6_7 = ((temp_r7_8 + 0xF) & 0xFFFFFFF0) + 0x10;
block_199:
    if ((u8 *) lbl_8_bss_18[0] != (void *) (temp_r3_10 + var_r6_7)) {
        goto block_201;
    }
    lbl_8_bss_18[0] = (u32) temp_r3_10;
    lbl_8_bss_1C[0] += var_r6_7;
    goto block_206;
block_201:
    if (temp_r7_8 < (u32) lbl_8_bss_34) {
        goto block_205;
    }
    if ((u8 *) lbl_8_bss_28[0] == NULL) {
        goto block_204;
    }
    M2C_FIELD(lbl_8_bss_28[0], u8 **, 4) = temp_r3_10;
block_204:
    M2C_FIELD(temp_r3_10, u8 ***, 4) = NULL;
    M2C_FIELD(temp_r3_10, u8 **, 0) = lbl_8_bss_28[0];
    lbl_8_bss_28[0] = temp_r3_10;
    goto block_206;
block_205:
    M2C_FIELD(temp_r3_10, u8 **, 0) = lbl_8_bss_24[temp_r7_8];
    lbl_8_bss_24[M2C_FIELD(temp_r3_10, u32 *, 8)] = temp_r3_10;
block_206:
    if (frame.sp30 == NULL) {
        goto block_208;
    }
    M2C_FIELD(*frame.sp30, u8 (**)(u8), 8)(1);
block_208:
    frame.sp34 = NULL;
    frame.sp30 = NULL;
block_209:
    return;
}