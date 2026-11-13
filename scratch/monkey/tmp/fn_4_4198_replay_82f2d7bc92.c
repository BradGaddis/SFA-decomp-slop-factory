#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_4_rodata_148;
__declspec(section ".data") extern const f32 lbl_4_rodata_170;
extern M2C_UNK lbl_8029A8B0;
extern M2C_UNK lbl_802A2B60;

typedef struct {
    s32 v[10];
} Cfg;

typedef struct {
    u32 *p;
    u32 *q;
    u32 *r;
} Ptrs;

void fn_4_4198(void *arg0) {
    Cfg cfg;
    Ptrs ptrs;
    u32 *temp_r25;
    s16 temp_r3_3;
    s16 var_r5;
    s32 temp_r3_2;
    s32 var_r28;
    u32 *temp_r3;
    u32 *temp_r3_4;

    var_r5 = 0;
    temp_r3 = M2C_FIELD(arg0, u32 **, 0x3C);
    if (temp_r3 != NULL) {
        if ((u32) *temp_r3 == (u32) M2C_FIELD(arg0, u32 *, 0x40)) {
            goto block_3;
        }
        M2C_FIELD(arg0, u32 **, 0x3C) = NULL;
    }
block_3:
    temp_r3_2 = M2C_FIELD((u8 *) &lbl_8029A8B0 + (M2C_FIELD(arg0, s16 *, 0x38) * 0x98), s32 *, 0x10);
    if (temp_r3_2 & 0x100) {
        var_r5 = 1;
    }
    if (temp_r3_2 & 0x200) {
        var_r5 = -1;
    }
    if (M2C_FIELD(arg0, u32 **, 0x3C) == NULL && var_r5 == 0) {
        var_r5 = 1;
    }
    if (var_r5 == 0) {
        return;
    }
    var_r28 = 0;
loop_12:
    M2C_FIELD(arg0, s16 *, 0x3A) = (s16) ((M2C_FIELD(arg0, s16 *, 0x3A) + var_r5) & 3);
    temp_r3_3 = M2C_FIELD(arg0, s16 *, 0x3A);
    if (M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 << temp_r3_3)) {
        M2C_FIELD(arg0, u32 **, 0x3C) = (unsigned int *) fn_8001DBB8((u32) temp_r3_3);
        temp_r3_4 = M2C_FIELD(arg0, u32 **, 0x3C);
        if (temp_r3_4 != NULL) {
            M2C_FIELD(arg0, u32 *, 0x40) = (u32) *temp_r3_4;
            temp_r25 = M2C_FIELD(arg0, u32 **, 0x3C);
            cfg = *(Cfg *) &lbl_4_rodata_148;
            ptrs.p = temp_r25;
            ptrs.q = (u32 *) ((u8 *) temp_r25 + 0x80);
            ptrs.r = (u32 *) ((u8 *) temp_r25 + 0x90);
            {
                const f32 *pcf = &lbl_4_rodata_170;
                fn_8003E14C((u32) M2C_FIELD(arg0, s16 *, 0x38), (u32) &cfg, (u32) &ptrs, *pcf, 0);
            }
            return;
        }
    }
    var_r28 += 1;
    if (var_r28 < 3) {
        goto loop_12;
    }
}
