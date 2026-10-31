typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Node {
    u32 unk00;
    u8 pad04[0x1AC - 0x04];
    u32 *unk1AC;
    u32 unk1B0;
} Node;

typedef struct {
    Node *unk00;
    u32 unk04;
} Self;

extern u32 *lbl_80386178;

void fn_800D2F78(Self *self, u32 v) {
    Node *n = self->unk00;
    u8 f1 = 0;
    u32 *p;

    if (n != 0 && n->unk00 == self->unk04) {
        f1 = 1;
    }
    if (!f1) {
        return;
    }
    v = (v != 0) ? v : (u32)lbl_80386178;
    {
        u8 f2 = 0;

        if (n != 0 && n->unk00 == self->unk04) {
            f2 = 1;
        }
        switch (f2) {
        case 0:
            n = 0;
            break;
        default:
            break;
        }
    }
    n->unk1AC = (u32 *)v;
    p = n->unk1AC;
    n->unk1B0 = (p != 0) ? *p : 0xFFFFFFFF;
}
