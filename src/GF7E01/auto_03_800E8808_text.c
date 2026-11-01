typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;

void fn_800E8874(void);

typedef struct Node {
    u32 unk00;
    u8 pad04[0x20 - 0x04];
    u32 unk20;
    u8 pad24[0x156 - 0x24];
    u16 unk156;
    u8 pad158[0x3EC - 0x158];
    u32 unk3EC;
} Node;

typedef struct {
    Node *unk00;
    u32 unk04;
} Self;

void fn_800E8808(Self *self) {
    Node *n = self->unk00;
    u8 f1 = 0;
    u8 f2;
    void (*fnp)(void);

    if (n != 0 && n->unk00 == self->unk04) {
        f1 = 1;
    }
    if (!f1) {
        return;
    }
    fnp = fn_800E8874;
    f2 = 0;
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
    n->unk20 = (u32)fnp;
}
