#include "types.h"

typedef struct {
    s16 a, b, c;
} Tri3;

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    s16 unk00[17];
    u8 unk22;
    u8 unk23;
    u8 unk24;
} Tbl17;

typedef struct {
    u8 pad000[0x40];
    u8 unk40[0x40];
    f32 unk80;
    f32 unk84;
    f32 unk88;
    u8 pad8C[4];
    u32 unk90;
    u32 unk94;
    u32 unk98;
} Src;

typedef struct Res Res;

struct Res {
    u8 pad000[6];
    u16 unk06;
    u8 pad008[0xDF];
    u8 unkE7;
    u8 unkE8;
    u8 unkE9;
    u8 pad0EA[0x16];
    void *unk100;
    u8 pad104[0xF6];
    s8 unk1FA;
    u8 pad1FB[3];
    u8 unk1FE;
    u8 unk1FF;
    u8 unk200;
    u8 unk201;
    u8 pad202[0x14];
    u8 unk216;
    u8 pad217[3];
    s16 unk21A[17];
    u8 pad23C[0x14];
    f32 unk250;
    u8 pad254[0xD8];
    void *unk32C;
    u8 unk330[0x30];
    u16 unk360;
    u16 unk362;
    u8 pad364[0x3C];
    u8 unk3A0;
    u8 unk3A1;
};

typedef u32 AlignedBuf[16] __attribute__((aligned(16)));

extern s8 lbl_80385EB1;
extern Tbl17 lbl_802BF8B8;
extern const f32 lbl_80388178;
extern const f32 lbl_803881A0;

extern void fn_80014E84(void *, void *, s32, void *);
extern void fn_800148BC(void *, void *, void *);
extern void fn_80014A04(void *, void *, s32, void *);
extern u32 fn_800797EC(u32, u32, u32, void *, void *, Src *);
extern void fn_8008436C(Res *, s32, void *);
extern void fn_80084D5C(Res *, s32, s32);
extern void fn_80094D18(void *, s32);
extern void fn_80040EFC(u32, Res *, f32);
extern void fn_8003E69C(s32, s32, s32, f32);

Res *fn_80079250(u32 a0, u32 a1, u32 a2, void *a3, void *a4, Src *a5) {
AlignedBuf buf;
Tri3 tri;
Vec3 pos;
Res *res;
s32 i;

    if (a5 != NULL) {
        pos.x = a5->unk80;
        pos.y = a5->unk84;
        pos.z = a5->unk88;
        tri.a = (s16) a5->unk90;
        tri.b = (s16) a5->unk94;
        tri.c = (s16) a5->unk98;
        fn_80014E84(a5->unk40, &tri, 4, &pos);
        fn_80014E84(buf, a4, 4, a3);
        fn_800148BC(buf, buf, a5->unk40);
        tri.a = 0;
        tri.b = 0;
        tri.c = 0;
        fn_80014A04(buf, &tri, 4, &pos);
    } else {
        return NULL;
    }
    res = (Res *) fn_800797EC(a0, a1, a2, &pos, &tri, a5);
    if (res != NULL) {
        if (res->unk100 != NULL) {
            res->unk1FE = 7;
            res->unk1FF = 2;
            res->unk216 = 1;
            fn_8008436C(res, 2, res->unk100);
            if (lbl_80385EB1 != 0) {
                if (res->unk1FA == 0) {
                    for (i = 0; i < 0x11; i++) {
                        res->unk21A[i] = lbl_802BF8B8.unk00[i];
                    }
                    res->unkE7 = lbl_802BF8B8.unk22;
                    res->unkE8 = lbl_802BF8B8.unk23;
                    res->unkE9 = lbl_802BF8B8.unk24;
                    fn_80084D5C(res, 3, 0);
                }
            }
            fn_80084D5C(res, 3, -1);
            res->unk201 = 3;
            res->unk200 = 3;
            fn_80094D18(res->unk32C, 0x24);
            fn_80094D18(res->unk330, 0x24);
            res->unk360 = 0x24;
            res->unk362 = 0x24;
            fn_80040EFC(a1, res, lbl_80388178);
            res->unk3A1 = res->unk3A0;
            fn_8003E69C(res->unk1FA, 2, 6, lbl_80388178);
            res->unk3A0 = 2;
            res->unk250 = lbl_803881A0;
        }
    }
    return res;
}
