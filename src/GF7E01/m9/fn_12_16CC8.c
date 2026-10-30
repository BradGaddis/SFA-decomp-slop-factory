#include "types.h"

typedef struct { u32 x, y, z; } Vec3;

extern void fn_80093638(u32);
extern void fn_8015D1C4(void);
extern void fn_8015D840(f32, f32, f32);
extern void fn_800FB880(Vec3 *);
extern void fn_8015D25C(void *);
extern void fn_800F9B10(void *, u32, void *, s32);
extern void fn_80025C58(void *);

void fn_12_16CC8(u8 *arg0) {
    Vec3 v;

    fn_80093638(*(u32 *) (arg0 + 0x150));
    fn_8015D1C4();
    fn_8015D840(*(f32 *) (arg0 + 0x80), *(f32 *) (arg0 + 0x84), *(f32 *) (arg0 + 0x88));
    v = *(Vec3 *) (arg0 + 0x90);
    fn_800FB880(&v);
    fn_8015D25C(arg0 + 0x40);
    fn_800F9B10(arg0 + 0x240, *(u32 *) (arg0 + 0x150), arg0 + 0x40, 0x18);
    if (*(s8 *) (arg0 + 0xFE) == 1) {
        fn_80025C58(arg0);
    }
}
