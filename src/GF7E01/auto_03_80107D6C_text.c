#include "types.h"

typedef struct Item Item;
typedef struct G G;

struct Item {
    u32 unk0[4];
    u32 unk10[4];
};

struct G {
    u8 pad[0x78];
    Item items[8];
};

extern G* lbl_80386380;

void fn_80107D6C(int a, int b)
{
    if (lbl_80386380 == NULL) {
        return;
    }
    lbl_80386380->items[b].unk0[a] = 1;
    lbl_80386380->items[b].unk10[a] = a;
}
