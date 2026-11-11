#include "types.h"

typedef struct { f32 x, y, z; } Vec;
typedef f32 A16[4] __attribute__((aligned(16)));

extern f32 lbl_12_rodata_B04;
extern s32 fn_800F9FC0(u8, s32 *, u8 *, s32, s32, f32);
extern void fn_800FA944(Vec *, u8 *, u8 *, u8 *, u8 *, f32);
extern void fn_800131C4(Vec *, Vec *, u8 *);
extern void fn_8015E874(u8 *, u8 *, Vec *);
extern f32 fn_8015ECE4(Vec *);
extern void fn_8015E904(Vec *, Vec *);
extern void fn_80123F20(u8 *, Vec *);
extern void fn_8008C92C(u8 *, u8 *, u8 *, u8 *, s32, s32, s32);

void fn_12_1B714(u8 *arg0) {
    A16 c;
    A16 b;
    A16 a;
    s32 v;
    u8 *p;

    v = *(u8 *) (arg0 + 0x25B);
    if (*(s8 *) (arg0 + 0xFE) == 1) {
        fn_800F9FC0(*(u8 *) (arg0 + 0x259), &v, arg0 + 0x25C, 2, 1, *(f32 *) (arg0 + 0x254));
        *(u8 *) (arg0 + 0x25B) = v;
        p = *(u8 **) (arg0 + 0x260) + *(u8 *) (arg0 + 0x25B) * 0x44;
        fn_800FA944((Vec *) c, p, p + 0xC, p + 0x18, p + 0x24, *(f32 *) (arg0 + 0x25C));
        b[0] = c[0];
        b[1] = c[1];
        b[2] = c[2];
        fn_800131C4((Vec *) b, (Vec *) b, arg0 + 0x120);
        c[0] = b[0];
        c[1] = b[1];
        c[2] = b[2];
        a[0] = *(f32 *) (arg0 + 0x80);
        a[1] = *(f32 *) (arg0 + 0x84);
        a[2] = *(f32 *) (arg0 + 0x88);
        fn_8015E874(arg0 + 0x80, arg0 + 0x150, (Vec *) c);
        a[0] = *(f32 *) (arg0 + 0x80) - a[0];
        a[1] = *(f32 *) (arg0 + 0x84) - a[1];
        a[2] = *(f32 *) (arg0 + 0x88) - a[2];
        {
            f32 d = fn_8015ECE4((Vec *) a);
            if (d != lbl_12_rodata_B04) {
            fn_8015E904((Vec *) a, (Vec *) a);
            fn_80123F20(arg0 + 0x90, (Vec *) a);
            }
        }
    }
    fn_8008C92C(arg0 + 0x80, arg0 + 0x230, arg0 + 0x248, arg0 + 0x220, 0, 6, 0);
}
