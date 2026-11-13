#include "types.h"

typedef struct {
    s32 inUse;
    s32 field4;
    s32 field8;
    s32 fieldC;
} TRKBuffer;

typedef struct {
    s32 count;
    s32 used;
    TRKBuffer *buffers;
} TRKBufferList;

__declspec(section ".data") extern TRKBufferList lbl_8037EF0C;

TRKBuffer *fn_801DF2A4(u32 arg0, u32 arg1) {
    TRKBufferList *list = &lbl_8037EF0C;
    TRKBuffer *p;
    TRKBuffer *b = NULL;
    s32 n;

    n = list->count;
    p = list->buffers;
    if ((list->used >= n) != 0) {
        return NULL;
    }
    for (; n > 0; n--) {
        b = p;
        if (p->inUse == 0) {
            break;
        }
        p++;
    }
    b->inUse = 1;
    b->field4 = arg0;
    b->field8 = arg1;
    list->used++;
    return b;
}
