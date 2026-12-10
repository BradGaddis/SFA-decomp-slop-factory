#include "types.h"

typedef struct { u32 w[12]; } Blk;
typedef struct { u32 id; } Node;
typedef struct { Node *node; u32 id; } List;
typedef struct { u8 pad[0x6C]; } Obj;

void fn_800D63C8(Obj *, Blk *);
extern Blk lbl_802D270C;


void fn_800D2B1C(List *list, Blk *src) {
    Blk tmp;
    u8 ok;
    u8 ok2;
    ok = list->node != 0 && list->node->id == list->id;
    if (ok != 0) {
        src = src ? src : &lbl_802D270C;
        tmp = *src;
        ok2 = list->node != 0 && list->node->id == list->id;
        fn_800D63C8((u8)ok2 ? (Obj *)list->node : 0, &tmp);
    }
}
