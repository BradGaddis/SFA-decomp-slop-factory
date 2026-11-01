typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct Node {
    u32 unk00;
    u32 unk04;
    u32 unk08;
    u8 unk0C;
    u8 pad0D[0x10 - 0x0D];
    u32 unk10;
    u32 unk14;
    struct Node *unk18;
} Node;

extern f32 lbl_80385768;
extern const f32 lbl_8038A918;
extern const f32 lbl_80385B08;
extern Node *lbl_80386468;
extern u32 lbl_8038646C;

void fn_80127C70(void) {
    lbl_80385768 = lbl_80385768 + lbl_80385B08;
}

void fn_80127C84(void) {
    lbl_80385768 = lbl_8038A918;
}

Node *fn_80127C90(Node *key) {
    Node *n;

    if (key != 0) {
        n = lbl_80386468;
        while (n != 0) {
            if (n->unk00 == (u32)key) {
                return n;
            }
            n = n->unk18;
        }
    }
    return 0;
}

void fn_80127CC8(Node *node) {
    Node *p = lbl_80386468;

    if (p == node) {
        lbl_80386468 = node->unk18;
        return;
    }
    if (p != 0) {
        while (p->unk18 != node) {
            p = p->unk18;
        }
        p->unk18 = node->unk18;
    }
}

static inline void append(Node *p, Node *node) {
    while (p->unk18 != 0) {
        p = p->unk18;
    }
    p->unk18 = node;
}

void fn_80127D0C(Node *node, u32 a, u32 b) {
    node->unk00 = lbl_8038646C;
    lbl_8038646C++;
    node->unk10 = a;
    node->unk04 = 0;
    node->unk08 = 0;
    node->unk0C = 0;
    node->unk18 = 0;
    node->unk14 = b;
    if (lbl_80386468 != 0) {
        append(lbl_80386468, node);
    } else {
        lbl_80386468 = node;
    }
}
