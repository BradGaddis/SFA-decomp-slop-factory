#include "types.h"

void fn_8002010C(void *, s32, s32);
f32 fn_80020650(void *, void *);
s32 fn_800203E4(s32);
u8 *fn_8001DB04(s32);
u8 *fn_8003D1D4(void *, void *, s32, u32);
void fn_8015D214(void *);
void fn_8015D484(u32);
void fn_8015D2A4(u32);
void fn_8015EA1C(void *, void *);
void fn_8015EAE8(void *, void *);
void fn_80026DFC(void *, void *, void *, s32, void *);
void fn_16_1848(void);

extern u8 lbl_16_data_0[];
extern u8 lbl_802B2900[];
extern u8 lbl_80223470[];
extern const f32 lbl_80385B08;
extern const f32 lbl_16_rodata_23C;
extern const f32 lbl_16_rodata_26C;
extern const f32 lbl_16_rodata_294;
extern const f32 lbl_16_rodata_2A4;
extern const f32 lbl_16_rodata_2A8;

void fn_16_18A4(u8 *arg0) {
    f32 v10[3] __attribute__((aligned(16)));
    f32 v20[3] __attribute__((aligned(16)));
    u8 *data;
    u8 *obj;
    u8 *p;
    u8 *row;
    u8 *q;
    s32 idx;
    s32 i;
    s32 hits;
    s32 tmp;
    f32 f;

    data = lbl_16_data_0;
    obj = *(u8 **)(arg0 + 0xCC);
    if (obj != 0) {
        if (*(u32 *)obj == *(u32 *)(arg0 + 0xD0)) {
            goto valid;
        }
    }
    obj = 0;
valid:
    if (obj == 0) {
        return;
    }
    if (*(s32 *)(obj + 0x34) != 2) {
        return;
    }
    if (*(f32 *)(obj + 0x39C) < *(f32 *)(data + 0x234)) {
        return;
    }
    if (*(s16 *)(obj + 0xDE) <= 0) {
        return;
    }
    if (*(s32 *)(arg0 + 0xC8) > 0) {
        goto use;
    }
    if (*(s8 *)(obj + 0x33D) == 0) {
        goto pick;
    }
    *(f32 *)(arg0 + 0xC0) = *(f32 *)(arg0 + 0xC0) - lbl_80385B08;
    if (*(f32 *)(arg0 + 0xC0) <= lbl_16_rodata_23C) {
        *(s32 *)(arg0 + 0xC8) = (s32) * (f32 *)(data + 0x23C);
        *(s32 *)(arg0 + 0xD4) = -1;
        *(f32 *)(arg0 + 0xC4) = lbl_16_rodata_26C;
    }
    return;
pick:
    {
    *(s32 *)(arg0 + 0xC8) = 0x14;
    f = lbl_16_rodata_2A4;
    hits = 0;
    i = 0;
    row = data + 0x3F4;
    do {
        if (fn_80020650(row, arg0 + 0x70) >= f) {
            hits++;
        }
        i++;
        row += 0xC;
    } while ((i < 7) && (data != 0));
    if (hits <= 0) {
        *(s32 *)(arg0 + 0xD4) = 0;
    } else {
        *(s32 *)(arg0 + 0xD4) = fn_800203E4(hits - 1);
    }
    *(f32 *)(arg0 + 0xC4) = lbl_16_rodata_2A8;
    return;
    }
use:
    *(f32 *)(arg0 + 0xC0) = *(f32 *)(arg0 + 0xC0) - lbl_80385B08;
    if (*(f32 *)(arg0 + 0xC0) > lbl_16_rodata_23C) {
        return;
    }
    p = fn_8001DB04(0);
    if ((*(s32 *)(arg0 + 0xD4) >= 0) && ((u32) * (s32 *)(arg0 + 0xD4) < 7)) {
        idx = *(s32 *)(arg0 + 0xD4);
        row = data + 0x3F4 + idx * 0xC;
        q = (u8 *)fn_8003D1D4(lbl_802B2900, obj, -1, 0x400);
        if (q != 0) {
            fn_8002010C(q, 2, 2);
            *(u32 *)(q + 0x20) = (u32)fn_16_1848;
            *(u32 *)(q + 0x2C) = 0;
            *(f32 *)(q + 0x80) = *(f32 *)(row + 0);
            *(f32 *)(q + 0x84) = *(f32 *)(row + 4);
            *(f32 *)(q + 0x88) = *(f32 *)(row + 8);
            *(f32 *)(q + 0xE0) = lbl_16_rodata_294;
            *(u16 *)(q + 0xC8) = *(u16 *)(q + 0xC8) | 0x100;
            *(u32 *)(q + 0xC4) = 0;
        }
    }
    p = q;
    if (p == 0) {
        return;
    }
    tmp = *(s32 *)(arg0 + 0xC8) << 13;
    fn_8015D214(arg0 + 0x40);
    fn_8015D484(tmp);
    fn_8015EA1C(v20, data + 0x1D8 + (4 - *(s32 *)(arg0 + 0xC8) / 8) * 0xC);
    fn_8015D2A4(0x2000);
    fn_8015EAE8(v10, lbl_80223470);
    fn_80026DFC(arg0, v20, v10, 0x60, p);
    *(s32 *)(arg0 + 0xC8) = *(s32 *)(arg0 + 0xC8) - 1;
    if (*(s32 *)(arg0 + 0xC8) > 0) {
        *(f32 *)(arg0 + 0xC0) = *(f32 *)(arg0 + 0xC4);
    } else {
        *(f32 *)(arg0 + 0xC0) = lbl_16_rodata_294;
    }
}
