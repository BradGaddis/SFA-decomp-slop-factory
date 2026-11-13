#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_801B546C(void *, void *);
extern "C" M2C_UNK fn_801B6A94(M2C_UNK, void *, void *);
extern "C" M2C_UNK fn_801B749C(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801CC744();
extern "C" M2C_UNK fn_801CC770(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801CC9E8(void *, M2C_UNK);
extern "C" M2C_UNK fn_801CC9F8(void *, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801CCA08(void *, M2C_UNK);
extern "C" M2C_UNK fn_801CCA18(void *, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801CCAF8(void *, M2C_UNK, void *);
extern "C" M2C_UNK fn_801CCB4C(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801CCBF0(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801CDFBC(void *);
extern "C" M2C_UNK fn_801CEA44(M2C_UNK);
extern "C" M2C_UNK fn_801CEB3C(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801D43C0(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801D4CE4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801D64BC(M2C_UNK);
extern "C" M2C_UNK fn_801D6558(void *);
extern "C" M2C_UNK fn_801D946C(void *, M2C_UNK);
extern "C" M2C_UNK fn_801D950C(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801DB13C(M2C_UNK, M2C_UNK);

extern "C" void fn_801D544C(u32 arg0) {
    u32 sp30;
    u32 sp2C;
    M2C_UNK sp28;
    u32 sp24;
    u32 sp20;
    s32 sp1C;
    u32 sp18;
    M2C_UNK sp14;
    s32 sp10;
    u32 spC;
    s32 sp8;
    s32 temp_r0;
    s32 temp_r27_2;
    s32 temp_r28;
    s32 temp_r30_2;
    s32 temp_r3_2;
    s32 temp_ret;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r30;
    u32 *temp_r27;
    u32 *temp_r29;
    u32 temp_r30;
    u32 temp_r30_3;
    u32 temp_r30_4;
    u32 temp_r3;
    u32 var_r3;
    u32 b0;

    if (fn_801D946C((void *) arg0, 5) == 0) {
        return;
    }
    if (fn_801CC9E8((void *) arg0, M2C_FIELD(arg0, s32 *, 0x1FC4)) == 1) {
        return;
    }
    if ((fn_801D946C((void *) arg0, 0x1C) != 0) && (fn_801CDFBC((void *) arg0) != -1)) {
        if (arg0 == 0) {
            var_r3 = 0;
            goto block_11;
        }
        if (fn_801CEA44((s32) arg0) != 0) {
            fn_801CEB3C(0, -0xFFFE7F);
        } else {
            var_r3 = M2C_FIELD(M2C_FIELD(arg0, u32 **, 0x1FB8), u32 *, 0);
block_11:
            if (fn_801B749C(var_r3, 5U, 0U) != 0) {
                fn_801CEB3C((s32) arg0, -0xFFF0EE);
            }
        }
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x48) == 2) {
        temp_r29 = M2C_FIELD(arg0, u32 **, 0x1FB8);
        temp_r30 = M2C_FIELD(temp_r29, u32 *, 0);
        sp2C = fn_801D946C((void *) arg0, 0x5D);
        temp_r3 = fn_801D946C((void *) arg0, 0x5E);
        sp30 = temp_r3;
        if ((sp2C != 0) && (temp_r3 != 0) && ((s32) M2C_FIELD(temp_r29, s32 *, 0x78) == 0xC0) && (fn_801B6A94((s32) temp_r30, &sp2C, &sp28) == 0)) {
            M2C_FIELD(temp_r29, s32 *, 0x74) = 2;
            M2C_FIELD(temp_r29, s32 *, 0x78) = 0xC8;
        }
    }
loop_19:
    if ((fn_801D4CE4(arg0, (u32) &sp18, (u32) &sp20, (u32) &sp24) == 0) && (fn_801D43C0(arg0, sp18, sp20, sp24, (u32) &sp1C) == 0)) {
        if (sp1C != 0) {
            goto loop_19;
        }
    }
    fn_801CCAF8((void *) arg0, M2C_FIELD(arg0, s32 *, 0x1FC0), &spC);
    fn_801CC770(spC, (u32) &sp10, (u32) &sp14);
    temp_ret = fn_801CC744();
    M2C_FIELD(arg0, u32 *, 0x99C) = (u32) (u64) temp_ret;
    M2C_FIELD(arg0, s32 *, 0x998) = temp_ret;
    temp_r28 = M2C_FIELD(arg0, s32 *, 0x1FC4);
    temp_r30_2 = M2C_FIELD(arg0, s32 *, 0x1FC0);
    if ((fn_801CCA08((void *) arg0, temp_r28) != 1) && (fn_801CCA08((void *) arg0, temp_r30_2) == 1)) {
        if (fn_801D6558((void *) arg0) != 0) {
            var_r0 = 1;
        } else {
            var_r30 = M2C_FIELD(arg0, s32 *, 0xA60);
            temp_r0 = M2C_FIELD(arg0, s32 *, 0x2C);
            if (var_r30 == -1) {
                var_r30 = temp_r0;
            }
            if (temp_r0 < var_r30) {
                var_r30 = temp_r0;
            }
            if (fn_801D64BC((s32) arg0) >= var_r30) {
                temp_r27 = M2C_FIELD(arg0, u32 **, 0x1FB8);
                temp_r30_3 = M2C_FIELD(temp_r27, u32 *, 0);
                if (fn_801CC9E8((void *) arg0, M2C_FIELD(arg0, s32 *, 0x1FC0)) == 1) {
                    var_r0_2 = 1;
                } else if (((s32) M2C_FIELD(arg0, s32 *, 0x78) != 0) && ((s32) M2C_FIELD(arg0, s32 *, 0xF4) == 0)) {
                    var_r0_2 = 1;
                } else {
                    fn_801B546C((void *) temp_r30_3, &sp8);
                    if ((u32) (sp8 + 0xFFFD0000) == 0xFFFF) {
                        var_r0_2 = 1;
                    } else if (fn_801CCB4C((s32) arg0, 1) >= (s32) M2C_FIELD(temp_r27, s32 *, 0x114)) {
                        var_r0_2 = 1;
                    } else {
                        temp_r27_2 = fn_801DB13C((s32) arg0, 1) == 0;
                        temp_r30_4 = fn_801CCBF0((s32) arg0, temp_r27_2);
                        if (fn_801CCB4C((s32) arg0, temp_r27_2) >= (s32) temp_r30_4) {
                            var_r0_2 = 1;
                        } else {
                            var_r0_2 = 0;
                        }
                    }
                }
                if (var_r0_2 != 0) {
                    var_r0 = 1;
                } else {
                    goto block_45;
                }
            } else {
block_45:
                var_r0 = 0;
            }
        }
        if (var_r0 != 0) {
            fn_801CCA18((void *) arg0, temp_r28, 1);
            if ((u32) (M2C_FIELD(arg0, s32 *, 0xE64) + 0x80010000) != 0xFFFF) {
                M2C_FIELD(arg0, s32 *, 0xE40) = 1;
            }
        }
    }
    temp_r3_2 = fn_801D64BC((s32) arg0);
    if ((temp_r3_2 == -1) || ((fn_801D6558((void *) arg0) != 0) && (temp_r3_2 == 1) && ((s32) M2C_FIELD(arg0, s32 *, 0x968) != 0))) {
        fn_801CC9F8((void *) arg0, M2C_FIELD(arg0, s32 *, 0x1FC4), 1);
        if ((s32) M2C_FIELD(arg0, s32 *, 0x950) == 0) {
            fn_801D950C((s32) arg0, 5, 0);
        }
    }
}
