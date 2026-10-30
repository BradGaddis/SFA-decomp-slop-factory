#include "types.h"
extern "C" u8 lbl_8_rodata_A8[];
struct E { u32 f0; u32* begin; u32* end; };
struct S { u8 pad[8]; u8* data; u8 pad2[84]; E arr[]; };
extern "C" u8* fn_8_2B64(S* self, s32 a, s32 b) {
    if (b >= 0) {
        if (b < self->arr[a].end - self->arr[a].begin)
            return self->data + self->arr[a].begin[b];
    }
    return lbl_8_rodata_A8;
}
