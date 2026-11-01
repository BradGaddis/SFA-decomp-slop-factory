#pragma global_optimizer off
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Node {
    u32 unk00;
} Node;

typedef struct {
    Node *unk00;
    u32 unk04;
} Self;

u32 fn_8002982C(Self *self) {
    Node *n = self->unk00;

    if (n != 0 && n->unk00 == self->unk04) {
        n = n;
    } else {
        n = 0;
    }
    return n != 0;
}
