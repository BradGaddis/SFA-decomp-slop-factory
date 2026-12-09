#include "types.h"

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct Obj {
    u8 pad0[0xc0];
    f32 fc0;
    u8 padc4[4];
    s16 fc8;
    s16 fca;
    u8 padcc[4];
    s16 fd0;
    u8 padd2[0x66];
    s16 f138;
    u8 pad13a[0x10];
    s8 f14a;
    u8 pad14b[5];
    s16 f150;
    s16 f152;
    s16 f154;
    s16 f156;
    s16 f158;
    s16 f15a;
    u32 f15c;
    Vec3 f160[3];
    Vec3 f184[3];
    s16 a[3][3];
    s16 b[3][3];
    s16 f1cc;
    u8 pad1ce[0x32];
    u32 f200;
} Obj;

typedef struct Other {
    u8 pad[0x2c];
    f32 f2c;
} Other;

extern Obj *lbl_80385FA8;
extern s8 lbl_80385E0C;
extern Other *lbl_80385DD0;
__declspec(section ".data") extern M2C_UNK lbl_802346F0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const f32 lbl_803888B8;
extern const f32 lbl_80388954;
extern const f32 lbl_80388958;
extern const f32 lbl_8038895C;
extern const f32 lbl_80388960;

extern u32 fn_8008C074(u32, u32, u32, void *, f32);
extern u32 fn_80089B70(u32, f32, f32);
extern s32 fn_8008FD50(s16, s32);
extern void fn_8003E14C(s32, void *, void *, f32, u32);
extern void fn_8003E828(s32);
extern void fn_8003E878(s32);
extern u32 fn_8003CFD0(void *, u32);

s32 fn_8009C678(s32 arg0) {
    u8 *g;
    s16 var;
    s32 i;
    void *sp8[3];
    s32 v;

    g = (u8 *) &lbl_802346F0;
    if (lbl_80385FA8 == NULL) {
        goto block_29;
    }
    if (arg0 == 3) {
        goto block_11;
    }
    if (arg0 >= 3) {
        goto block_6;
    }
    if (arg0 == 1) {
        goto block_9;
    }
    if (arg0 >= 1) {
        goto block_10;
    }
    goto block_29;
block_6:
    if (arg0 == 5) {
        goto block_17;
    }
    if (arg0 >= 5) {
        goto block_29;
    }
    goto block_12;
block_9:
    lbl_80385FA8->fc8 = 1;
    lbl_80385FA8->fca = 0;
    goto block_29;
block_10:
    lbl_80385FA8->fc8 = 0;
    lbl_80385FA8->f138 = 1;
    lbl_80385FA8->fd0 = 0;
    fn_8008C074(0, 0, 0, (void *) (g + 0x598), lbl_80388954);
    return fn_80089B70(0, lbl_80388958, lbl_8038895C);
block_11:
    lbl_80385FA8->f138 = 0;
    goto block_29;
block_12:
    lbl_80385FA8->f14a = 1;
    lbl_80385FA8->f150 = (s16) (1 - lbl_80385FA8->f150);
    lbl_80385FA8->f152 = 0;
    lbl_80385FA8->f15c = 0;
    lbl_80385FA8->f154 = 0xE89;
    lbl_80385FA8->f156 = 0xE8A;
    lbl_80385FA8->f158 = 0xE8B;
    lbl_80385FA8->f15a = 0xE8C;
    lbl_80385E0C = 0;
    (&lbl_80385E0C)[1] = 0;
    (&lbl_80385E0C)[2] = 0;
    (&lbl_80385E0C)[3] = 0;
    for (i = 0; i < 3; i++) {
        lbl_80385FA8->f160[i].x = ((Vec3 *) (g + 0x6C))[i].x;
        lbl_80385FA8->f160[i].y = ((Vec3 *) (g + 0x6C))[i].y;
        lbl_80385FA8->f160[i].z = ((Vec3 *) (g + 0x6C))[i].z;
        lbl_80385FA8->a[i][0] = 0;
        lbl_80385FA8->a[i][1] = 0;
        lbl_80385FA8->a[i][2] = 0;
        lbl_80385FA8->a[i][1] = (s16) (i * 0x5555);
        lbl_80385FA8->f184[i].x = lbl_803888B8;
        lbl_80385FA8->f184[i].y = lbl_803888B8;
        lbl_80385FA8->f184[i].z = lbl_803888B8;
        lbl_80385FA8->b[i][0] = 0;
        lbl_80385FA8->b[i][1] = 0;
        lbl_80385FA8->b[i][2] = 0;
    }
    lbl_80385FA8->f1cc = -1;
    if (lbl_80385FA8 != NULL) {
        sp8[0] = (u8 *) lbl_80385FA8;
        sp8[1] = (u8 *) lbl_80385FA8 + 0x80;
        sp8[2] = (u8 *) lbl_80385FA8 + 0x90;
        fn_8003E14C(4, (void *) (g + 0x570), sp8, lbl_803888B8, 1);
        fn_8003E828(0x10);
        fn_8003E878(0x10);
    }
    return fn_8008FD50(6, 2);
block_17:
    v = (s32) ((u8 *) &lbl_802A2B60)[0x13C];
    if (v == 0xD) {
        goto block_25;
    }
    if (v >= 0xD) {
        goto block_22;
    }
    if (v == 0xB) {
        goto block_29;
    }
    if (v >= 0xB) {
        goto block_24;
    }
    goto block_29;
block_22:
    if (v >= 0xF) {
        goto block_29;
    }
    goto block_27;
block_24:
    fn_80089B70(0, lbl_80388958, lbl_803888B8);
    v = (s32) fn_8008C074(0, 0, 0, (void *) (g + 0x598), lbl_803888B8);
    lbl_80385FA8->f138 = 1;
    lbl_80385FA8->fc8 = 0;
    lbl_80385FA8->fc0 = lbl_803888B8;
    return v;
block_25:
    if (lbl_80385DD0 != NULL) {
        lbl_80385DD0->f2c = lbl_80388960;
    }
    goto block_29;
block_27:
    if (lbl_80385FA8->f200 != 0) {
        v = (s32) fn_8003CFD0((void *) &lbl_802B2900, lbl_80385FA8->f200);
        lbl_80385FA8->f200 = 0;
        return v;
    }
block_29:
    return arg0;
}
