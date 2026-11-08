#include "types.h"

typedef struct { u32 x, y, z; } Vec3;
typedef struct { u32 x, y; } Vec2;

extern void fn_80093638(u32);
extern void fn_8015D1C4(void);
extern void fn_8015D840(f32, f32, f32);
extern void fn_8015D8DC(f32, f32, f32);
extern void fn_800FB8C0(Vec3 *);
extern void fn_8015CD34(void);
extern void fn_8015D25C(void *);
extern void fn_80025C58(void *);
extern void fn_8015CD98(void);
extern void fn_800F9A6C(Vec3 *, u8 *, void *, s32);
extern void fn_800F9B10(Vec3 *, u8 *, void *, s32);
extern void fn_800D23DC(void *, f32);
extern const f32 lbl_12_rodata_948;
extern const f32 lbl_12_rodata_93C;
extern const f32 lbl_12_rodata_94C;
extern const f32 lbl_12_rodata_964;

void fn_12_15530(u8 *self) {
    Vec3 v;
    Vec2 w;
    Vec2 w2;
    Vec3 *q;
    f32 c;

    fn_80093638(*(u32 *) (self + 0x150));
    fn_8015D1C4();
    fn_8015D840(*(f32 *) (self + 0x80), *(f32 *) (self + 0x84),
                *(f32 *) (self + 0x88));
    c = lbl_12_rodata_948;
    fn_8015D8DC(c, c, c);
    v = *(Vec3 *) (self + 0x90);
    fn_800FB8C0(&v);
    fn_8015CD34();
    fn_8015D25C(self + 0x40);
    fn_80025C58(self);
    fn_8015CD98();
    fn_8015D840(lbl_12_rodata_93C, lbl_12_rodata_94C, lbl_12_rodata_93C);
    fn_8015D25C(self + 0x40);
    *(f32 *) (self + 0x2C0) = lbl_12_rodata_93C;
    *(f32 *) (self + 0x2B0) = lbl_12_rodata_93C;
    *(f32 *) (self + 0x2C4) = lbl_12_rodata_93C;
    *(f32 *) (self + 0x2B4) = lbl_12_rodata_93C;
    *(f32 *) (self + 0x2C8) = lbl_12_rodata_964;
    *(f32 *) (self + 0x2B8) = lbl_12_rodata_964;
    q = (Vec3 *) (self + 0x2B0);
    fn_800F9A6C(q, (u8 *) *(u32 *) (self + 0x150), self + 0x40, 8);
    q = (Vec3 *) (self + 0x2C0);
    fn_800F9A6C(q, (u8 *) *(u32 *) (self + 0x150), self + 0x40, 10);
    if (*(u8 *) (self + 0x2DC) == 1) {
        fn_800F9B10((Vec3 *) (self + 0x2D0), (u8 *) *(u32 *) (self + 0x150),
                    self + 0x40, 0xD);
        w = *(Vec2 *) (self + 0x29C);
        fn_800D23DC(&w, *(f32 *) (self + 0x288));
    } else if (*(u8 *) (self + 0x2DC) == 2) {
        fn_800F9B10((Vec3 *) (self + 0x2D0), (u8 *) *(u32 *) (self + 0x150),
                    self + 0x40, 0xC);
        w2 = *(Vec2 *) (self + 0x29C);
        fn_800D23DC(&w2, *(f32 *) (self + 0x288));
    }
}
