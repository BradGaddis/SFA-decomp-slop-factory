#include "types.h"
struct E { u32 v; };
struct Cmp { u32 idx; u32* base; u32 key; };
struct Elem { u8 pad[0x5c]; E* begin; E* end; };
extern u8 lbl_8_data_A28;
extern "C" E* fn_8_3BCC(E* first, E* last, void* unused, Cmp cmp);
extern "C" int fn_801FA700(u32, u32);

extern "C" int fn_8_36E0(s32* self, u32 idx, u32 key) {
    Elem* e = (Elem*)((u8*)self + idx * 0xC);
    Cmp cmp;
    cmp.idx = idx;
    cmp.base = (u32*)self;
    cmp.key = key;
    E* /* add `extern f32 fn_8_3BCC(s32);` at file scope if retail shows a bare `bl` with no conversion */
 /* add `extern f32 fn_8_3BCC(s32);` at file scope if retail shows a bare `bl` with no conversion */
 t = fn_8_3BCC((*e).begin, e->end, &lbl_8_data_A28, cmp);
    if (t != e->end && fn_801FA700(self[0] + t->v, key) == 0) {
        return t - e->begin;
    }
    return -1;
}
