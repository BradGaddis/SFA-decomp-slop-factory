#include "types.h"

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" void fn_8001D100(f32);
extern "C" void fn_800213AC(u32, s32, s32, s32);
extern "C" void fn_8008436C(u32, s32, s32);
extern "C" void fn_80094D18(u32, s32);

extern "C" u8 lbl_802A2B60[];
extern "C" f32 lbl_80385B00;
extern "C" u8 lbl_80385EB0;
extern "C" u8 lbl_80385EB1;
extern "C" const f32 lbl_80388178;
extern "C" const f32 lbl_8038817C;
extern "C" f32 lbl_803881C4;
extern "C" const f32 lbl_803881C8;

extern "C" u32 fn_80078F8C(u32 arg0, u32 arg1) {
    u8 *p = (u8 *) arg0;
    u8 *t;

    if ((u32) (M2C_FIELD(arg0, s32 *, 0) + 0x10000) == 0xFFFF) {
        return 0xFFFFFFFF;
    }
    fn_800213AC(M2C_FIELD(arg0, u8 *, 0xE6), 1, 5, -1);
    M2C_FIELD(arg0, s8 *, 0x3A0) = 2;
    M2C_FIELD(arg0, s8 *, 0x3A2) = 0;
    f32 tc8 = lbl_803881C8;
    t = lbl_802A2B60 + ((M2C_FIELD(arg0, u8 *, 0x1FA) & 3) * 0x48);
    M2C_FIELD(t, s8 *, 0x11) = 0;
    M2C_FIELD(arg0, s8 *, 0x1FF) = 0;
    M2C_FIELD(arg0, s8 *, 0x367) = 1;
    M2C_FIELD(arg0, s16 *, 0xDE) = 0;
    M2C_FIELD(arg0, f32 *, 0x260) = tc8;
    M2C_FIELD(arg0, f32 *, 0x268) = lbl_80388178;
    M2C_FIELD(arg0, f32 *, 0x26C) = lbl_80388178;
    lbl_80385EB0 = 0;
    lbl_80385EB1 = 0;
    if ((lbl_802A2B60[0x13D] == 0) && (M2C_FIELD(arg0, s8 *, 0x1FA) == 0)) {
        fn_8001D100(lbl_803881C4);
    }
    fn_8008436C(arg0, 0, 0);
    if ((s32) arg1 != 0) {
        M2C_FIELD(arg0, s8 *, 0x1FE) = 0x16;
        fn_80094D18(M2C_FIELD(arg0, u32 *, 0x32C), 0x1C);
        fn_80094D18((u32) (p + 0x330), 0x1C);
        M2C_FIELD(arg0, s16 *, 0x360) = 0x1C;
        M2C_FIELD(arg0, s16 *, 0x362) = 0x1C;
        M2C_FIELD(arg0, s8 *, 0x1FC) = 0;
        M2C_FIELD(arg0, f32 *, 0x14C) = lbl_8038817C * lbl_80385B00;
    } else {
        M2C_FIELD(arg0, s8 *, 0x1FE) = 0x13;
        fn_80094D18(M2C_FIELD(arg0, u32 *, 0x32C), 0x1E);
        fn_80094D18((u32) (p + 0x330), 0x1E);
        M2C_FIELD(arg0, s16 *, 0x360) = 0x1E;
        M2C_FIELD(arg0, s16 *, 0x362) = 0x1E;
    }
    return 0;
}
