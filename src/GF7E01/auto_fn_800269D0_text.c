#include "types.h"

typedef struct Task Task;

typedef struct {
    u8 pad00[0xD];
    u8 unk0D;
    u8 pad0E[0x3A];
} Ent48;

typedef struct {
    Ent48 ent[5];
    u8 pad168[0x24];
    u8 *unk18C;
} Tbl1;

typedef struct {
    s16 unk0;
    u8 pad02[4];
    s16 unk6;
    u8 pad08[0x20];
} Ent28;

typedef struct {
    u8 pad00[6];
    s16 unk6;
} Q;

struct Task {
    u32 unk0;
    u8 pad04[0xBC];
    f32 unkC0;
    f32 unkC4;
    f32 unkC8;
    u8 padCC[0x14];
    f32 unkE0;
    u8 padE4[0x50];
    s32 unk134;
    u16 unk138;
    u8 pad13A[0x16];
    f32 unk150;
    s32 unk154;
};

typedef struct {
    u8 pad00[6];
    u16 unk6;
    u8 pad08[0x18];
    void *unk20;
    u8 pad24[8];
    s32 unk2C;
    u8 pad30[0x50];
    f32 unk80;
    f32 unk84;
    f32 unk88;
    u8 pad8C[0x34];
    s32 unkC0;
    f32 unkC4;
    f32 unkC8;
    f32 unkCC;
    f32 unkD0;
    u16 unkD4;
    u8 padD6[2];
    u8 unkD8[4];
} Obj;

typedef struct {
    s32 unk00;
    f32 unk04;
    f32 unk08;
    f32 unk0C;
    f32 unk10;
    u8 pad14[0xC];
    u8 unk20;
    u8 pad21[3];
    s32 unk24;
    s16 unk28;
    u8 unk2A;
    u8 pad2B;
} Spawn;

extern Tbl1 lbl_802A2B60;
extern Ent28 lbl_802A3050[];
extern u8 lbl_802B2900[];
extern const f32 lbl_803870B8;
extern const f64 lbl_803870C0;
extern const f32 lbl_803870C8;
extern const f32 lbl_803870D8;

extern void fn_800267A4(Task *);
extern void fn_800264B8(void);
extern void *fn_8003D1D4(void *, u8 *, s32, s32);
extern Q *fn_8001F194(u16);
extern void fn_800D335C(void *, void *, s32, s32, f32 *, s32, s32, s32, f32);
extern void fn_8009145C(s32, f32 *, s32, s32, f32, f32);
extern void fn_800CDEF4(s32, s32, s32, f32 *, s32, s32, f32);
extern void fn_80025264(Spawn *);
extern void memset(void *, s32, u32);

void fn_800269D0(Task *arg0) {
    u32 obuf[2];
    Spawn sp;
    Obj *obj;
    Ent28 *ent;
    Q *q;
    s32 id;
    u16 idx;
    u16 idx2;
    f32 f0;

    id = id;
    idx = arg0->unk138;
    arg0->unk150 = lbl_803870B8;
    if (arg0->unk150 <= lbl_803870B8) {
        if ((idx < 4) && ((s32) lbl_802A2B60.ent[idx].unk0D != 1)) {
            arg0->unkE0 = lbl_803870B8;
        }
    }
    fn_800267A4(arg0);
    if (arg0->unk0 == -1) {
        if (idx < 4) {
            lbl_802A2B60.ent[idx].unk0D = 0;
        }
        return;
    }
    if (arg0->unk154 != 1) {
        return;
    }
    if (idx < 4) {
        lbl_802A2B60.ent[idx].unk0D = 0;
    }
    id = arg0->unk134;
    idx2 = arg0->unk138;
    if (id < 0) {
        return;
    }
    if (id >= 0xA8) {
        return;
    }
    if ((id == 0x17) || (id == 0x20)) {
        obj = fn_8003D1D4(lbl_802B2900, lbl_802A2B60.unk18C, -1, 0x400);
        if (obj != NULL) {
            q = fn_8001F194((u16) id);
            obj->unk20 = fn_800264B8;
            obj->unk2C = 0;
            obj->unkC0 = id;
            obj->unkD4 = idx2;
            obj->unkC4 = lbl_803870B8;
            obj->unkC8 = lbl_803870D8;
            obj->unkCC = lbl_803870B8;
            obj->unkD0 = (f32) q->unk6;
            obj->unk80 = arg0->unkC0;
            obj->unk84 = arg0->unkC4;
            obj->unk88 = arg0->unkC8;
            obj->unk6 = obj->unk6 | 1;
            fn_800D335C(obuf, (void *) &obj->unkD8, 0, 0x2A2, &arg0->unkC0, 0, 0, 1, lbl_803870C8);
        }
        fn_8009145C(0x85, &arg0->unkC0, 0, 0, lbl_803870C8, lbl_803870B8);
        return;
    }
    if (lbl_802A3050[id].unk6 < 0) {
        return;
    }
    fn_8009145C(0x82, &arg0->unkC0, 0, 0, lbl_803870C8, lbl_803870B8);
    fn_800CDEF4(0, id, 0, &arg0->unkC0, 0, 1, lbl_803870C8);
    memset(&sp, 0, 0x2C);
    sp.unk00 = 0;
    sp.unk24 = 0xF70;
    sp.unk20 = 1;
    sp.unk04 = arg0->unkC0;
    sp.unk08 = arg0->unkC4;
    sp.unk0C = arg0->unkC8;
    f0 = (f32) lbl_802A3050[id].unk6;
    sp.unk10 = f0;
    sp.unk28 = (s16) id;
    sp.unk2A = (u8) idx2;
    fn_80025264(&sp);
}
