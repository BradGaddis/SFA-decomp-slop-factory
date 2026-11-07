#define fn_80050DD8__FPUc fn_80050DD8
#include "types.h"

typedef struct {
    s32 a;
    s32 b;
} Pair;

typedef struct {
    u8 pad10D[0x10D];
    u8 pad : 5;
    u8 b2 : 1;
    u8 b1 : 1;
    u8 b0 : 1;
} BF_10D;

extern "C" {
extern "C" u8 lbl_802A2B60[];
extern "C" const f32 lbl_8038780C;
extern "C" const f32 lbl_80387814;
extern "C" const f32 lbl_80387818;
extern "C" const f32 lbl_80387840;
void fn_80042068(u32, void *, s32, f32);
void fn_80047A90(void *);
void fn_800D32DC(void *, s32, s32, f32, f32);
void fn_800CA5C4(void *, s32);
void fn_80047C18(void *, s32);
}

s32 fn_80050DD8(u8 *arg0) {
    Pair p;
    s32 a;
    s32 b;
    u32 n;
    s32 v;

    fn_80042068((u32)M2C_FIELD(arg0, u8 *, 0xE6), arg0, 0, lbl_80387814);
    fn_80047A90(arg0);
    M2C_FIELD(arg0, u8 *, 0x2D0) = 0;
    M2C_FIELD(arg0, u8 *, 0x2D1) = 0;
    M2C_FIELD(arg0, f32 *, 0x2E0) = lbl_8038780C;
    M2C_FIELD(arg0, f32 *, 0x2DC) = lbl_8038780C;
    M2C_FIELD(arg0, f32 *, 0x2D8) = lbl_8038780C;
    M2C_FIELD(arg0, f32 *, 0x2E4) = lbl_8038780C;
    M2C_FIELD(arg0, f32 *, 0x2F0) = lbl_8038780C;
    M2C_FIELD(arg0, f32 *, 0x2EC) = lbl_8038780C;
    M2C_FIELD(arg0, f32 *, 0x2E8) = lbl_8038780C;
    M2C_FIELD(arg0, f32 *, 0x2F4) = lbl_8038780C;
    M2C_FIELD(arg0, f32 *, 0x2F8) = lbl_8038780C;
    M2C_FIELD(arg0, f32 *, 0x2FC) = lbl_8038780C;
    M2C_FIELD(arg0, f32 *, 0x330) = lbl_80387818;
    M2C_FIELD(arg0, u8 *, 0x334) = 2;
    M2C_FIELD(arg0, u8 *, 0x335) = 0;
    M2C_FIELD(arg0, u8 *, 0x336) = 0;
    M2C_FIELD(arg0, f32 *, 0x338) = lbl_8038780C;
    a = M2C_FIELD(arg0, s32 *, 0x3DC);
    b = M2C_FIELD(arg0, s32 *, 0x3E0);
    p.a = a;
    p.b = b;
    fn_800D32DC(&p, 0, a, lbl_8038780C, lbl_80387840);
    M2C_FIELD(arg0, s32 *, 0x3DC) = 0;
    n = (u32)M2C_FIELD(arg0, s32 *, 0x3DC);
    v = (n != 0) ? *(s32 *)n : -1;
    M2C_FIELD(arg0, s32 *, 0x3E0) = v;
    fn_800CA5C4(arg0, 0);
    M2C_FIELD(arg0, u8 *, 0x3D0) = 1;
    ((BF_10D *) arg0)->b2 = 0;
    ((BF_10D *) arg0)->b1 = 0;
    if (lbl_802A2B60[0x13D] == 0 && lbl_802A2B60[0x13E] == 1) {
        fn_80047C18(arg0, 10);
    } else {
        fn_80047C18(arg0, 3);
    }
    return 0;
}
