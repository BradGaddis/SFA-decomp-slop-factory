#include "types.h"

extern void fn_800A22A8();
extern void *fn_8003D1D4();
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern u32 lbl_80386018;
extern const f32 lbl_80388BC0;
extern const f32 lbl_80388BC4;
extern const f32 lbl_80388BC8;

typedef struct UnkA2210 {
    u8 pad_00[0x04];
    s8 f04;                  /* 0x04 */
    u8 pad_05[0x28 - 0x05];
    void (*f28)(void);       /* 0x28 */
    u8 pad_2C[0x40 - 0x2C];
    f32 f40;                 /* 0x40 */
    f32 f44;                 /* 0x44 */
    f32 f48;                 /* 0x48 */
    f32 f4C;                 /* 0x4C */
    f32 f50;                 /* 0x50 */
    f32 f54;                 /* 0x54 */
    f32 f58;                 /* 0x58 */
    f32 f5C;                 /* 0x5C */
    u8 pad_60[0x70 - 0x60];
    f32 f70;                 /* 0x70 */
    f32 f74;                 /* 0x74 */
    f32 f78;                 /* 0x78 */
    u8 pad_7C[0x80 - 0x7C];
    f32 f80;                 /* 0x80 */
    f32 f84;                 /* 0x84 */
    f32 f88;                 /* 0x88 */
} UnkA2210;

u32 fn_800A2210(u32 arg0) {
    UnkA2210 *obj;
    u32 temp_r3;

    temp_r3 = (u32) fn_8003D1D4(&lbl_802B2900, arg0, -1, 0x120);
    if (temp_r3 != 0) {
        obj = (UnkA2210 *) temp_r3;
        lbl_80386018 = temp_r3;
        obj->f28 = fn_800A22A8;
        obj->f04 = 0;
        obj->f40 = lbl_80388BC0;
        obj->f44 = lbl_80388BC4;
        obj->f48 = lbl_80388BC8;
        obj->f4C = lbl_80388BC8;
        obj->f50 = lbl_80388BC0;
        obj->f54 = lbl_80388BC4;
        obj->f58 = lbl_80388BC8;
        obj->f5C = lbl_80388BC8;
        obj->f70 = lbl_80388BC0;
        obj->f74 = lbl_80388BC8;
        obj->f78 = lbl_80388BC0;
        obj->f80 = lbl_80388BC0;
        obj->f84 = lbl_80388BC0;
        obj->f88 = lbl_80388BC8;
    }
    return temp_r3;
}
