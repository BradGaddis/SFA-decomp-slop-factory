#include "types.h"

typedef struct { u32 x, y, z; } Vec3;

extern void fn_8015D1C4(void);
extern void fn_8015D840(f32, f32, f32);
extern void fn_800FB8C0(Vec3 *);
extern void fn_8015D25C(void *);
extern void fn_800159AC(void *, void *);

void fn_12_1B6A4(u8 *arg0) {
    Vec3 v;

    fn_8015D1C4();
    fn_8015D840(*(f32 *) (arg0 + 0x80), *(f32 *) (arg0 + 0x84), *(f32 *) (arg0 + 0x88));
    v = *(Vec3 *) (arg0 + 0x90);
    fn_800FB8C0(&v);
    fn_8015D25C(arg0 + 0x40);
    fn_800159AC(arg0 + 0x1E0, arg0 + 0x40);
}
