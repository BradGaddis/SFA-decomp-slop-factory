#include "types.h"

typedef struct {
    u8 pad[0x18];
    f32 unk18;
    f32 unk1C;
    u8 pad2[0xC];
    u32 unk2C;
} Unk801700;

extern f32 lbl_80295490[];
extern f32 lbl_8038AD20;
extern void fn_8015D840(f32, f32, f32);

typedef struct { f32 x; f32 y; } Pair;

s32 fn_801700C0(Unk801700 *p) {
    u32 idx;
    Pair *e;

    idx = p->unk2C;
    if (idx > 8) {
        return -1;
    }
    e = (Pair *) lbl_80295490 + idx;
    fn_8015D840(e->x * p->unk18, e->y * p->unk1C, lbl_8038AD20);
    return 0;
}
