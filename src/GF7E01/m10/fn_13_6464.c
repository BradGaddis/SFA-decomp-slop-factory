#include "types.h"

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;

typedef struct { u32 w0; u32 w1; } Pair;

typedef struct {
    s16 a;
    s16 b;
    f32 f;
    s16 c;
    s16 d;
} Ent;

typedef struct {
    u8 pad[0x20];
    Ent ent[1];
    u8 pad2[0x24];
    f32 f50;
    f32 f54;
} Data;
typedef signed int s32;

extern void fn_13_7070();
extern void fn_13_7154();

extern Data lbl_13_data_140;
extern u8 lbl_13_bss_450[];
extern u8 lbl_802B2900[];
extern s32 lbl_13_rodata_4E0[];
extern const f32 lbl_13_rodata_6A0;
extern const f32 lbl_13_rodata_6BC;
extern const f32 lbl_13_rodata_6E4;
extern const f32 lbl_13_rodata_70C;
extern const f32 lbl_13_rodata_718;
extern const f32 lbl_13_rodata_71C;
extern const f32 lbl_13_rodata_720;
extern f32 lbl_80385B08;

extern void fn_8015D214();
extern void fn_8015D25C();
extern void fn_8015EA1C();
extern void fn_8003CE84();
extern void fn_8003CFD0();
extern u8 *fn_8003D1D4();
extern void fn_8002010C();
extern void fn_8001F4C0();
extern void fn_800D335C();
extern void fn_800D2EF8();
extern void fn_800D18C8();
extern void fn_800D1780();
extern f32 fn_8015F068();
extern f32 fn_8015EFD0();
extern u32 fn_800203E4();

void fn_13_6464(u8 *self) {
    f32 f29;
    f32 f30;
    f32 f31;
    f32 f28;
    f32 ft;
    u8 *a;
    u8 *p;
    u8 *obj;
    s32 i;
    u8 *data;
    u8 *b;
    s32 *tbl;
    s32 n;

    data = (u8 *) &lbl_13_data_140;
    a = *(u8 **) (self + 0xC0);
    if (a == NULL || *(u32 *) a != *(u32 *) (self + 0xC4)) {
        a = NULL;
    }
    b = *(u8 **) lbl_13_bss_450;
    if (b == NULL || *(u32 *) b != *(u32 *) (lbl_13_bss_450 + 4)) {
        b = NULL;
    }
    if (a == NULL) {
        goto fail;
    }
    if (b == NULL) {
        goto fail;
    }
    *(f32 *) (self + 0x17C) = *(f32 *) (self + 0x17C) - lbl_80385B08;
    *(f32 *) (self + 0x80) = *(f32 *) (a + 0x80);
    *(f32 *) (self + 0x84) = *(f32 *) (a + 0x84);
    *(f32 *) (self + 0x88) = *(f32 *) (a + 0x88);
    *(u32 *) (self + 0x90) = *(u32 *) (a + 0x90);
    *(u32 *) (self + 0x94) = *(u32 *) (a + 0x94);
    *(u32 *) (self + 0x98) = *(u32 *) (a + 0x98);
    if (*(s8 *) (a + 0x223) == 0) {
        goto dispatch;
    }
    if (*(s32 *) (self + 0x34) > 3) {
        goto dispatch;
    }
    *(f32 *) (self + 0x17C) = lbl_13_rodata_6A0;
    *(s32 *) (self + 0x34) = 3;
dispatch:
    n = *(s32 *) (self + 0x34);
    if (n == 3) {
        goto case3;
    }
    if (n >= 3) {
        goto ge3;
    }
    if (n == 1) {
        goto case1;
    }
    if (n >= 1) {
        goto case2;
    }
    if (n >= 0) {
        goto case0;
    }
    goto fail;
ge3:
    if (n == 5) {
        goto case5;
    }
    if (n >= 5) {
        goto fail;
    }
    goto case4;
case0:
    *(f32 *) (self + 0x180) = *(f32 *) (self + 0x180) - lbl_80385B08;
    if (*(f32 *) (self + 0x180) > lbl_13_rodata_6A0) {
        goto done;
    }
    *(s32 *) (self + 0x34) = *(s32 *) (self + 0x34) + 1;
    goto done;
case1:
    tbl = lbl_13_rodata_4E0;
    p = self;
    n = 0;
loop1:
    f28 = lbl_13_rodata_718 * fn_8015F068(*tbl);
    ft = lbl_13_rodata_71C * fn_8015EFD0(*tbl);
    *(f32 *) (p + 0xD0) = f28;
    *(f32 *) (p + 0xD4) = ft;
    *(f32 *) (p + 0xD8) = lbl_13_rodata_720;
    n++;
    tbl++;
    p += 0xC;
    if (n < 6) {
        goto loop1;
    }
    p = self;
    i = 0;
loop2:
    obj = fn_8003D1D4(lbl_802B2900, self, -1, 0x400);
    if (obj == NULL) {
        goto obj_null;
    }
    fn_8002010C(obj, 4, 0xBF);
    *(void **) (obj + 0x20) = (void *) fn_13_7154;
    *(void **) (obj + 0x2C) = (void *) fn_13_7070;
    *(s8 *) (obj + 0xAC) = 2;
    *(s16 *) (obj + 0x168) = 0;
    *(s16 *) (obj + 0x16A) = i;
    *(s16 *) (obj + 0xF6) = 0x7E;
    *(u16 *) (obj + 0xC8) = *(u16 *) (obj + 0xC8) | 0xC000;
    *(f32 *) (obj + 0x150) = ((Data *) data)->f50;
    *(f32 *) (obj + 0x158) = ((Data *) data)->f54;
    fn_8001F4C0(obj, (u16) ((Data *) data)->ent[*(s16 *) (obj + 0x168)].c);
    *(s16 *) (obj + 0xE4) = 0;
    *(void **) (obj + 0x100) = self;
    if (self == NULL) {
        goto self_null;
    }
    *(u32 *) (obj + 0x104) = *(u32 *) self;
self_null:
    *(f32 *) (obj + 0x110) = *(f32 *) (self + 0x70);
    *(f32 *) (obj + 0x114) = *(f32 *) (self + 0x74);
    *(f32 *) (obj + 0x118) = *(f32 *) (self + 0x78);
    n = 0;
    do {
        *(s16 *) (obj + 0x178 + n * 2) = fn_800203E4(0x14) + 0x1AE;
        n++;
    } while (n < 3);
    {
        Pair t3;
        Pair t2;
        Pair t1;
        Pair t0;
        fn_800D335C(&t0, obj + 0x18C, obj, 0x25C, 0, 0, 0, 1, lbl_13_rodata_6BC);
        t1 = *(Pair *) (obj + 0x18C);
        fn_800D2EF8(&t1, obj + 0x40);
        t2 = *(Pair *) (obj + 0x18C);
        fn_800D18C8(&t2, 0x1633, 0, lbl_13_rodata_6BC);
        t3 = *(Pair *) (obj + 0x18C);
        fn_800D1780(&t3, 0xFF, 0xFF, 0xFF, 0x80, -1);
    }
obj_null:
    *(u8 **) (p + 0x184) = obj;
    if (obj == NULL) {
        goto store_null;
    }
    *(u32 *) (p + 0x188) = *(u32 *) obj;
store_null:
    i++;
    p += 8;
    if (i < 6) {
        goto loop2;
    }
    *(s32 *) (self + 0x34) = *(s32 *) (self + 0x34) + 1;
    *(f32 *) (self + 0x17C) = *(f32 *) (data + 0x20);
case2:
    if (!(*(f32 *) (self + 0x17C) <= lbl_13_rodata_6A0)) {
        goto done;
    }
    *(s8 *) (self + 0x168) = 2;
    *(s8 *) (self + 0x169) = 2;
    *(s8 *) (self + 0x16A) = 2;
    *(s8 *) (self + 0x16B) = 2;
    *(s8 *) (self + 0x16C) = 2;
    *(s8 *) (self + 0x16D) = 2;
    *(f32 *) (self + 0x17C) = lbl_13_rodata_6BC + ((Data *) data)->ent[0].f;
    *(s32 *) (self + 0x34) = *(s32 *) (self + 0x34) + 1;
    goto done;
case3:
    *(s8 *) (self + 0x168) = 0;
    *(s8 *) (self + 0x169) = 0;
    *(s8 *) (self + 0x16A) = 0;
    *(s8 *) (self + 0x16B) = 0;
    *(s8 *) (self + 0x16C) = 0;
    *(s8 *) (self + 0x16D) = 0;
    if (*(f32 *) (self + 0x17C) > lbl_13_rodata_6A0) {
        goto done;
    }
    *(s32 *) (self + 0x34) = *(s32 *) (self + 0x34) + 1;
case4:
    *(f32 *) (self + 0xD0) = lbl_13_rodata_6A0;
    *(f32 *) (self + 0xD4) = lbl_13_rodata_6E4;
    *(f32 *) (self + 0xD8) = lbl_13_rodata_70C;
    *(f32 *) (self + 0xDC) = lbl_13_rodata_6A0;
    *(f32 *) (self + 0xE0) = lbl_13_rodata_6E4;
    *(f32 *) (self + 0xE4) = lbl_13_rodata_70C;
    *(f32 *) (self + 0xE8) = lbl_13_rodata_6A0;
    *(f32 *) (self + 0xEC) = lbl_13_rodata_6E4;
    *(f32 *) (self + 0xF0) = lbl_13_rodata_70C;
    *(f32 *) (self + 0xF4) = lbl_13_rodata_6A0;
    *(f32 *) (self + 0xF8) = lbl_13_rodata_6E4;
    *(f32 *) (self + 0xFC) = lbl_13_rodata_70C;
    *(f32 *) (self + 0x100) = lbl_13_rodata_6A0;
    *(f32 *) (self + 0x104) = lbl_13_rodata_6E4;
    *(f32 *) (self + 0x108) = lbl_13_rodata_70C;
    *(f32 *) (self + 0x10C) = lbl_13_rodata_6A0;
    *(f32 *) (self + 0x110) = lbl_13_rodata_6E4;
    *(f32 *) (self + 0x114) = lbl_13_rodata_70C;
    *(f32 *) (self + 0x17C) = lbl_13_rodata_6BC;
    *(s32 *) (self + 0x34) = *(s32 *) (self + 0x34) + 1;
case5:
    if (!(*(f32 *) (self + 0x17C) <= lbl_13_rodata_6A0)) {
        goto done;
    }
    *(s32 *) (self + 0x34) = *(s32 *) (self + 0x34) + 1;
done:
    fn_8015D214(a + 0x40);
    fn_8015D25C(self + 0x40);
    i = 0;
    p = self;
    do {
        fn_8015EA1C(p + 0x120, p + 0xD0);
        i++;
        p += 0xC;
    } while (i < 6);
    return;
fail:
    fn_8003CE84(lbl_802B2900, self);
    fn_8003CFD0(lbl_802B2900, self);
}
