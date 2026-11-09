#include "types.h"

typedef struct AllocNode AllocNode;
struct AllocNode {
    void *data;
    AllocNode *next;
    u32 size;
};

typedef struct AllocList {
    AllocNode *head;
    AllocNode *tail;
} AllocList;

typedef struct AllocPool {
    u8 pad_000[0x20];
    AllocList *lists;
    u8 pad_024[4];
    AllocNode *buckets[];
} AllocPool;

extern u8 lbl_802FB050[];
extern s32 lbl_80386920;
extern void DCFlushRange(void *addr, u32 len);

void fn_80175404(void *arg0, u8 *arg1, s32 arg2) {
    AllocPool *pool;
    s32 idx;
    AllocList *list;
    AllocNode *tail;
    AllocNode *node;
    u32 len;

    len = arg1 - (u8 *)arg0;
    DCFlushRange(arg0, len);
    pool = (AllocPool *)lbl_802FB050;
    idx = lbl_80386920;
    list = &pool->lists[arg2 + 1];
    tail = list->tail;
    node = pool->buckets[idx] - 1;
    if (tail == NULL) {
        list->head = node;
    } else {
        tail->next = node;
    }
    node->next = NULL;
    node->data = arg0;
    node->size = len;
    list->tail = node;
    pool->buckets[idx] = node;
}
