typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

typedef struct Node {
    u8 pad00[0x10];
    u32 unk10;
    u8 pad14[0x18 - 0x14];
    struct Node *unk18;
    u8 pad1C[0x1F4 - 0x1C];
    u32 unk1F4;
} Node;

typedef struct {
    u8 pad00[0x08];
    u16 unk08;
    u8 pad0A[0x18 - 0x0A];
    Node *unk18;
} Ctx;

typedef struct {
    u8 pad00[0x08];
    u32 *unk08;
    u32 unk0C;
} Sub;

extern Ctx *lbl_803863F8;
extern u8 lbl_802A2D20[];

u32 *fn_80110358(u32 idx) {
    u8 *e;
    Sub *s;
    u32 *p;

    if (lbl_803863F8 == 0) {
        return 0;
    }
    if ((idx & 0xFF) >= 8) {
        return 0;
    }
    e = lbl_802A2D20 + (u8)idx * 16;
    s = (Sub *)(e + 0x24);
    p = s->unk08;
    if (p != 0) {
        if (*p == s->unk0C) {
            return p;
        }
    }
    return 0;
}

s32 fn_801103B8(u32 *key, u32 id) {
    Ctx *c;
    Node *p;
    s32 count;
    s32 n;

    c = lbl_803863F8;
    count = 0;
    if (c == 0) {
        return -1;
    }
    n = (s32)c->unk08;
    p = c->unk18;
    if (n > 0) {
        while (n > 0) {
            if ((u32)c == p->unk10) {
                if (*key == p->unk1F4) {
                    count++;
                }
                n--;
            }
            p = p->unk18;
        }
    }
    return count;
}
