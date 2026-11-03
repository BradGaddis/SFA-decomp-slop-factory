#include "types.h"

typedef struct {
    u8 pad[4];
    u32 count;
    u32 unk8;
    u32 unkC;
} Node;

typedef struct {
    Node *head;
    u8 *begin;
    u8 *end;
    u32 count;
    u32 unk10;
} List;

extern List lbl_80260458;
void fn_8001A598(void *, void *);

s32 fn_801275DC(void *arg0) {
    u8 buf[0x40];
    Node *p;

    fn_8001A598(arg0, buf);
    if (*(s16 *)(buf + 0x38) == 3) {
        p = lbl_80260458.head;
        lbl_80260458.count = p->count;
        lbl_80260458.unk10 = p->unk8;
        lbl_80260458.begin = (u8 *)(p + 1);
        lbl_80260458.end = (u8 *)(p + 1) + p->count * 0x10;
        return 0;
    }
    return 1;
}
