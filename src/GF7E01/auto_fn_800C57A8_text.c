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
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((offset) + (s8 *)(expr)))

/* Bitwise (reinterpret) cast */

/* Unaligned reads */

/* Unhandled instructions */


/* Carry/overflow bits from partially-implemented instructions */

/* Memcpy patterns */

/* Sh2 control register loads/stores */


#endif
M2C_UNK fn_800A08EC(s32, M2C_UNK, M2C_UNK *, s32, f32); /* extern */
M2C_UNK fn_800A0EEC(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, f32, f32, f32, f32); /* extern */
M2C_UNK fn_8017703C(f32, f32, f32, f32, f32, f32);  /* extern */
M2C_UNK fn_801775E4();                              /* extern */
M2C_UNK fn_80177604();                              /* extern */
M2C_UNK fn_80180218(M2C_UNK, f32, f32, f32);        /* extern */
M2C_UNK fn_801F7320(M2C_UNK *, M2C_UNK *, void *, s8, ...); /* extern */
extern M2C_UNK str_fmt_sd;

void fn_800C57A8(u8 *arg0) {
    M2C_UNK sp8;
    s32 var_r6_93;
    s16 temp_r4_68;

    fn_801775E4();
    fn_8017703C(0.0f, 0.0f, 640.0f, 448.0f, 0.0f, 1.0f);
    fn_80180218(0x2000, 1.4285715f, 0.1f, 10000.0f);
    fn_800A0EEC(0, 0, 0x280, 0x1C0, 0.0f, 0.0f, 0.0f, 0.7f);
    temp_r4_68 = M2C_FIELD(arg0, u8 *, 0x4A);
    if ((s8) temp_r4_68 <= 0) {
        fn_800A08EC(0, 0, NULL, 0, 0.0f);
    } else {
        fn_801F7320(&sp8, &str_fmt_sd, arg0 + 0x60, (s8) temp_r4_68);
        if ((s32) M2C_FIELD(arg0, s32 *, 0x34) == 9) {
            var_r6_93 = (s8) M2C_FIELD(arg0, u8 *, 0x49) + 1;
        } else {
            var_r6_93 = 0;
        }
        fn_800A08EC(M2C_FIELD(arg0, s32 *, 0x44), 0, &sp8, var_r6_93, M2C_FIELD(arg0, f32 *, 0x54));
    }
    fn_80177604();
}
