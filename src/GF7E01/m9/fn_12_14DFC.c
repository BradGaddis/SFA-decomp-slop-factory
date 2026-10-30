#include "types.h"

typedef struct { u32 x, y, z; } Vec3;

extern void fn_8015D1C4(void);
extern void fn_8015D840(f32, f32, f32);
extern void fn_8015D8DC(f32, f32, f32);
extern void fn_800FB8C0(Vec3 *);
extern void fn_8015CD34(void);
extern void fn_8015D25C(void *);
extern void fn_80025C58(void *);
extern void fn_8015CD98(void);
extern f32 lbl_12_rodata_948[];
extern f32 lbl_12_rodata_93C[];
extern f32 lbl_12_rodata_94C[];

void fn_12_14DFC(u8 *arg0) {
    Vec3 v;
    f32 c;

    fn_8015D1C4();
    fn_8015D840(*(f32 *) (arg0 + 0x80), *(f32 *) (arg0 + 0x84), *(f32 *) (arg0 + 0x88));
    c = lbl_12_rodata_948[0];
    fn_8015D8DC(c, c, c);
    v = *(Vec3 *) (arg0 + 0x90);
    fn_800FB8C0(&v);
    fn_8015CD34();
    fn_8015D25C(arg0 + 0x40);
    fn_80025C58(arg0);
    fn_8015CD98();
    fn_8015D840(lbl_12_rodata_93C[0], lbl_12_rodata_94C[0], lbl_12_rodata_93C[0]);
    fn_8015D25C(arg0 + 0x40);
}
