#include "types.h"

typedef struct Glob {
    u8 pad00[0x50];
    u32 f50;
    u8 pad54[0x8a - 0x54];
    s8 f8a;
    s8 f8b;
    u8 pad8c[0xa8 - 0x8c];
    f32 fa8;
    f32 fac;
    u8 padb0[0xb8 - 0xb0];
    s32 fb8;
    u8 padbc[0x120 - 0xbc];
    u32 f120;
} Glob;

typedef struct Tbl12 {
    u8 pad0[4];
    u32 f4;
    u32 pad8;
} Tbl12;

extern Glob *lbl_80386040;
extern Tbl12 lbl_8024923C[];
extern const f32 lbl_80388E88;
extern const f32 lbl_80388E8C;
extern const f32 lbl_80388EE4;
extern const f32 lbl_80388EE8;

extern void fn_80160D18(u32, f32, f32);
extern void fn_8015CD34(void);
extern void fn_8015D974(void *);
extern f32 fn_800C3D54(u32);
extern u32 fn_801EFB1C(f32);
extern f32 fn_8015F068(u32);
extern void fn_801622C8(f32, u32, s32, void *, void *, u32, u32);
extern void fn_8015CD98(void);
extern void fn_80162108(u32);
extern void fn_800A2CDC(u32);

void fn_800AA8A4(s32 arg0, u8 *arg1, s32 arg2, f32 farg0, f32 farg1) {
    s32 codes[16];
    f32 values[16];
    f32 var_f1;
    u32 temp;
    u8 *p;

    fn_80160D18(0, lbl_80388E88, lbl_80388E88);

    switch (arg0) {
    case 0x1F67:
        if (arg2 == 0) {
            fn_8015CD34();
            fn_8015D974(arg1 + 0x1C0);
            codes[0] = 0x1F66;
            temp = lbl_8024923C[lbl_80386040->f8a].f4;
            if (temp != 0) {
                p = (u8 *) temp;
                p = p + lbl_80386040->fb8 * 4;
                if (p[-2] == 1) {
                    var_f1 = fn_800C3D54(lbl_80386040->f50);
                } else {
                    var_f1 = lbl_80388E88;
                }
                values[0] = var_f1;
            } else {
                values[0] = fn_8015F068((fn_801EFB1C(lbl_80386040->fa8) % 30u << 16) / 30u);
            }
            fn_801622C8(lbl_80388E8C, 0x1F65U, 1, &codes[0], &values[0], 0, 0);
            fn_8015CD98();
        }
        if (arg2 == 1 || arg2 == 2) {
            if (lbl_80386040->f8b == 8) {
                if (lbl_80386040->fac + lbl_80386040->fa8 > lbl_80388EE4) {
                    goto block_26;
                }
            }
            if (lbl_80386040->f8b == 0xD) {
                if (lbl_80386040->f120 >= 5U) {
                    goto block_26;
                }
            }
            if (lbl_80386040->f8b == 0x11) {
                if (lbl_80386040->f120 >= 5U) {
                    goto block_26;
                }
            }
            if (lbl_80386040->f8b == 0x18) {
                if (lbl_80386040->fac + lbl_80386040->fa8 >= lbl_80388EE8) {
                    goto block_26;
                }
            }
            break;
        block_26:
            fn_8015CD34();
            fn_8015D974(arg1 + 0x600);
            if (arg2 == 1) {
                fn_80162108(0x1FA2U);
            } else {
                fn_800A2CDC(0x1FA2U);
            }
            fn_8015CD98();
        }
        break;
    case 0x71C:
        if (arg2 == 0) {
            fn_8015CD34();
            fn_8015D974(arg1 + 0x1C0);
            codes[0] = 0x71B;
            temp = lbl_8024923C[lbl_80386040->f8a].f4;
            if (temp != 0) {
                p = (u8 *) temp;
                p = p + lbl_80386040->fb8 * 4;
                if (p[-2] == 2) {
                    var_f1 = fn_800C3D54(lbl_80386040->f50);
                } else {
                    var_f1 = lbl_80388E88;
                }
                values[0] = var_f1;
            } else {
                values[0] = fn_8015F068((fn_801EFB1C(lbl_80386040->fa8) % 30u << 16) / 30u);
            }
            fn_801622C8(lbl_80388E8C, 0x71AU, 1, &codes[0], &values[0], 0, 0);
            fn_8015CD98();
        }
        break;
    case 0x25A:
        if (arg2 == 0) {
            fn_8015CD34();
            fn_8015D974(arg1 + 0x1C0);
            codes[0] = 0x259;
            temp = lbl_8024923C[lbl_80386040->f8a].f4;
            if (temp != 0) {
                p = (u8 *) temp;
                p = p + lbl_80386040->fb8 * 4;
                if (p[-2] == 3) {
                    var_f1 = fn_800C3D54(lbl_80386040->f50);
                } else {
                    var_f1 = lbl_80388E88;
                }
                values[0] = var_f1;
            } else {
                values[0] = fn_8015F068((fn_801EFB1C(lbl_80386040->fa8) % 30u << 16) / 30u);
            }
            fn_801622C8(lbl_80388E8C, 0x258U, 1, &codes[0], &values[0], 0, 0);
            fn_8015CD98();
        }
        break;
    case 0x1F95:
        if (arg2 == 0) {
            fn_8015CD34();
            fn_8015D974(arg1 + 0x1C0);
            codes[0] = 0x1F94;
            temp = lbl_8024923C[lbl_80386040->f8a].f4;
            if (temp != 0) {
                p = (u8 *) temp;
                p = p + lbl_80386040->fb8 * 4;
                if (p[-2] == 4) {
                    var_f1 = fn_800C3D54(lbl_80386040->f50);
                } else {
                    var_f1 = lbl_80388E88;
                }
                values[0] = var_f1;
            } else {
                values[0] = fn_8015F068((fn_801EFB1C(lbl_80386040->fa8) % 30u << 16) / 30u);
            }
            fn_801622C8(lbl_80388E8C, 0x1F93U, 1, &codes[0], &values[0], 0, 0);
            fn_8015CD98();
        }
        break;
    }
}
