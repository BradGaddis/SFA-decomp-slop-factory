#include "types.h"

typedef struct { u8 pad[0x220]; f32 x, y, z; } Src;
typedef struct { f32 x, y, z; } Vec;

extern Src *lbl_80386360;
extern f32 lbl_80389F70;
extern u8 fn_80106D18[];

void fn_80106CA8(Vec *arg0) {
    if (lbl_80386360 == 0) {
        f32 v = lbl_80389F70;
        arg0->z = v;
        arg0->y = v;
        arg0->x = v;
    } else {
        arg0->x = lbl_80386360->x;
        arg0->y = lbl_80386360->y;
        arg0->z = lbl_80386360->z;
    }
}
u8* jumptable_8025EA30[32] = {
    (u8*) fn_80106D18 + 0x40, (u8*) fn_80106D18 + 0x98,
    (u8*) fn_80106D18 + 0x48, (u8*) fn_80106D18 + 0x50,
    (u8*) fn_80106D18 + 0x58, (u8*) fn_80106D18 + 0x98,
    (u8*) fn_80106D18 + 0x98, (u8*) fn_80106D18 + 0x98,
    (u8*) fn_80106D18 + 0x98, (u8*) fn_80106D18 + 0x98,
    (u8*) fn_80106D18 + 0x98, (u8*) fn_80106D18 + 0x98,
    (u8*) fn_80106D18 + 0x98, (u8*) fn_80106D18 + 0x98,
    (u8*) fn_80106D18 + 0x98, (u8*) fn_80106D18 + 0x60,
    (u8*) fn_80106D18 + 0x98, (u8*) fn_80106D18 + 0x68,
    (u8*) fn_80106D18 + 0x70, (u8*) fn_80106D18 + 0x98,
    (u8*) fn_80106D18 + 0x98, (u8*) fn_80106D18 + 0x78,
    (u8*) fn_80106D18 + 0x80, (u8*) fn_80106D18 + 0x98,
    (u8*) fn_80106D18 + 0x98, (u8*) fn_80106D18 + 0x98,
    (u8*) fn_80106D18 + 0x98, (u8*) fn_80106D18 + 0x98,
    (u8*) fn_80106D18 + 0x98, (u8*) fn_80106D18 + 0x88,
    (u8*) fn_80106D18 + 0x98, (u8*) fn_80106D18 + 0x90,
};
