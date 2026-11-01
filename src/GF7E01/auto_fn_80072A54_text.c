#pragma optimization_level 3
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;
typedef unsigned long long u64;
typedef signed long long s64;

#define NULL 0
/*
 * This header contains macros emitted by m2c in "valid syntax" mode,
 * which can be enabled by passing `--valid-syntax` on the command line.
 *
 * In this mode, unhandled types and expressions are emitted as macros so
 * that the output is compilable without human intervention.
 */

#ifndef M2C_MACROS_H

/* Unknown types */
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;

/* Unknown field access, like `*(type_ptr) &expr->unk_offset` */
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

/* Bitwise (reinterpret) cast */

/* Unaligned reads */

/* Unhandled instructions */


/* Carry/overflow bits from partially-implemented instructions */

/* Memcpy patterns */

/* Sh2 control register loads/stores */


#endif
M2C_UNK fn_8001DBB8(M2C_UNK);                       /* extern */
M2C_UNK fn_80067A58();                              /* extern */
M2C_UNK fn_80067EA4();                              /* extern */
M2C_UNK fn_80071288();                              /* extern */
M2C_UNK fn_80072C40();                              /* extern */
M2C_UNK fn_800746BC(f32);                           /* extern */
M2C_UNK fn_800896BC(M2C_UNK, f32, f32);             /* extern */
M2C_UNK fn_80106DBC(s32 *, f32 *);                  /* extern */
extern M2C_UNK lbl_802A2B60[];
extern M2C_UNK lbl_802A2D20[];
extern M2C_UNK lbl_802BD0A0[];
extern s32 lbl_80385AFC;
extern f32 lbl_80385B00;
extern M2C_UNK lbl_80385DF4;
extern f32 lbl_80385E08;
extern u8 lbl_80385E11;
extern s16 lbl_80385E12;
extern void *lbl_80385E98;
extern f32 lbl_8038805C;
extern f32 lbl_80388084;
extern f32 lbl_80388088;

void fn_80072A54(void *arg0) {
    s32 spC;
    f32 sp8;
    f32 temp_f1_143;

    fn_80067A58();
    fn_80071288();
    fn_800746BC(lbl_80385B00);
    if ((s16) M2C_FIELD(arg0, s16 *, 0x38) == 2) {
        fn_800896BC(0, M2C_FIELD(&lbl_80385DF4, f32 *, 0), lbl_8038805C);
        fn_800896BC(1, M2C_FIELD(&lbl_80385DF4, f32 *, 4), lbl_8038805C);
    }
    if ((u8) M2C_FIELD(&lbl_802A2B60[0], u8 *, 0x13D) == 0) {
        if ((s16) M2C_FIELD(arg0, s16 *, 0x38) == 0x12) {
            fn_800896BC(0, lbl_80385E08, lbl_8038805C);
        }
        if ((s16) M2C_FIELD(arg0, s16 *, 0x38) == 1) {
            if (M2C_FIELD(&lbl_802BD0A0[0], s16 *, 0) & 0x400) {
                if ((s8) lbl_80385E11 != 0) {
                    if ((s16) lbl_80385E12 >= 0xB4) {
                        lbl_80385E11 = 0;
                        lbl_80385E12 = 0;
                    } else {
                        lbl_80385E12 += (s32) lbl_80385AFC >> 8;
                    }
                }
            } else if ((s8) lbl_80385E11 == 0) {
                if ((s16) lbl_80385E12 >= 0xB4) {
                    lbl_80385E11 = 1;
                    lbl_80385E12 = 0;
                } else {
                    lbl_80385E12 += (s32) lbl_80385AFC >> 8;
                }
            }
        }
        if ((s16) M2C_FIELD(arg0, s16 *, 0x38) == 6) {
            M2C_FIELD(&lbl_802BD0A0[0], s16 *, 8) = 0x400;
        }
    }
    if ((u8) M2C_FIELD(&lbl_802A2B60[0], u8 *, 0x13E) == 0x15) {
        fn_80106DBC(&spC, &sp8);
        temp_f1_143 = sp8 + (f32) spC;
        sp8 = temp_f1_143;
        if ((temp_f1_143 > lbl_80388084) && ((u8) M2C_FIELD(&lbl_802A2D20[0], u8 *, 0xA8) == 0)) {
            fn_80067EA4();
        } else if (temp_f1_143 > lbl_80388088) {
            fn_80072C40();
        }
    }
    if (((void *) lbl_80385E98 != NULL) && ((u32) M2C_FIELD(lbl_80385E98, u32 *, 0x130) != 0U)) {
        fn_8001DBB8(0);
    }
}
