#include "types.h"

typedef unsigned long long u64;

extern s32 fn_801D946C(void *a, s32 b);
extern s32 fn_801CC9E8(void *a, s32 b);
extern s32 fn_801CDFBC(void *a);
extern s32 fn_801CEA44(void *a);
extern void fn_801CEB3C(s32 a, s32 b);
extern s32 fn_801B749C(u32 a, s32 b, s32 c);
extern s32 fn_801B6A94(u32 a, void *b, void *c);
extern s32 fn_801D4CE4(void *a, void *b, void *c, void *d);
extern s32 fn_801D43C0(void *a, u32 b, u32 c, u32 d, void *e);
extern s32 fn_801CCAF8(void *a, s32 b, void *c);
extern void fn_801CC770(s32 a, void *b, void *c);
extern u64 fn_801CC744(s32 a, s32 b, s32 c);
extern s32 fn_801CCA08(void *a, s32 b);
extern s32 fn_801D6558(void *a);
extern s32 fn_801D64BC(void *a);
extern s32 fn_801CCB4C(void *a, s32 b);
extern s32 fn_801DB13C(void *a, s32 b);
extern s32 fn_801CCBF0(void *a, s32 b);
extern s32 fn_801B546C(u32 a, void *b);
extern void fn_801CCA18(void *a, s32 b, s32 c);
extern void fn_801D950C(void *a, s32 b, s32 c);

s32 fn_801D544C(u8 *arg0) {
    u64 temp64;
    struct { u32 a; u32 b; } s2;
    s32 sp28;
    u32 sp24;
    u32 sp20;
    s32 sp1C;
    u32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 result;
    s32 var_r3;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r30;
    s32 temp_r0;
    u32 *temp_r29;
    u32 *temp_r27;
    u32 q;
    s32 temp_r28;
    s32 temp_r30_2;
    u32 temp_r30_3;
    s32 temp_r27_2;

    if (fn_801D946C(arg0, 5) == 0) {
        return 0;
    }
    if (fn_801CC9E8(arg0, *(s32 *) (arg0 + 0x1FC4)) == 1) {
        return 0;
    }
    if ((fn_801D946C(arg0, 0x1C) != 0) && (fn_801CDFBC(arg0) != -1)) {
        if (arg0 == NULL) {
            var_r3 = 0;
        } else if (fn_801CEA44(arg0) != 0) {
            fn_801CEB3C(0, -0xFFFE7F);
            goto skip;
        } else {
            var_r3 = *(s32 *) ((u8 *) *(void **) (arg0 + 0x1FB8));
        }
        if (fn_801B749C(var_r3, 5, 0) != 0) {
            fn_801CEB3C((s32) arg0, -0xFFF0EE);
        }
    }
skip:
    if (*(s32 *) (arg0 + 0x48) == 2) {
        temp_r29 = *(u32 **) (arg0 + 0x1FB8);
        q = temp_r29[0];
        s2.a = fn_801D946C(arg0, 0x5D);
        s2.b = fn_801D946C(arg0, 0x5E);
        if ((s2.a != 0) && (s2.b != 0) && (*(s32 *) ((u8 *) temp_r29 + 0x78) == 0xC0)
            && (fn_801B6A94(q, &s2.a, &sp28) == 0)) {
            *(s32 *) ((u8 *) temp_r29 + 0x74) = 2;
            *(s32 *) ((u8 *) temp_r29 + 0x78) = 0xC8;
        }
    }
    for (;;) {
        if ((result = fn_801D4CE4(arg0, &sp18, &sp20, &sp24)) != 0) {
            break;
        }
        if ((result = fn_801D43C0(arg0, sp18, sp20, sp24, &sp1C)) != 0) {
            break;
        }
        if (sp1C == 0) {
            break;
        }
    }
    fn_801CCAF8(arg0, *(s32 *) (arg0 + 0x1FC0), &spC);
    fn_801CC770(spC, &sp10, &sp14);
    temp64 = fn_801CC744(*(s32 *) (arg0 + 0x998), *(s32 *) (arg0 + 0x99C), sp10);
    *(u64 *) (arg0 + 0x998) = temp64;
    temp_r28 = *(s32 *) (arg0 + 0x1FC4);
    temp_r30_2 = *(s32 *) (arg0 + 0x1FC0);
    if ((fn_801CCA08(arg0, temp_r28) != 1)
        && (fn_801CCA08(arg0, temp_r30_2) == 1)) {
        if (fn_801D6558(arg0) != 0) {
            var_r0 = 1;
        } else {
            var_r30 = *(s32 *) (arg0 + 0xA60);
            temp_r0 = *(s32 *) (arg0 + 0x2C);
            if (var_r30 == -1) {
                var_r30 = temp_r0;
            }
            if (temp_r0 < var_r30) {
                var_r30 = temp_r0;
            }
            if (fn_801D64BC(arg0) >= var_r30) {
                temp_r27 = *(u32 **) (arg0 + 0x1FB8);
                temp_r30_3 = temp_r27[0];
                if (fn_801CC9E8(arg0, *(s32 *) (arg0 + 0x1FC0)) == 1) {
                    var_r0_2 = 1;
                } else if ((*(s32 *) (arg0 + 0x78) != 0) && (*(s32 *) (arg0 + 0xF4) == 0)) {
                    var_r0_2 = 1;
                } else {
                    fn_801B546C(temp_r30_3, &sp8);
                    if ((u32) (sp8 + 0xFFFD0000) == 0xFFFF) {
                        var_r0_2 = 1;
                    } else if (fn_801CCB4C(arg0, 1) >= *(s32 *) ((u8 *) temp_r27 + 0x114)) {
                        var_r0_2 = 1;
                    } else {
                        temp_r27_2 = fn_801DB13C(arg0, 1) == 0;
                        var_r30 = fn_801CCBF0(arg0, temp_r27_2);
                        if (fn_801CCB4C(arg0, temp_r27_2) >= var_r30) {
                            var_r0_2 = 1;
                        } else {
                            var_r0_2 = 0;
                        }
                    }
                }
                if (var_r0_2 != 0) {
                    var_r0 = 1;
                } else {
                    var_r0 = 0;
                }
            } else {
                var_r0_2 = 0;
            }
        }
        if (var_r0 != 0) {
            fn_801CCA18(arg0, temp_r28, 1);
            if ((u32) (*(s32 *) (arg0 + 0xE64) + 0x80010000) != 0xFFFF) {
                *(s32 *) (arg0 + 0xE40) = 1;
            }
        }
    }
    temp_r0 = fn_801D64BC(arg0);
    if ((temp_r0 == -1)
        || ((fn_801D6558(arg0) != 0) && (temp_r0 == 1) && (*(s32 *) (arg0 + 0x968) != 0))) {
        fn_801CC9F8(arg0, *(s32 *) (arg0 + 0x1FC4), 1);
        if (*(s32 *) (arg0 + 0x950) == 0) {
            fn_801D950C(arg0, 5, 0);
        }
    }
    return result;
}
