#include "types.h"

extern u8 lbl_13_data_140[];
extern const f32 lbl_13_rodata_6A0;
extern const f32 lbl_13_rodata_6B4;
extern const f32 lbl_13_rodata_6B8;
typedef struct { u32 a, b; } Pair;
extern void fn_800D1780(Pair *, u32, u32, u32, s32, s32);

void fn_13_5300(u8 *obj) {
    u8 *d = lbl_13_data_140;
    u8 ok = 0;
    f32 a, b, c, t;
    Pair p;

    if (*(u32 *) (obj + 0xC8) != 0 &&
        *(u32 *) *(u32 *) (obj + 0xC8) == *(u32 *) (obj + 0xCC)) {
        ok = 1;
    }
    if (ok) {
        a = *(f32 *) (d + 0x14);
        c = *(f32 *) (d + 0x1C);
        b = *(f32 *) (d + 0x18);
        t = c - a;
        a = b - a;
        a = t / a;
        a = lbl_13_rodata_6B4 * a;
        if (a > lbl_13_rodata_6B8) {
            a = lbl_13_rodata_6B4;
        }
        if (a < lbl_13_rodata_6A0) {
            a = lbl_13_rodata_6A0;
        }
        p = *(Pair *) (obj + 0xC8);
        fn_800D1780(&p, 0xFF, 0xFF, 0xFF, (s32) a, -1);
    }
}
