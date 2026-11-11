#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" f32 fn_80070990(void *, void *, f32);
extern "C" void fn_8015D214(void *);
extern "C" void fn_801621B0(void *, f32);

typedef struct {
    u8 a : 3;
    u8 g : 1;
    u8 h : 1;
    u8 f : 1;
    u8 b : 2;
} Flags801218F0;

__declspec(section ".data") extern f32 lbl_8025F760[];
extern "C" const f32 lbl_8038A6D8;

extern "C" void fn_801218F0(u32 arg0, f32 farg0) {
    volatile s8 sp8;
    u8 *p;
    f32 f30;
    s32 i;
    void (*cb)(u32);

    p = (u8 *) M2C_FIELD(arg0, void **, 0xC0);
    for (i = 0; i < (s8) M2C_FIELD(arg0, u8 *, 0xC4); i++, p += 0xC0) {
        { u8 v = M2C_FIELD(p, u8 *, 0xB1);
          sp8 = (s8) (((v & 0x20) >> 4) | ((v >> 4) & 1)); }
        f30 = fn_80070990(M2C_FIELD(p, void **, 0xA8), p + 0x40, lbl_8025F760[sp8]);
        if (f30 > lbl_8038A6D8) {
            fn_8015D214(p + 0x40);
            fn_801621B0(M2C_FIELD(p, void **, 0xA8), f30);
            ((Flags801218F0 *) (p + 0xB1))->f = 1;
        } else {
            ((Flags801218F0 *) (p + 0xB1))->f = 0;
        }
    }
    cb = M2C_FIELD(arg0, void (**)(u32), 0xC8);
    if (cb != NULL) {
        cb(arg0);
    }
}
