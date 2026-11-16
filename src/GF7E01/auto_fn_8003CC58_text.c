#include "types.h"

typedef struct Node Node;
struct Node {
    u8 pad00[0x6];
    u16 flags;
    u16 unk08;
    u8 pad0A[0xD - 0xA];
    u8 key;
    u8 pad0E[0x18 - 0xE];
    Node *next;
    u32 unk1C;
    void (*f20)(Node *);
    void (*f24)(Node *);
    u8 pad28[0x2C - 0x28];
    void (*f2C)(Node *);
    u8 pad30[0x40 - 0x30];
};

extern u32 lbl_80385B1C;
extern u32 lbl_80385B20;
extern u32 lbl_80385B24;
extern u32 lbl_80385B28;
extern u32 lbl_80385D28;
extern u32 lbl_80385D2C;
extern u32 lbl_80385D30;
extern u8 lbl_8020A448[];
extern f32 lbl_803874E0;
extern f32 lbl_803874D8;
extern u32 fn_801752A4();
extern s32 fn_801F75F0(u8 *, f32 *, u32, u32, u32, ...);

void fn_8003CC58(Node *node, u32 arg1) {
    u8 key;
    u8 k2;
    u32 r28;
    u32 t;
    u32 lim;
    Node *prev;
    Node *p;

    if (node == 0) {
        return;
    }
    key = node->key;
    for (;;) {
        if (node->f20 != 0 && (node->flags & 0x8000) == 0 && arg1 == 0) {
            node->f20(node);
        }
        if (node->f24 != 0) {
            node->f24(node);
        }
        if (node->f2C != 0 && (node->flags & 1) != 0) {
            node->f2C(node);
            r28 = fn_801752A4();
            t = lbl_80385D28;
            if ((s32)r28 > (s32)t) {
                u32 old = lbl_80385B1C;
                lbl_80385B28 = t;
                lbl_80385D28 = r28;
                if (old != 0) {
                    if (lbl_80385D2C != 0) {
                        lbl_80385D2C = 0;
                    } else {
                        lim = lbl_80385B20;
                        t = lbl_80385D30 + 1;
                        lbl_80385D30 = t;
                        if (t >= lim) {
                            lbl_80385B1C = 0;
                            lbl_80385D30 = 0;
                        }
                    }
                }
            }
            if (r28 < lbl_80385B24) {
                lbl_80385B1C = 1;
                lbl_80385D2C = 1;
                fn_801F75F0(lbl_8020A448, ((s32)r28 < 0) ? &lbl_803874D8 : &lbl_803874E0,
                            r28, r28, node->unk1C);
            }
            lbl_80385D28 = r28;
        }
        if ((node->flags & 0x4000) != 0) {
            if (node != 0 && node->unk08 != 0) {
                prev = node;
                k2 = node->key;
                for (p = node->next; p != 0 && (s32)k2 < (s32)p->key; p = p->next) {
                    if (p->f24 != 0) {
                        p->f24(p);
                    }
                    prev = p;
                }
                node = prev;
            }
        }
        node = node->next;
        if (node == 0) {
            return;
        }
        if ((s32)key < (s32)node->key) {
            continue;
        }
        return;
    }
}
