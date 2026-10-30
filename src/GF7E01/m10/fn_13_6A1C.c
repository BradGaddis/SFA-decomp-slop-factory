#include "types.h"

typedef struct {
    f32 x, y;
    u16 z;
    u16 pad;
} S;

extern S lbl_13_data_160[];
extern const f32 lbl_13_rodata_724[];

s32 fn_13_6A1C(s32 unused, u8 *arg) {
    s32 i = (*(s16 *) (arg + 2)) & 3;

    lbl_13_data_160[i].x = (f32) (*(s16 *) (arg + 0x14)) / ((f32 *) lbl_13_rodata_724)[0];
    lbl_13_data_160[i].y = (f32) (*(s16 *) (arg + 0x16)) / ((f32 *) lbl_13_rodata_724)[0];
    lbl_13_data_160[i].z = (u16) (s32) (f32) (*(s16 *) (arg + 0x18));
    return 0;
}
