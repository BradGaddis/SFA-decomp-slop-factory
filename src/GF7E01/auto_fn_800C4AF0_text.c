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
u32 fn_8015FFD4(M2C_UNK);                           /* extern */
M2C_UNK fn_80160030(void *);                              /* extern */
s32 fn_80194654(void *, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK fn_80194930(s32);                              /* extern */
s32 fn_801952E4(s32);                               /* extern */
M2C_UNK fn_801F7320(void *, void *, s32, ...);     /* extern */
extern void *lbl_8038614C;
extern M2C_UNK str_fmt_sim_s;
extern const f32 lbl_803891B0;

s32 fn_800C4AF0(s32 arg0) {
    u8 sp8[0x40];
    s32 temp_r3_76;
    u32 temp_r3_86;

    if ((u32) M2C_FIELD(lbl_8038614C, u32 *, 0x78) != 0U) {
        fn_80160030((void *) M2C_FIELD(lbl_8038614C, u32 *, 0x78));
        if ((u32) M2C_FIELD(lbl_8038614C, u32 *, 0x64) != 0U) {
            fn_80160030((void *) M2C_FIELD(lbl_8038614C, u32 *, 0x64));
        }
    }
    if ((s32) M2C_FIELD(lbl_8038614C, s32 *, 0x38) >= 0) {
        fn_80194930((s32) M2C_FIELD(lbl_8038614C, s32 *, 0x38));
        M2C_FIELD(lbl_8038614C, s32 *, 0x38) = -1;
    }
    fn_801F7320(&sp8, &str_fmt_sim_s, arg0);
    temp_r3_76 = fn_80194654(&sp8, 1, 0, 3, 0);
    M2C_FIELD(lbl_8038614C, s32 *, 0x38) = temp_r3_76;
    if (temp_r3_76 < 0) {
        return -1;
    }
    temp_r3_86 = fn_8015FFD4(0x19000);
    M2C_FIELD(lbl_8038614C, u32 *, 0x78) = temp_r3_86;
    if (temp_r3_86 == 0U) {
        return -2;
    }
    M2C_FIELD(lbl_8038614C, s32 *, 0x4C) = fn_801952E4(M2C_FIELD(lbl_8038614C, s32 *, 0x38));
    M2C_FIELD(lbl_8038614C, s8 *, 0x75) = 0;
    M2C_FIELD(lbl_8038614C, f32 *, 0x70) = (f32) lbl_803891B0;
    M2C_FIELD(lbl_8038614C, s32 *, 0x40) = 0;
    M2C_FIELD(lbl_8038614C, s32 *, 0x44) = -1;
    M2C_FIELD(lbl_8038614C, s8 *, 0x74) = 0;
    M2C_FIELD(lbl_8038614C, s32 *, 0x34) = 1;
    return 0;
}
