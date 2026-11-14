#include "types.h"

typedef struct { f32 x, y, z; } Vec3;

typedef struct {
    u8 pad00[8];
    u32 p08;
    u8 pad0C[6];
    s16 s12;
    u32 p14;
    u32 p18;
} Row;

typedef struct {
    u8 pad00[8];
    u32 p08;
    u8 pad0C[0x1C];
    s16 s28;
} Mgr;

extern "C" Mgr *lbl_80385DD0;
extern "C" s32 fn_80015AB8(s32);

extern "C" s32 fn_8006F028(s32 idx, s32 sub, Vec3 *out, s16 *out2) {
    Mgr *m = lbl_80385DD0;
    Row *row;
    s32 off;

    if (!(m == 0)) {
        return 0;
    }
        return -1;
        }
        if (idx < 0 || idx >= m->s28) {
        return -1;
        }
        row = (Row *)(m->p08 + idx * 0x30);
        if (sub >= row->s12) {
        return -1;
        }
        if (sub < 0) {
        sub = (row->s12 * fn_80015AB8(2)) >> 16;
        }
        if (row->p14 == 0) {
        return -1;
        }
        off = sub * 0xC;
        out->x = *(f32 *)((u8 *)row->p14 + off);
        out->y = *(f32 *)((u8 *)row->p14 + off + 4);
        out->z = *(f32 *)((u8 *)row->p14 + off + 8);
        if (row->p18 == 0) {
        out2[0] = 0;
        out2[1] = 0;
        out2[2] = 0;
        } else {
        out2[0] = *(s16 *)((u8 *)row->p18 + sub * 6);
        out2[1] = *(s16 *)((u8 *)row->p18 + sub * 6 + 2);
        out2[2] = *(s16 *)((u8 *)row->p18 + sub * 6 + 4);
}
