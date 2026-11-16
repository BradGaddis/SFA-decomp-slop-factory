#include "types.h"

typedef struct {
    s16 f0;
    s16 f2;
    s16 f4;
    s16 f6;
    u8 pad8[8];
} CfgEntry;

typedef struct {
    u8 pad000[0x04];
    u8 f04;
    u8 pad005[0x01];
    u16 f06;
    u8 pad008[0x06];
    s16 f00E;
    u8 pad010[0x0C];
    void *f01C;
    void *f020;
    void *f024;
    void *f028;
    void *f02C;
    u8 pad030[0x10];
    u8 mtx[0x84];
    void *f0C4;
    u16 f0C8;
    u8 pad0CA[0x16];
    s16 f0E0;
    s16 f0E2;
    s16 f0E4;
    s16 f0E6;
    s16 f0E8;
    u8 f0EA;
    u8 f0EB;
    u8 f0EC;
    u8 pad0ED[0x01];
    s16 f0EE;
    s16 f0F0;
    s16 f0F2;
    s16 f0F4;
    s16 f0F6;
    u8 node[0x38];
    f32 f130;
    f32 f134;
    f32 f138;
    u8 pad13C[0x0C];
    f32 f148;
    f32 f14C;
} Res;

extern CfgEntry lbl_8022C9B0[];
extern u8 lbl_802A2B60[];
extern u8 lbl_802B2900[];
extern u8 lbl_803884A8[8];
extern const f64 lbl_80388490;
extern const f32 lbl_803884B0;
extern const f32 lbl_80388478;
extern const f32 lbl_8038847C;

extern void *fn_8003D1D4(void *, void *, s32, u32);
extern void fn_8002010C(void *, s32, s16);
extern void fn_800139B8(void *, u32, u32, u32);
extern void fn_80011CCC(void *, void *);
extern void fn_80160E14(u32, s32, f32 *);
extern s16 fn_80067D2C(u32, void *, void *, s32, u32);
extern void fn_8008A384(void);
extern void fn_8008A6C4(void);
extern void fn_8008A6F0(void);
extern void fn_8008A27C(void);
extern void fn_8008A1DC(void);

Res *fn_8008A798(u32 a0, s32 a1, u32 a2, u32 a3, u32 a4, u32 a5, s32 a6, u32 a7,
                 u32 a8, u32 a9, f32 f) {
    Res *r;
    CfgEntry *cfg;
    f32 v[4];

    if ((a1 < 0) || (a1 >= 0x1f)) {
        return NULL;
    }
    cfg = &lbl_8022C9B0[a1];
    r = fn_8003D1D4(lbl_802B2900, (void *) a0, -1, 0x150);
    if (r != NULL) {
    r->f00E = 0x150;
    r->f01C = lbl_803884A8;
    r->f020 = fn_8008A384;
    fn_8002010C(r, 2, cfg->f0);
    r->f024 = fn_8008A6C4;
    r->f028 = fn_8008A6F0;
    r->f04 = 0xd;
    r->f0EA = 0;
    r->f0EB = 0;
    r->f0EC = 0;
    r->f0E0 = a1;
    if (lbl_802A2B60[0x13D] == 0) {
        r->f0E6 = cfg->f2;
        r->f0E8 = cfg->f4;
    } else {
        r->f0E6 = (s16) (lbl_803884B0 * (f32) cfg->f2);
        r->f0E8 = (s16) (lbl_803884B0 * (f32) cfg->f4);
    }
    r->f0E2 = a8;
    r->f0E4 = a9;
    r->f0F6 = cfg->f6;
    r->f06 = r->f06 | 1;
    r->f02C = fn_8008A27C;
    fn_800139B8(r->node, a3, a4, a2);
    fn_80011CCC(r->mtx, r->node);
    r->f0EE = a5;
    v[0] = lbl_80388478;
    v[1] = lbl_80388478;
    v[2] = lbl_80388478;
    v[3] = lbl_8038847C;
    fn_80160E14(a5, -1, v);
    r->f130 = v[0];
    r->f134 = v[1];
    r->f138 = v[2];
    r->f148 = v[3];
    r->f14C = f;
    r->f0F0 = a6;
    r->f0F2 = -1;
    r->f0F4 = -1;
    if (a6 != 0) {
        if (cfg->f6 & 1) {
            r->f0F2 = fn_80067D2C(a6, r, r->node, 0, 0x19FF);
        } else {
            r->f0F2 = fn_80067D2C(a6, r, r->node, 0, 0x29FF);
        }
    }
    if (r->f0E0 == 5) {
        r->f0F4 = fn_80067D2C(0x29C, r, r->node, 0, 0x200E);
    }
    r->f0C4 = fn_8008A1DC;
    r->f0C8 = r->f0C8 | 0x800;
    }
    return r;
}
