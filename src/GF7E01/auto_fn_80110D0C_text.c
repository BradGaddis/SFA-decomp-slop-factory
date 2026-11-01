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
M2C_UNK fn_80019808(M2C_UNK, void *, void *);       /* extern */
M2C_UNK fn_80019898(M2C_UNK, M2C_UNK);              /* extern */
M2C_UNK fn_800198B8();                              /* extern */
M2C_UNK fn_80019A1C(M2C_UNK);                       /* extern */
M2C_UNK fn_80019B90();                              /* extern */
M2C_UNK fn_80019BE0();                              /* extern */
M2C_UNK fn_80019C50(void *);                        /* extern */
f32 fn_80070990(s32, void *, f32);                  /* extern */
M2C_UNK fn_80124254();                              /* extern */
M2C_UNK fn_8012427C(void *, void *);                /* extern */
M2C_UNK fn_8015D214(void *);                        /* extern */
M2C_UNK fn_8015D2A4(s16);                           /* extern */
M2C_UNK fn_8015D484(s32);                        /* extern */
M2C_UNK fn_8015D660(s16);                           /* extern */
M2C_UNK fn_801621B0(s32, f32);                      /* extern */
extern f32 lbl_8038A34C;
extern f32 lbl_8038A360;

void fn_80110D0C(u8 *arg0) {
    M2C_UNK (*temp_r12_122)(void *);
    f32 temp_f0_57;
    f32 var_f31_56;

    if ( M2C_FIELD(arg0, u8 *, 0x1FC) == 0) {
        var_f31_56 = fn_80070990(M2C_FIELD(arg0, s32 *, 0xA8), arg0 + 0x40, lbl_8038A360);
        temp_f0_57 = M2C_FIELD(arg0, f32 *, 0x184);
        if (temp_f0_57 < var_f31_56) {
            var_f31_56 = temp_f0_57;
        }
        if (lbl_8038A34C == var_f31_56) {
            M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) & 0xFFFFFEFF);
            return;
        }
        M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) | 0x100);
        if (M2C_FIELD(arg0, u16 *, 0x100) & 0x1000) {
            fn_8015D214(arg0 + 0x40);
            ((s32 (*)())fn_8015D484)(M2C_FIELD(arg0, s32 *, 0x1F8));
            fn_80019BE0();
            fn_80019A1C(0);
            fn_80019A1C(1);
            if (lbl_8038A34C == M2C_FIELD(arg0, f32 *, 0xE8)) {
                fn_80019C50(arg0 + 0x190);
                fn_80019808(0, arg0 + 0x1B8, arg0 + 0x1A0);
                fn_80019898(0, 1);
            } else {
                fn_8012427C(arg0 + 0xE8, arg0 + 0x70);
            }
            if (M2C_FIELD(arg0, s16 *, 0x1DC) != 0) {
                fn_8015D2A4(M2C_FIELD(arg0, s16 *, 0x1DC));
            }
            if (M2C_FIELD(arg0, s16 *, 0x1DE) != 0) {
                fn_8015D484(M2C_FIELD(arg0, s16 *, 0x1DE));
            }
            if (M2C_FIELD(arg0, s16 *, 0x1E0) != 0) {
                fn_8015D660(M2C_FIELD(arg0, s16 *, 0x1E0));
            }
            fn_801621B0(M2C_FIELD(arg0, s32 *, 0xA8), var_f31_56);
            temp_r12_122 = M2C_FIELD(arg0, M2C_UNK (**)(void *), 0x1D8);
            if (temp_r12_122 != NULL) {
                temp_r12_122(arg0);
            }
            fn_80124254();
            fn_800198B8();
            fn_800198B8();
            fn_80019B90();
        }
    }
}
