#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    s16 a, b, c;
} Tri3;

typedef struct {
    u8 pad000[0x248];
    Vec3 v4[4];
    Tri3 t4[4];
    Vec3 v3[3];
    Tri3 t3[3];
} ResTable;

typedef struct {
    u8 pad000[0x10D];
    u8 unk10D;
    u8 pad10E[0x46];
    u8 unk154;
    u8 pad155;
    u8 unk156;
    u8 pad157[0x41];
    f32 unk198;
    u8 pad19C[4];
    f32 unk1A0;
} Player;

typedef struct Task Task;

struct Task {
    u8 pad00[0x10];
    Player *ply;
    u8 pad14[0x20];
    s32 unk34;
    u8 pad38[0x308];
    u32 *unk340;
    u32 unk344;
    Vec3 pos[4];
    Tri3 tri[4];
    u8 *ptr[4];
};

typedef struct {
    void *unk0;
    s32 unk4;
} Pair;

typedef struct {
    u8 a, b, c, level;
} Cmd;

extern ResTable lbl_80227558;
extern u32 lbl_80387750;
extern f32 lbl_8038775C;
extern f32 lbl_80387764;
extern f32 lbl_8038776C;
extern f32 lbl_80387798;
extern f32 lbl_8038779C;

extern void fn_800D335C(void *, void *, Task *, s32, s32, s32, s32, s32, f32);
extern void fn_800D1680(Pair *, s32, f32);
extern void fn_800D1AC8(Pair *, s32, Vec3 *, Tri3 *, s32, u8 **, s32, s32);
extern void fn_800D1834(Pair *, Cmd *, s32);

void fn_800490CC(Task *arg0) {
    u32 obuf[2];
    Cmd cmd;
    Vec3 *srcPos;
    s32 i;
    Pair p3;
    f32 f;
    s32 t;
    u8 ok;
    s32 n;
    Tri3 *srcTri;
    Player *ply;
    ResTable *tbl;
    f32 f2;
    Pair p2;
    Cmd out;
    Pair p1;

    ply = arg0->ply;
    tbl = &lbl_80227558;
    t = ply->unk154;
    if (t == 2) {
        f = lbl_80387764;
        n = 3;
    } else {
        n = 4;
        f = lbl_80387798;
    }
    if (arg0->unk34 == 0) {
        if (t == 2) {
            srcPos = tbl->v3;
            srcTri = tbl->t3;
        } else {
            srcPos = tbl->v4;
            srcTri = tbl->t4;
        }
        arg0->unk340 = NULL;
        arg0->unk344 = (arg0->unk340 != NULL) ? *arg0->unk340 : -1;
        for (i = 0; i < n; i++) {
            arg0->pos[i].x = srcPos[i].x;
            arg0->pos[i].y = srcPos[i].y;
            arg0->pos[i].z = srcPos[i].z;
            arg0->tri[i].a = srcTri[i].a;
            arg0->tri[i].b = srcTri[i].b;
            arg0->tri[i].c = srcTri[i].c;
            arg0->ptr[i] = (u8 *) arg0 + 0x40 + i * 0x80;
        }
        arg0->unk34 = arg0->unk34 + 1;
    }
    if ((ply->unk10D & 1) == 0) {
        return;
    }
    f2 = ply->unk1A0 * ply->unk198;
    if (ply->unk156 == 0) {
        f2 = lbl_8038775C;
    }
    cmd = *(Cmd *) &lbl_80387750;
    cmd.level = (u8) (s32) (lbl_8038776C * f2);
    ok = 0;
    if ((arg0->unk340 != NULL) && (*arg0->unk340 == arg0->unk344)) {
        ok = 1;
    }
    if (ok == 0) {
        fn_800D335C(obuf, &arg0->unk340, arg0, 0x29, 0, 0, 0, 1, f);
        p3.unk0 = arg0->unk340;
        p3.unk4 = arg0->unk344;
        fn_800D1680(&p3, -1, lbl_8038779C);
        p2.unk0 = arg0->unk340;
        p2.unk4 = arg0->unk344;
        fn_800D1AC8(&p2, n, arg0->pos, arg0->tri, 0, arg0->ptr, 0, 0);
    }
    out = cmd;
    p1.unk0 = arg0->unk340;
    p1.unk4 = arg0->unk344;
    fn_800D1834(&p1, &out, -1);
}
