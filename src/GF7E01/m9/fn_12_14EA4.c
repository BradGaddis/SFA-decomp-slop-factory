#include "types.h"

extern u8 lbl_802B2900;
extern const f32 lbl_12_rodata_950;
extern const f32 lbl_12_rodata_93C;
extern const f32 lbl_12_rodata_944;
extern const f32 lbl_80223CE8[];

extern void fn_801243BC(void *);
extern void fn_8008C92C(void *, void *, void *, void *, s32, s32, s32);
extern void fn_80124060(void *, void *, u32, f32);
extern void fn_80112F24(u32, f32 *, s32, void *);
extern void fn_8009145C(s32, void *, f32, f32, s32, s32);
extern void fn_80121C0C(void *, void *, s32);
extern void fn_8003CFD0(void *, void *);

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

void fn_12_14EA4(u8 *self) {
    Vec3 v __attribute__((aligned(16)));
    u16 flags;

    fn_801243BC(self + 0xE8);
    fn_8008C92C(self + 0x80, self + 0x260, self + 0x278, self + 0x250, 0, 6, 0);
    fn_80124060(self, self + 0x80, *(u32 *) (self + 0x30C),
                lbl_80223CE8[0x386]);
    flags = *(u16 *) (self + 0x100);
    if (flags & 0x4000) {
        if (flags & 0x2000) {
            v = *(Vec3 *) (self + 0x80);
            v.y += lbl_12_rodata_950;
            fn_80112F24(*(u32 *) (self + 0x10), &v.x, 0x1E, self + 0x1F0);
            fn_8009145C(0x39, self + 0x80, lbl_12_rodata_944,
                        lbl_12_rodata_93C, 0, 0);
            fn_80121C0C(self + 0x80, self + 0x1F0, 0);
            *(u16 *) (self + 0x100) &= ~0x2000;
        } else {
            fn_8003CFD0(&lbl_802B2900, self);
        }
    }
}
