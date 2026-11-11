#include "types.h"

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern u32 fn_80191538(s32);

__declspec(section ".data") extern M2C_UNK lbl_80295F00;
extern u32 lbl_80386B40;

void fn_801918BC(u32 arg0) {
    u8 *base;
    s32 *fld;
    s32 v;
    u32 mode;
    s32 var_r4;
    s32 var_r9;
    s32 var_r10;
    s32 var_r11;

    base = (u8 *)&lbl_80295F00;
    fld = (s32 *)arg0;
    v = fld[5];
    if ((v > 0x7F) || (v < -0x7F)) {
        fld[5] = fn_80191538(v);
    }
    v = fld[6];
    if ((v > 0x7F) || (v < -0x7F)) {
        fld[6] = fn_80191538(v);
    }
    mode = lbl_80386B40;
    if ((mode == 3) || (mode == 2)) {
        s32 t = fld[5];
        u16 *tab = (u16 *)(base + 0xD8C);
        var_r9 = tab[t + 0x7F];
        var_r4 = tab[(t + 0x13F) % 256];
        var_r10 = 0x7F - var_r4;
        var_r11 = 0x7F - var_r9;
    } else if (fld[5] >= 0) {
        var_r9 = fld[6];
        var_r10 = 0x7F - fld[5];
        var_r4 = fld[5];
        var_r11 = 0x7F - var_r9;
    } else {
        var_r4 = -fld[5];
        var_r10 = 0x7F - var_r4;
        var_r9 = *(u16 *)(base + (var_r4 * 2) + 0xD8C) * 2;
        if (var_r9 < 0) {
            var_r9 = 0;
        }
        if (var_r9 > 0x7F) {
            var_r9 = 0x7F;
        }
        var_r11 = 0x7F - var_r9;
    }
    if (fld[9] != 0) {
        var_r9 = 0x7F;
        var_r11 = 0;
    }
    if (mode == 3) {
        s16 *t4 = (s16 *)(base + 0x400);
        s16 *t5 = (s16 *)(base + 0x500);
        fld[10] = t4[var_r4];
        fld[11] = t4[var_r10];
        fld[12] = t4[var_r11];
        fld[13] = t4[var_r9];
        fld[14] = t5[var_r10];
        fld[15] = t5[var_r4];
    } else {
        u32 *t2 = (u32 *)(base + 0x200);
        fld[10] = t2[var_r4];
        fld[11] = t2[var_r10];
        fld[12] = t2[var_r11];
        fld[13] = t2[var_r9];
    }
}
