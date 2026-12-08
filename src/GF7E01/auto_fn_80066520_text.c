#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2CD0;
extern s16 lbl_80385D80;
extern s32 lbl_80385D88;
extern f32 lbl_80385D94;
extern s16 lbl_80385D98;
extern f32 lbl_80387DA4;
extern f32 lbl_80387DDC;

typedef struct {
    u32 f00; u32 f04; u32 f08; u32 f0C;
    u8 pad10[8]; s16 f18; u8 pad1A[6]; s16 f20; u8 pad22[2];
} Entry;
typedef struct { u8 pad0[8]; s8 f8; u8 pad9[7]; } E16;

void fn_80016560(u32, u32, s32);
f32 fn_8006673C(s32, u32, u32, u32, u32, f32);
void fn_80067098(s32, s32, void *);
void fn_80066F38(void *, s32);
void fn_80016388(u32, u32);

f32 fn_80066520(u32 arg0, u8 *arg1, u32 arg2, u32 arg3) {
    f32 var_f1;
    f32 var_f31;
    s16 *var_r26;
    u8 *base;
    s32 temp_r0;
    u8 *temp_r3;
    u8 *temp_r3_2;
    s32 var_r30;
    s32 temp_r4;
    s32 temp_r4_3;
    s32 var_r0_3;
    s32 var_r25;
    s32 var_r29;
    s32 var_r0;
    s32 var_r0_2;
    void *temp_r4_2;
    Entry *tab;
    E16 *arr;
    E16 *e;

    base = (u8 *)&lbl_802B2CD0;
    fn_80016560(3U, 1U, -0x800);
    var_f31 = lbl_80387DDC;
    var_r26 = (short *)(base + 0x55A0);
    var_r30 = -1;
    var_r29 = -1;
    var_r25 = 0;
    while (var_r25 < (s16) lbl_80385D80) {
        var_f1 = fn_8006673C((u32) *var_r26, arg0, 0U, arg2, arg3, var_f31);
        if (var_f1 > var_f31) {
            var_f31 = var_f1;
            var_r30 = *var_r26;
            var_r29 = lbl_80385D88;
        }
        var_r26 += 1;
        var_r25 += 1;
    }
    if (0 > var_r30) {
        var_f31 = lbl_80385D94;
    }
    if (arg1 != NULL) {
        M2C_FIELD(arg1, s16 *, 0) = var_r30;
        M2C_FIELD(arg1, s16 *, 4) = var_r29;
        tab = (Entry *) (base + 0xDA0);
        if ((var_r30 < 0) || (var_r30 >= 0x200) || (tab[var_r30].f00 == 0U)) {
            var_r0 = -1;
        } else {
            var_r0 = tab[var_r30].f20;
        }
        M2C_FIELD(arg1, s16 *, 2) = var_r0;
        if ((var_r30 < 0) || (var_r30 >= 0x200)) {
            var_r0_2 = lbl_80385D98;
        } else {
            temp_r0 = tab[var_r30].f18;
            if ((temp_r0 < 0) || (temp_r0 >= 0x2D0)) {
                var_r0_2 = lbl_80385D98;
            } else {
                temp_r4_2 = *(void **)(base + 0x260 + (temp_r0 * 4));
                if (temp_r4_2 == NULL) {
                    var_r0_2 = lbl_80385D98;
                } else if ((var_r29 < 0) || (var_r29 >= (s16) M2C_FIELD(temp_r4_2, s16 *, 0x20))) {
                    var_r0_2 = lbl_80385D98;
                } else {
                    arr = *(E16 **) ((u8 *) temp_r4_2 + 0x50);
                    e = &arr[var_r29];
                    var_r0_2 = e->f8;
                }
            }
        }
        M2C_FIELD(arg1, s16 *, 6) = var_r0_2;
        fn_80067098((s32) var_r30, (s32) var_r29, arg1 + 8);
        M2C_FIELD(arg1, f32 *, 0x14) = (f32) M2C_FIELD(arg0, f32 *, 0);
        M2C_FIELD(arg1, f32 *, 0x18) = var_f31;
        M2C_FIELD(arg1, f32 *, 0x1C) = (f32) M2C_FIELD(arg0, f32 *, 8);
        M2C_FIELD(arg1, f32 *, 0x2C) = (f32) lbl_80387DA4;
        fn_80066F38(arg1 + 0x20, (s32) var_r30);
        if ((var_r30 < 0) || (var_r30 >= 0x200) || (tab[var_r30].f00 == 0U)) {
            var_r0_3 = 0;
        } else {
            var_r0_3 = tab[var_r30].f0C;
        }
        M2C_FIELD(arg1, s32 *, 0x30) = var_r0_3;
    }
    fn_80016388(3U, 1U);
    return var_f31;
}