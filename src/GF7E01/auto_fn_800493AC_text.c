#include "types.h"

extern const f32 lbl_8038775C;
extern const f32 lbl_80387768;
extern const f32 lbl_80387770;
extern const f32 lbl_80387784;
extern const f32 lbl_8038778C;
extern const f32 lbl_803877A0;
extern const f32 lbl_803877A4;
extern const f32 lbl_803877A8;
__declspec(section ".data") extern M2C_UNK lbl_80227558;
__declspec(section ".data") extern M2C_UNK lbl_80227618;
extern void *lbl_80385B10;

f32 fn_8015ECE4(f32 *, f32);
f32 fn_8003C180(s32, f32, f32, f32);
f32 fn_8003C8C4(f32);
void fn_80162610(s32);
void fn_8016255C(u32, f32, f32);
void fn_801625C0(f32, f32, f32);
void fn_801621B0(s32, f32);
void fn_8015D214(void *);
void fn_8008ABB4(void);

void fn_800493AC(u8 *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    f32 arr20[2];
    f32 arrV[2];
    f32 vec[3];
    u32 flags[3];
    f32 var_f1;
    f32 var_f0;
    f32 var_f29;
    f32 var_f28;
    f32 var_f30;
    f32 var_f26;
    f32 var_f3;
    f32 temp_f0;
    f32 temp_f2;
    s32 var_r26;
    s32 var_r25;
    s32 n;
    s32 i;
    u8 *tbl;
    u8 *var_r30;
    f32 *var_r29;
    f32 *var_r28;
    u32 *var_r27;
    void *temp_r31;

    var_f1 = farg0;
    if (((u32) M2C_FIELD(arg0, u8 *, 0x156) != 0) && (farg0 > lbl_8038775C) && (lbl_80385B10 != NULL)) {
        flags[0] = 0;
        var_r27 = &flags[0];
        flags[1] = 0;
        flags[2] = 0;
        if ((farg1 > lbl_8038775C) || (M2C_FIELD(arg0, f32 *, 0x284) > lbl_8038775C) || (M2C_FIELD(arg0, f32 *, 0x288) > lbl_8038775C)) {
            vec[0] = M2C_FIELD(lbl_80385B10, f32 *, 0x100) - M2C_FIELD(arg0, f32 *, 0x70);
            vec[1] = M2C_FIELD(lbl_80385B10, f32 *, 0x104) - M2C_FIELD(arg0, f32 *, 0x74);
            vec[2] = M2C_FIELD(lbl_80385B10, f32 *, 0x108) - M2C_FIELD(arg0, f32 *, 0x78);
            var_f1 = fn_8015ECE4(vec, M2C_FIELD(lbl_80385B10, f32 *, 0x108));
        }
        M2C_FIELD(arg0, f32 *, 0x198) = farg0;
        if (farg1 > lbl_8038775C) {
            var_f29 = fn_8003C180(0, (var_f1 - lbl_803877A0) - lbl_803877A4, lbl_803877A0 + var_f1, lbl_80387770 - ((farg1 > lbl_80387770) ? lbl_80387770 : farg1));
            var_f28 = lbl_803877A4 + var_f29;
            if (lbl_8038775C > var_f29) {
                var_f29 = lbl_8038775C;
            }
            temp_f0 = M2C_FIELD(lbl_80385B10, f32 *, 0x80);
            if (temp_f0 > var_f28) {
            } else {
                temp_f0 = var_f28;
            }
            var_f28 = temp_f0;
            flags[2] = 1;
        } else {
            var_f30 = lbl_803877A0 + var_f1;
            var_f26 = (var_f1 - lbl_803877A0) - lbl_803877A4;
            var_r30 = arg0;
            var_r29 = &arrV[0];
            var_r28 = &arr20[0];
            for (i = 0; i < 2; i++) {
                temp_f2 = M2C_FIELD(var_r30, f32 *, 0x284);
                if (temp_f2 > lbl_8038775C) {
                    var_f3 = lbl_80387784 * fn_8003C8C4(lbl_803877A8 * (temp_f2 / lbl_80387768));
                    if (var_f3 > lbl_80387770) {
                        var_f3 = lbl_80387784 - var_f3;
                    }
                    *var_r29 = fn_8003C180(0, var_f26, var_f30, lbl_80387770 - var_f3);
                    *var_r28 = lbl_803877A4 + *var_r29;
                    *var_r29 = (lbl_8038775C > *var_r29) ? lbl_8038775C : *var_r29;
                    temp_f0 = M2C_FIELD(lbl_80385B10, f32 *, 0x80);
                    *var_r28 = (temp_f0 > *var_r28) ? temp_f0 : *var_r28;
                    *var_r27 = 1;
                }
                var_r29 += 1;
                var_r28 += 1;
                var_r27 += 1;
                var_r30 += 4;
            }
        }
        if (flags[2] != 0) {
            fn_80162610(1);
            fn_8016255C(0, var_f29, var_f28);
            fn_801625C0(lbl_80387770, lbl_80387770, lbl_80387770);
            var_r26 = 2;
        } else {
            var_r26 = -1;
        }
        fn_8015D214(arg0 + 0x40);
        fn_801621B0(M2C_FIELD(arg0, s32 *, 0xA8), farg0);
        if ((u32) M2C_FIELD(arg0, u8 *, 0x154) == 2) {
            tbl = (u8 *) &lbl_80227618;
            n = 12;
        } else {
            tbl = (u8 *) &lbl_80227558;
            n = 12;
        }
        for (i = 0; i < n; i++, tbl += 0x10) {
            temp_r31 = M2C_FIELD(arg0, void **, 0x168);
            if (M2C_FIELD(temp_r31, s32 *, 0x68) > 0) {
                if (flags[2] != 0) {
                    var_r25 = 2;
                } else {
                    var_r25 = (u8) M2C_FIELD(tbl, u8 *, 0x2);
                }
                if (flags[var_r25] != 0) {
                    if (var_r26 != var_r25) {
                        if (var_r26 < 0) {
                            fn_80162610(1);
                        }
                        var_r26 = var_r25;
                        switch (var_r25) {
                        case 2:
                            fn_8016255C(0, var_f29, var_f28);
                            fn_801625C0(lbl_80387770, lbl_80387770, lbl_80387770);
                            break;
                        case 0:
                            fn_8016255C(0, arrV[0], arr20[0]);
                            fn_801625C0(lbl_80387770, lbl_8038778C, lbl_8038778C);
                            break;
                        case 1:
                            fn_8016255C(0, arrV[1], arr20[1]);
                            fn_801625C0(lbl_80387770, lbl_8038778C, lbl_8038778C);
                            break;
                        }
                    }
                } else if (var_r26 != var_r25) {
                    fn_8008ABB4();
                    fn_80162610(0);
                    var_r26 = -1;
                }
                fn_8015D214(temp_r31);
                fn_801621B0(M2C_FIELD(temp_r31, s32 *, 0x68), farg0);
            }
            arg0 += 4;
        }
        if (var_r26 >= 0) {
            fn_8008ABB4();
            fn_80162610(0);
        }
    } else {
        M2C_FIELD(arg0, f32 *, 0x198) = lbl_8038775C;
    }
}
