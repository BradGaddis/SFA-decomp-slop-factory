#include "types.h"

extern const f32 lbl_80388CA4;
extern void fn_8015D214(void* p);
extern void fn_80162108(void* p);
extern void fn_800A523C(void* p, f32 v);

void fn_800A51E0(void* s) {
    u8* p = (u8*)s + 0x40;

    if (*(s32*)((u8*)s + 0xA8) > 0) {
        fn_8015D214(p);
        fn_80162108(*(void**)(p + 0x68));
    }
    fn_800A523C(s, lbl_80388CA4);
}
