#include "types.h"

extern u8 *lbl_80386040;
extern u8 lbl_8038604C;
extern u8 lbl_8038604D;
extern const f32 lbl_80388E88;
extern f32 lbl_80388E8C;
extern const f32 lbl_80388E90;
extern f32 lbl_80388E94;
extern const f32 lbl_80388EA0;
extern f32 lbl_80388EA4;
extern const f32 lbl_80388EA8;

void fn_8017703C(f32, f32, f32, f32, f32, f32);
void fn_80180218(s32, f32, f32, f32);
void fn_8015CD34(void);
void fn_8015D1C4(void);
void fn_800ACD5C(void);
void fn_800AAEF0(void *);
void fn_8015CD98(void);
void fn_8008C92C(void *, void *, void *, void *, void *, s32, s32);
void fn_80177E7C(s32, f32, f32, f32);
void fn_80177EC8(s32, f32, f32, f32);
void fn_80177F38(f32, f32, f32);
void fn_800ACA60(void);

void fn_800A9C90(u8 *p) {
    f32 a[6];
    f32 b[3];
    f32 c[3];
    f32 d[4] __attribute__((aligned(16)));
    u32 idx;
    u8 *g;

    if ((s8)lbl_8038604C == 0) {
        return;
    }
    idx = *(u32*)(lbl_80386040 + 0x120);
    g = lbl_80386040;
    if (idx >= *(u32*)(g + 0x124) - 1) {
        u8 *q = g + idx * 4;
        if (*(f32*)(g + 0xA8) >=
            (f32)(u32)(*(s32*)(*(u32*)(0x130 + (u32)g + *(u32*)(g + 0x120) * 4) + 0x14) - 4)) {
            return;
        }
    }
    if ((s8)p[0x76] != 0) {
        fn_8017703C(lbl_80388E88, lbl_80388E88, lbl_80388E90, lbl_80388E94, lbl_80388E88,
                    lbl_80388E8C);
        fn_80180218(0x1C71, lbl_80388EA0, lbl_80388EA4, lbl_80388EA8);
    }
    if ((s8)p[0x77] != 0) {
        return;
    }
    if ((s8)p[0x76] != 0) {
        fn_8015CD34();
        fn_8015D1C4();
        fn_800ACD5C();
        if ((s8)lbl_8038604D != 0) {
            fn_800AAEF0(p);
        }
        fn_8015CD98();
    }
    fn_8008C92C(&b, &a, &c, &d, p, 0x40, 0);
    fn_80177E7C(0, c[0], c[1], c[2]);
    fn_80177EC8(0, a[0], a[1], a[2]);
    fn_80177F38(d[0], d[1], d[2]);
    g = lbl_80386040;
    if ((s8)g[0x77] != 0) {
        return;
    }
    fn_8015CD34();
    fn_8015D1C4();
    fn_800ACA60();
    fn_8015CD98();
}
