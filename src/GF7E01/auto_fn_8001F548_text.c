#include "types.h"

extern const f32 lbl_80386EF8;
extern const f32 lbl_80386EFC;
extern u8 *fn_8001DB04(s32);
extern void memset(void *, s32, u32);
extern void fn_80025960(void *, void *);

s32 fn_8001F548(u8 *arg0, s32 arg1) {
    u8 s1[0x2C];
    u8 s2[0x24];
    u8 *p;
    s16 tag;

    switch (arg1) {
    case 0:
        tag = 0x61;
        break;
    case 1:
        tag = 0x62;
        break;
    default:
        tag = 0x63;
        break;
    }
    p = fn_8001DB04(0);
    if (p != NULL) {
    memset(s1, 0, 0x2C);
    M2C_FIELD(s1, u8 **, 0) = arg0;
    M2C_FIELD(s1, f32 *, 4) = M2C_FIELD(arg0, f32 *, 0x70);
    M2C_FIELD(s1, f32 *, 8) = M2C_FIELD(arg0, f32 *, 0x74);
    M2C_FIELD(s1, f32 *, 0xC) = M2C_FIELD(arg0, f32 *, 0x78);
    M2C_FIELD(s1, f32 *, 0x10) = lbl_80386EF8;
    M2C_FIELD(s1, u8 *, 0x20) = 1;
    M2C_FIELD(s1, u32 *, 0x24) = 0x70;
    M2C_FIELD(s1, s16 *, 0x28) = tag;
    M2C_FIELD(s1, u8 *, 0x2A) = 5;
    memset(s2, 0, 0x24);
    M2C_FIELD(s2, u8 **, 0) = p;
    M2C_FIELD(s2, f32 *, 4) = lbl_80386EF8;
    M2C_FIELD(s2, f32 *, 8) = M2C_FIELD(arg0, f32 *, 0x70);
    M2C_FIELD(s2, f32 *, 0xC) = M2C_FIELD(arg0, f32 *, 0x74);
    M2C_FIELD(s2, f32 *, 0x10) = M2C_FIELD(arg0, f32 *, 0x78);
    M2C_FIELD(s2, f32 *, 0x14) = lbl_80386EFC;
    M2C_FIELD(s2, f32 *, 0x18) = lbl_80386EF8;
    M2C_FIELD(s2, f32 *, 0x1C) = lbl_80386EFC;
    M2C_FIELD(s2, u8 *, 0x20) = 0x1E;
    fn_80025960(s1, s2);
        return 1;
    }
    return 0;
}
