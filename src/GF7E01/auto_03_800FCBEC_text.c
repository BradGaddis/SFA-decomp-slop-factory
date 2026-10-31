typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;

/* 0x70-byte records indexed by player; the flag is the record's first word.
   Where the array starts inside the object is not pinned down by this unit. */
typedef struct {
    u32 unkA4;
    u8 pad04[0x6C];
} Rec70;

typedef struct {
    u8 pad00[0xA4];
    Rec70 recs[4];
} Obj;

/* The object the pointer names; only the fields these functions touch. */
typedef struct {
    u8 pad000[0x200];
    f32 unk200;
    f32 unk204;
    f32 unk208;
    u8 pad20C[0x18];
    f32 unk224;
    f32 unk228;
    f32 unk22C;
} Ent;

extern Obj *lbl_803862E8;
extern f32 lbl_80389C54;

void fn_800FCBEC(s32 idx, s32 on) {
    if (lbl_803862E8 == 0) return;
    if (idx < 0 || idx >= 4) return;
    if (on == 0) {
        lbl_803862E8->recs[idx].unkA4 = 0;
    } else {
        lbl_803862E8->recs[idx].unkA4 = 1;
    }
}

void fn_800FCC3C(f32 v) {
    if (lbl_803862E8 == 0) return;
    ((Ent *) lbl_803862E8)->unk224 = v;
    ((Ent *) lbl_803862E8)->unk228 = v;
    ((Ent *) lbl_803862E8)->unk22C = v;
}

void fn_800FCC60(f32 v) {
    if (lbl_803862E8 == 0) return;
    ((Ent *) lbl_803862E8)->unk224 = v;
}

void fn_800FCC74(void) {
    if (lbl_803862E8 == 0) return;
    {
        f32 v = lbl_80389C54;
        ((Ent *) lbl_803862E8)->unk200 = v;
        ((Ent *) lbl_803862E8)->unk208 = v;
        ((Ent *) lbl_803862E8)->unk204 = v;
    }
}
