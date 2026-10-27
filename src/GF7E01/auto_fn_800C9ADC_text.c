#include "types.h"

typedef struct {
    u8 pad00[8];
    u16 h8;
    u8 pad0A[0x48 - 0x0A];
    u64 t48;
    f32 f50;
    u8 pad54[4];
    s32 i58;
} Obj;

extern u64 OSGetTime(void);
extern u64 fn_801EFD94(u64, u32, u32);
extern f32 fn_801F012C(u64);
extern u32 fn_800EC130(u16);
extern s32 lbl_803854F4;
extern const f32 lbl_80389390;

void fn_800C9ADC(Obj *arg0) {
    u64 t;
    u16 h;

    t = OSGetTime() - arg0->t48;
    arg0->f50 = fn_801F012C(fn_801EFD94(t, 0, ((*(u32 *)0x800000F8) >> 2) / 1000)) / lbl_80389390;
    h = arg0->h8;
    arg0->i58 = lbl_803854F4 - h;
    fn_800EC130(h);
}
