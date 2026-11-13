#include "types.h"

typedef struct {
    u8 pad00[0x08];
    u8 f08;
    u8 pad09[0x03];
    u32 f0C;
    u8 pad10[0x08];
    u8 f18;
    u8 pad19[0x0F];
    u8 f28;
    u8 pad29[0x0F];
    u8 f38;
} Entry;

typedef struct {
    u32 f00;
    u8 pad04[0x0C];
    Entry *f10;
} Holder;

typedef struct {
    u8 pad00[0xB8];
    u32 fB8;
    u8 padBC[0x210];
    Holder *p2CC;
} Obj;

extern u8 lbl_7_data_4E0[];
extern u8 lbl_7_bss_10[];
extern const f32 lbl_7_rodata_1B4;
extern const f32 lbl_7_rodata_1BC;
extern const f32 lbl_7_rodata_1C0;
extern const f32 lbl_7_rodata_1C4;
extern const f32 lbl_7_rodata_1C8;
extern const f32 lbl_7_rodata_1CC;
extern const f32 lbl_7_rodata_1D0;
extern const f32 lbl_7_rodata_1F4;
extern const f32 lbl_7_rodata_1F8;

extern void fn_80177604(void);
extern void fn_801775E4(void);
extern void fn_8018079C(f32, f32, f32, f32, f32, f32);
extern void fn_80176098(f32, f32, f32, f32);
extern void fn_80176218(s32);
extern void fn_8015D1C4(void);
extern void fn_801800C4(void *, void *, void *);
extern void fn_8_4DBC(void *);
extern void fn_80180218(s32, f32, f32, f32);
extern void fn_8017703C(f32, f32, f32, f32, f32, f32);

void fn_7_5FB0(Obj *a) {
    u8 *d = lbl_7_data_4E0;
    Entry *e;
    u8 *g;
    u32 idx;

    if (a->p2CC == 0) {
        return;
    }
    if (a->p2CC->f00 == 0) {
        return;
    }

    fn_80177604();
    fn_801775E4();
    fn_8018079C(lbl_7_rodata_1BC, lbl_7_rodata_1C0, lbl_7_rodata_1C4,
                lbl_7_rodata_1BC, lbl_7_rodata_1F4, lbl_7_rodata_1F8);
    fn_80176098(lbl_7_rodata_1BC, lbl_7_rodata_1BC, lbl_7_rodata_1BC,
                lbl_7_rodata_1BC);
    fn_80176218(3);
    fn_8015D1C4();
    fn_801800C4(d + 0x1E0, d + 0x1F0, d + 0x200);
    a->fB8 = 0;

    a->p2CC->f10->f08 = 0;
    a->p2CC->f10->f18 = 0;
    a->p2CC->f10->f28 = 0;
    a->p2CC->f10->f38 = 0;

    fn_8_4DBC((void *) a->p2CC->f00);
    fn_80177604();
    fn_801775E4();

    g = *(u8 **) lbl_7_bss_10;
    idx = *(u32 *) (g + 0xAC);
    e = (Entry *) ((u8 *) a->p2CC->f10 + (idx << 4));
    if (e->f08 == 0 && e->f0C != 0) {
        ((void (*)(Obj *)) e->f0C)(a);
    }

    fn_80177604();
    fn_80180218(0x2000, lbl_7_rodata_1C8, lbl_7_rodata_1CC, lbl_7_rodata_1D0);
    fn_8017703C(lbl_7_rodata_1BC, lbl_7_rodata_1BC, lbl_7_rodata_1C0,
                lbl_7_rodata_1C4, lbl_7_rodata_1BC, lbl_7_rodata_1B4);
}
