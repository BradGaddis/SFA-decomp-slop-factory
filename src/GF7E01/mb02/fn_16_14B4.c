#include "types.h"

typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef struct Vec4 { f32 x, y, z, w; } Vec4;
typedef struct Pair { u32 a, b; } Pair;
typedef struct Bit8 { u8 f0 : 1; u8 rest : 7; } Bit8;

typedef struct Actor {
    u8 pad0[0x10];
    s32 unk10;
    u8 pad14[0x24];
    Vec3 pos[40];
    f32 timer;
    u8 *unk21C;
    u32 unk220;
    f32 unk224;
} Actor;

typedef struct Thing {
    u8 pad0[0x40];
    u8 unk40[0x9E];
    s16 unkDE;
    u8 padE0[0x248];
    f32 unk328;
    u8 pad32C[0x14];
    s8 unk340;
    u8 pad341[0x4F];
    u8 unk390[0x10];
} Thing;

typedef struct Spawn {
    u8 pad0[0x20];
    u8 *unk20;
    u8 *unk24;
    u8 *unk28;
    u8 pad2C[0x14];
    u8 unk40[0x30];
    u8 unk70[0x10];
    f32 x80;
    f32 x84;
    f32 x88;
    u8 pad8C[0x24];
    Bit8 flags;
    u8 padB1[0xF];
    Vec3 vec[40];
    f32 x2A0;
    u8 *x2A4;
    u32 x2A8;
    Pair x2AC;
    s32 count;
    u8 *x2B8;
} Spawn;

typedef struct Data {
    u8 pad0[0x21C];
    f32 x21C;
    f32 x220;
    f32 x224;
} Data;

extern f32 fn_80020650(Vec3 *, Vec4 *);
extern void fn_16_12B8();
extern void fn_16_13F0();
extern void fn_16_1430();
extern void fn_8015D214(u8 *);
extern void fn_8015DE64();
extern void fn_8015EA1C(Vec4 *, u8 *);
extern u8 *fn_8003D1D4(u8 *, s32, s32, s32);
extern void fn_8002010C(u8 *, s32, s32);
extern void fn_800D335C(Pair *, void *, void *, s32, s32, s32, s32, s32, f32);
extern void fn_800D2EF8(Pair *, u8 *);
extern void fn_800D1B50(Pair *, s32, Vec3 *, s32, s32);
extern u8 *fn_8009145C(s32, u8 *, s32, s32, f32, f32);
extern Data lbl_16_data_0;
extern f32 lbl_16_rodata_23C;
extern f32 lbl_16_rodata_244;
extern f32 lbl_16_rodata_260;
extern f32 lbl_16_rodata_294;
extern u8 lbl_802B2900[];
extern f32 lbl_80385B08;

void fn_16_14B4(Actor *arg0) {
    s8 sel[40] __attribute__((aligned(16)));
    Vec4 vown __attribute__((aligned(16)));
    Pair v20;
    Pair v18;
    Pair v10;
    Data *data;
    u8 *walk;
    Thing *p;
    Spawn *q;
    Spawn *o;
    s8 *selp;
    s32 i;
    s32 j;
    s32 found;

    data = &lbl_16_data_0;
    walk = (u8 *)arg0;
    p = (Thing *)arg0->unk21C;
    if (p != NULL && *(u32 *)p == arg0->unk220) {
    } else {
        p = NULL;
    }
    if (p != NULL && p->unkDE > 0) {
        if (p->unk340 == 0) {
            arg0->timer = data->x220;
            return;
        }
        arg0->timer = arg0->timer - lbl_80385B08;
        if (arg0->timer > lbl_16_rodata_23C) {
            return;
        }
        fn_8015D214((u8 *)p + 0x40);
        fn_8015DE64();
        fn_8015EA1C(&vown, p->unk390);
        selp = sel;
        found = 0;
        for (i = 0; i < 40; i++) {
            if (fn_80020650((Vec3 *)(walk + 0x38), &vown) <= data->x21C) {
                q = (Spawn *)fn_8003D1D4(lbl_802B2900, arg0->unk10, -1, 0x400);
                if (q != NULL) {
                    fn_8002010C((u8 *)q, 1, -1);
                    q->unk20 = (u8 *)fn_16_12B8;
                    *(s32 *)((u8 *)q + 0xA8) = 0x1921;
                    q->flags.f0 = 1;
                    q->x80 = *(f32 *)(walk + 0x38);
                    q->x84 = *(f32 *)(walk + 0x3C);
                    q->x88 = *(f32 *)(walk + 0x40);
                    *(f32 *)((u8 *)q + 0xC0) = data->x224;
                }
                found++;
                *selp = 1;
            } else {
                *selp = 0;
            }
            selp++;
            walk += 0xC;
        }
        if (found > 0) {
            o = (Spawn *)fn_8003D1D4(lbl_802B2900, (s32)p, -1, 0x400);
            if (o != NULL) {
                fn_8002010C((u8 *)o, 1, 0);
                o->unk20 = (u8 *)fn_16_1430;
                o->unk28 = (u8 *)fn_16_13F0;
                o->flags.f0 = 1;
                o->x84 = lbl_16_rodata_294;
                o->x2A4 = (u8 *)p;
                if (p != NULL) {
                    o->x2A8 = *(u32 *)p;
                }
                o->count = 0;
                for (j = 0; j < 40; j++) {
                    if (sel[j] != 0) {
                        Vec3 *dst = &o->vec[o->count];
                        dst->x = arg0->pos[j].x;
                        dst->y = arg0->pos[j].y;
                        dst->z = arg0->pos[j].z;
                        o->count += 1;
                    }
                }
                if (o->count > 0) {
                    fn_800D335C(&v10, (u8 *)o + 0x2AC, o, 0xBB, 0, 0, 0, 1, lbl_16_rodata_294);
                    v18 = *(Pair *)((u8 *)o + 0x2AC);
                    fn_800D2EF8(&v18, (u8 *)o + 0x40);
                    v20 = *(Pair *)((u8 *)o + 0x2AC);
                    fn_800D1B50(&v20, o->count, o->vec, 0, 0);
                }
                o->x2A0 = data->x224;
                o->x2B8 = fn_8009145C(0x5C, (u8 *)o + 0x70, 0, 0, lbl_16_rodata_244, lbl_16_rodata_23C);
            }
            arg0->timer = data->x220;
            p->unk328 = lbl_16_rodata_260;
            return;
        }
        arg0->timer = lbl_16_rodata_244;
    }
}
