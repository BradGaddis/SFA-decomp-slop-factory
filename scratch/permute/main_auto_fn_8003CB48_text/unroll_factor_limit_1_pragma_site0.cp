#pragma ppc_unroll_factor_limit 1
#include "types.h"

typedef struct Node Node;

struct Node {
    u8 pad[6];              /* 0x00 */
    u16 flags;              /* 0x06 */
    u16 count;              /* 0x08 */
    u8 pad2[0x0E];          /* 0x0A */
    Node *next;             /* 0x18 */
    u8 pad3[4];             /* 0x1C */
    void (*fn20)(Node *);   /* 0x20 */
    void (*fn24)(Node *);   /* 0x24 */
};

extern "C" void fn_8003CB48(Node *node, u32 arg1) {
    Node *ret;
    if (node != NULL) {
        int key = *(u8 *)((u8 *)node + 0xD);
        for (;;) {
            if ((node->fn20 != NULL) && !(node->flags & 0x8000) && (arg1 == 0)) {
                node->fn20(node);
            }
            if (node->fn24 != NULL) {
                node->fn24(node);
            }
            if (node->flags & 0x4000) {
                ret = node;
                if ((node != NULL) && (node->count != 0)) {
                    int k = *(u8 *)((u8 *)node + 0xD);
                    Node *c = node->next;
                    while ((c != NULL) && (k < *(u8 *)((u8 *)c + 0xD))) {
                        if (c->fn24 != NULL) {
                            c->fn24(c);
                        }
                        ret = c;
                        c = c->next;
                    }
                }
                node = ret;
            }
            node = node->next;
            if ((node == NULL) || (key >= *(u8 *)((u8 *)node + 0xD))) {
                break;
            }
        }
    }
}
