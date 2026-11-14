#include "types.h"

extern void fn_15_4950(...);
extern void fn_15_4958();
extern void fn_15_4984();
extern void fn_15_49CC();
extern void fn_15_4A50();
extern void fn_15_4C3C();
extern void fn_15_4D3C();
extern void fn_15_4D94();
extern void fn_15_4DDC();
extern u8 lbl_15_data_0;
extern const f32 lbl_15_rodata_C0;
extern const f32 lbl_15_rodata_EC[];
extern u8 lbl_802B2900;

extern void *fn_8003D1D4();
extern void fn_8002010C();
extern void fn_8001F4C0();
extern u32 fn_80067D2C();

void fn_15_46D4(s32 arg0, s8 arg1) {
    u16 __attribute__((aligned(16))) s0;
    u8 *base;
    u8 *obj;
    u8 *obj2;
    u8 *o;
    u32 *tbl;
    s32 __attribute__((aligned(16))) r0;
    s32 __attribute__((aligned(16))) off;

  tbl = (u32 *)(base + 0x114);
     base = &lbl_15_data_0;
    obj = (u8 *)fn_8003D1D4((s32)&lbl_802B2900, arg0, -1, 0x110);
    if (obj == NULL) {
        goto __attribute__((aligned(16))) end;
    }
    o = obj;
    fn_8002010C(o, 4, 0);
    fn_8001F4C0(o, 0x3E8);
    off = (arg1 * 4) & 0xC;
    *(u16 *)(o + 0xE4) = 0;
    *(u16 *)(o + 0xDC) = (u16)fn_80067D2C(*(u32 *)((u8 *)tbl + off), o, 0, o + 0x40, 0x1801);
    *(u16 *)(o + 0xC8) = *(u16 *)(o + 0xC8) | 0x2000;
    *(u32 *)(o + 0xC4) = (u32)&fn_15_4950;
    *(u8 *)(o + 0xCC) = 0x10;
    *(u32 *)(o + 0xA8) = *(u32 *)(base + 0x104 + off);
    *(f32 *)(o + 0x80) = lbl_15_rodata_C0;
    *(f32 *)(o + 0x84) = lbl_15_rodata_C0;
    *(f32 *)(o + 0x88) = lbl_15_rodata_C0;
    if (arg1 > 3) {
        *(u32 *)(o + 0x98) = 0x8000;
    }
    *(s32 *)(*(u32 *)(*(u32 *)(obj + 0x10) + 0x10) + 0x13C) += *(s16 *)(o + 0xDE);
    *(s32 *)(*(u32 *)(*(u32 *)(obj + 0x10) + 0x10) + 0x140) += *(s16 *)(o + 0xE0);
    *(f32 *)(o + 0x100) = *lbl_15_rodata_EC;
    *(u8 *)(o + 0x104) = (arg1 & 0xFF);
    *(u8 *)(o + 0x105) = 0;
    *(u8 *)(o + 0x106) = 0;
    *(u8 *)(o + 0x107) = 0;
    *(u8 *)(o + 0x108) = 0;
    *(u8 *)(o + 0x109) = 0;
    *(u8 *)(o + 0x10A) = 0;
    obj2 = (u8 *)fn_8003D1D4((s32)&lbl_802B2900, (s32)obj, -1, 0x110);
    if (obj2 != 0) {
        fn_8002010C(obj2, 4, *(u32 *)(base + 0xD4 + off));
        *(u16 *)(obj2 + 0xE4) = 0;
        *(u32 *)(obj2 + 0xC4) = (u32)&fn_15_4C3C;
        *(u32 *)(obj2 + 0xA8) = 0;
        *(f32 *)(obj2 + 0x80) = *(f32 *)(base + 0xC4 + off);
        *(f32 *)(obj2 + 0x84) = lbl_15_rodata_C0;
        *(f32 *)(obj2 + 0x88) = lbl_15_rodata_C0;
        *(u32 *)(obj2 + 0x98) = 0;
        *(u32 *)(obj2 + 0x94) = 0;
        *(u32 *)(obj2 + 0x90) = 0;
        *(u8 *)(obj2 + 0xB0) = *(u8 *)(obj2 + 0xB0) | 0x80;
        *(u32 *)(obj2 + 0x100) = 0;
        r0 = (*(u32 **)(obj2 + 0x100) != 0) ? **(s32 **)(obj2 + 0x100) : -1;
        *(s32 *)(obj2 + 0x104) = r0;
        *(u32 *)(obj2 + 0x108) = 0;
        r0 = (*(u32 **)(obj2 + 0x108) != 0) ? **(s32 **)(obj2 + 0x108) : -1;
        *(s32 *)(obj2 + 0x10C) = r0;
        *(u32 *)(obj2 + 0x20) = (u32)&fn_15_4DDC;
        *(u32 *)(obj2 + 0x24) = (u32)&fn_15_4D94;
        *(u32 *)(obj2 + 0x2C) = 0;
        *(u32 *)(obj2 + 0x28) = (u32)&fn_15_4D3C;
        *(u16 *)(obj2 + 6) = *(u16 *)(obj2 + 6) & 0xFFFE;
    }
    *(u32 *)(obj + 0x20) = (u32)&fn_15_4A50;
    *(u32 *)(obj + 0x24) = (u32)&fn_15_49CC;
    *(u32 *)(obj + 0x2C) = (u32)&fn_15_4984;
    *(u32 *)(obj + 0x28) = (u32)&fn_15_4958;
end:
    return;
}
