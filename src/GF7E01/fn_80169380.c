#include "types.h"

typedef struct HNode HNode;
struct HNode {
    u32 key;      /* 0x0 */
    HNode *succ;  /* 0x4 */
    HNode *pred;  /* 0x8 */
};

extern HNode *lbl_802FA458[101];
extern HNode lbl_802FA5EC;
extern HNode *lbl_80386958;

HNode *fn_80169380(u32 key) {
    HNode **link;
    HNode *node;
    u32 k;

    lbl_802FA5EC.key = key;
    link = &lbl_802FA458[key % 101];
    while (key != (k = (node = *link)->key)) {
        if (key > k) {
            link = &node->succ;
        } else {
            link = &node->pred;
        }
    }
    if (node != &lbl_802FA5EC) {
        return 0;
    }
    node = lbl_80386958;
    if (node->succ == 0) {
        return 0;
    }
    lbl_80386958 = node->succ;
    node->key = key;
    node->pred = &lbl_802FA5EC;
    node->succ = &lbl_802FA5EC;
    *link = node;
    return node;
}
