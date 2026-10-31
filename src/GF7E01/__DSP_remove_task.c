#include "types.h"

typedef struct Node {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 pad[11];
    struct Node *f38;
    struct Node *f3c;
} Node;

extern Node *lbl_80386880;
extern Node *lbl_8038687C;
extern Node *lbl_80386884;

void __DSP_remove_task(Node *n)
{
    n->f8 = 0;
    n->f0 = 3;
    if (lbl_80386880 == n) {
        if (n->f38 != NULL) {
            lbl_80386880 = n->f38;
            n->f38->f3c = NULL;
            return;
        }
        lbl_80386884 = NULL;
        lbl_8038687C = NULL;
        lbl_80386880 = NULL;
        return;
    }
    if (lbl_8038687C == n) {
        lbl_8038687C = n->f3c;
        n->f3c->f38 = NULL;
        lbl_80386884 = lbl_80386880;
        return;
    }
    lbl_80386884 = n->f38;
    n->f3c->f38 = n->f38;
    n->f38->f3c = n->f3c;
}
