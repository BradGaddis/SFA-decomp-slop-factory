#include "types.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

extern u8 lbl_12_data_8D0;
extern f32 lbl_12_rodata_A58;
extern f32 lbl_12_rodata_A74;
extern u8 lbl_802B2900;
extern f32 lbl_80385B08;

extern void fn_8001DA20(s32, void *);
extern f32 fn_800284DC(void *, void *, void *, s32);
extern void fn_8003CFD0(void *, void *);
extern void fn_8008C92C(void *, void *, void *, void *, s32, s32, s32);
extern void fn_800FB880(void *);
extern void fn_80106CA8(void *);
extern void fn_80123F20(void *, void *);
extern void fn_801243BC(void *);
extern void fn_8015D1C4(void);
extern void fn_8015D214(s32);
extern void fn_8015D25C(void *);
extern void fn_8015D840(Vec3 *, f32, f32, f32);
extern void fn_8015D974(void);
extern void fn_8015E050(void);
extern void fn_8015E8A8(void *, void *, void *);
extern void fn_8015E904(void *, void *);
extern void fn_8015EA1C(void *, void *);
extern void fn_8015EAE8(void *, void *);
extern f32 fn_8015ECBC(void *, void *);
extern f32 fn_8015ECE4(void *);

typedef struct {
    s32 s10[3];
    s32 p1;
    f32 v20[3];
    s32 p2;
    s32 s30[3];
    s32 p3;
    f32 v40[3];
    s32 p4;
    f32 v50[3];
    s32 p5;
    f32 v60[3];
    s32 p6;
    f32 v70[3];
    s32 p7;
    f32 v80[3];
    s32 p8;
} Frm;

void fn_12_188C4(u8 *self) {
    Frm f __attribute__((aligned(16)));
    u8 *base = &lbl_12_data_8D0;
    s32 d;
    s32 c;
    volatile f32 t;

#define V10 (f.s10)
#define V20 (f.v20)
#define V30 (f.s30)
#define V40 (f.v40)
#define V50 (f.v50)
#define V60 (f.v60)
#define V70 (f.v70)
#define V80 (f.v80)

    if (*(u32 *) (*(u8 **) (self + 0x10)) != *(u32 *) (self + 0x160)) {
        fn_8003CFD0(&lbl_802B2900, self);
        return;
    }
    fn_801243BC(self + 0x1F8);
    fn_8015D214(*(s32 *) (self + 0x150));
    fn_8015EA1C(V70, base + 0x30);
    fn_8001DA20(0, V80);
    fn_80106CA8(V50);
    V80[0] += V50[0];
    V80[1] += V50[1];
    V80[2] += V50[2];
    fn_8015E904(V50, V50);
    fn_8015E8A8(V60, V80, V70);
    t = fn_8015ECE4(V60);
    fn_8015E904(V60, V60);
    fn_8015D214(*(s32 *) (self + 0x150));
    fn_8015E050();
    fn_8015EAE8(V60, V60);
    fn_80123F20(V30, V60);
    V30[1] = 0;
    V30[2] = 0;
    d = V30[0] - *(s32 *) (self + 0x1A0);
    c = -0x50;
    if (d >= -0x50) {
        c = d;
    }
    if (c > 0x50) {
        c = 0x50;
    } else {
        c = -0x50;
        if (d >= -0x50) {
            c = d;
        }
    }
    d = *(s32 *) (self + 0x90) + c;
    *(s32 *) (self + 0x90) = d;
    c = -0x7FFF;
    if (d >= -0x7FFF) {
        c = d;
    }
    if (c > 0) {
        c = 0;
    } else {
        c = -0x7FFF;
        if (d >= -0x7FFF) {
            c = d;
        }
    }
    *(s32 *) (self + 0x90) = c;
    *(f32 *) (self + 0x80) = V70[0];
    *(f32 *) (self + 0x84) = V70[1];
    *(f32 *) (self + 0x88) = V70[2];
    *(s32 *) (self + 0x1A0) = *(s32 *) (self + 0x90);
    *(s32 *) (self + 0x1A4) = *(s32 *) (self + 0x94);
    *(s32 *) (self + 0x1A8) = *(s32 *) (self + 0x98);
    fn_8015D1C4();
    fn_8015D840((Vec3 *) (base + 0x30), *(f32 *) (base + 0x30),
                *(f32 *) (base + 0x34), *(f32 *) (base + 0x38));
    V10[0] = *(s32 *) (self + 0x90);
    V10[1] = *(s32 *) (self + 0x94);
    V10[2] = *(s32 *) (self + 0x98);
    fn_800FB880(V10);
    fn_8015D25C(self + 0x40);
    fn_8015D214(*(s32 *) (self + 0x150));
    fn_8015D974();
    fn_8015D25C(self + 0x40);
    if (*(f32 *) (self + 0x11C) > lbl_12_rodata_A58) {
        *(f32 *) (self + 0x11C) = *(f32 *) (self + 0x11C) - lbl_80385B08;
    }
    fn_8015D214(*(s32 *) (self + 0x150));
    fn_8015EAE8(V40, base + 0x20);
    fn_8015E904(V40, V40);
    if (fn_8015ECBC(V40, V50) < lbl_12_rodata_A58 && t <= lbl_12_rodata_A74 &&
        *(f32 *) (self + 0x11C) <= lbl_12_rodata_A58) {
        fn_8015D214(*(s32 *) (self + 0x150));
        fn_8015EAE8(V20, base + 0x8);
        V20[0] += V70[0];
        V20[1] += V70[1];
        V20[2] += V70[2];
        *(f32 *) (self + 0x11C) = fn_800284DC(self, V20, V40, 0x3E);
    }
    fn_8008C92C(self + 0x80, self + 0x1D0, self + 0x1E8, self + 0x1C0, 0, 6, 0);
    fn_8001DA20(0, self + 0x1B0);
}