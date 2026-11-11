#include "types.h"

typedef struct {
    u8 pad_00[0xC];
    s16 f_0C;
    s16 f_0E;
    u8 pad_10[0x10];
} Tbl;

typedef struct {
    s32 x;
    s32 y;
} Vec2i;

void fn_801BBC70(Vec2i *out, Tbl *tbl, u8 *sub, s32 a, s32 b, s32 c);

void fn_801BC1FC(u8 *self, s32 arg1) {
    Tbl *tbl = (Tbl *) (self + 0x264);
    Vec2i pos;
    s32 end;
    s32 n;
    s32 i;
    s32 j;

    n = arg1 - 1;
    end = *(s32 *) (self + 0x334);
    *(s32 *) (self + 0x334) = end - n;
    *(s32 *) (self + 0x33C) = *(s32 *) (self + 0x33C) - n;
    while (*(s32 *) (self + 0x33C) < 0) {
        *(s32 *) (self + 0x33C) = *(s32 *) (self + 0x33C) + *(s32 *) (self + 0x1D8);
        *(s32 *) (self + 0x338) = *(s32 *) (self + 0x338) - 1;
    }
    for (; *(s32 *) (self + 0x334) < end;
         *(s32 *) (self + 0x334) = *(s32 *) (self + 0x334) + 1) {
        i = *(s32 *) (self + 0x33C);
        j = *(s32 *) (self + 0x338);
        pos.x = (i * 8) + (j * 8 * tbl->f_0C);
        pos.y = (i * 0x10) + (j * 0x10 * tbl->f_0E);
        fn_801BBC70(&pos, tbl, (u8 *) tbl + 0x10, j * 0x10, i * 0x10, i * 8);
        *(s32 *) (self + 0x33C) = *(s32 *) (self + 0x33C) + 1;
        if (*(s32 *) (self + 0x33C) >= *(s32 *) (self + 0x1D8)) {
            *(s32 *) (self + 0x33C) = 0;
            *(s32 *) (self + 0x338) = *(s32 *) (self + 0x338) + 1;
        }
    }
}
