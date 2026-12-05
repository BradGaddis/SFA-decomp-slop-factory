#include "types.h"

s32 fn_8003C8FC();
u32 fn_8003D1D4();
__declspec(section ".data") extern M2C_UNK lbl_80227618;
__declspec(section ".data") extern M2C_UNK lbl_80227558;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const f32 lbl_8038775C;
extern const f32 lbl_80387770;
extern const f32 lbl_8038777C;
extern void fn_80048954();
extern void fn_800489A8();
extern void fn_800490A0();
extern void fn_800490CC();

u32 fn_800483B8(u8 *arg0, s32 arg1) {
    u32 obj;
    s32 i;

    M2C_FIELD(arg0, s8 *, 0x154) = (s8) arg1;
    if (arg1 == 2) {
        M2C_FIELD(arg0, s8 *, 0x155) = 1;
    } else {
        M2C_FIELD(arg0, s8 *, 0x155) = 0;
    }
    M2C_FIELD(arg0, s8 *, 0x156) = 1;
    M2C_FIELD(arg0, s8 *, 0x157) = 1;
    M2C_FIELD(arg0, s8 *, 0x158) = 1;
    M2C_FIELD(arg0, s8 *, 0x159) = 0;
    M2C_FIELD(arg0, f32 *, 0x1bc) = lbl_8038777C;
    M2C_FIELD(arg0, s8 *, 0x15a) = 0;
    M2C_FIELD(arg0, f32 *, 0x1c0) = lbl_8038777C;
    M2C_FIELD(arg0, s8 *, 0x15b) = 0;
    M2C_FIELD(arg0, f32 *, 0x164) = lbl_8038775C;
    M2C_FIELD(arg0, f32 *, 0x160) = lbl_8038775C;
    M2C_FIELD(arg0, f32 *, 0x15c) = lbl_8038775C;
    M2C_FIELD(arg0, f32 *, 0x198) = lbl_8038775C;
    M2C_FIELD(arg0, f32 *, 0x19c) = lbl_80387770;
    M2C_FIELD(arg0, f32 *, 0x1a4) = lbl_8038775C;
    M2C_FIELD(arg0, f32 *, 0x1a0) = lbl_8038775C;
    M2C_FIELD(arg0, M2C_UNK **, 0x1a8) = NULL;
    {
        M2C_UNK *p = M2C_FIELD(arg0, M2C_UNK **, 0x1a8);
        M2C_FIELD(arg0, s32 *, 0x1ac) = p ? *p : -1;
    }
    M2C_FIELD(arg0, M2C_UNK **, 0x1dc) = NULL;
    {
        M2C_UNK *p = M2C_FIELD(arg0, M2C_UNK **, 0x1dc);
        M2C_FIELD(arg0, s32 *, 0x1e0) = p ? *p : -1;
    }
    {
        s32 z = 0;
        M2C_FIELD(arg0, s8 *, 0x1f6) = z;
        M2C_FIELD(arg0, f32 *, 0x1b0) = lbl_8038775C;
        M2C_FIELD(arg0, f32 *, 0x1b4) = lbl_8038775C;
        M2C_FIELD(arg0, s16 *, 0x1e8) = z;
        M2C_FIELD(arg0, s16 *, 0x1e6) = z;
        M2C_FIELD(arg0, s16 *, 0x1e4) = z;
        M2C_FIELD(arg0, f32 *, 0x1ec) = lbl_8038775C;
        M2C_FIELD(arg0, s16 *, 0x1f0) = z;
        M2C_FIELD(arg0, s16 *, 0x1f2) = 0x100;
        M2C_FIELD(arg0, s16 *, 0x1f4) = (s16) (fn_8003C8FC(z) * 0x600);
    }
    M2C_FIELD(arg0, s8 *, 0x1f7) = 0;
    M2C_FIELD(arg0, s16 *, 0x1f8) = 0;
    M2C_FIELD(arg0, s32 *, 0x1fc) = 0;
    M2C_FIELD(arg0, f32 *, 0x200) = lbl_8038775C;
    M2C_FIELD(arg0, f32 *, 0x204) = lbl_8038775C;
    M2C_FIELD(arg0, s32 *, 0x168) = 0;
    M2C_FIELD(arg0, s32 *, 0x16c) = 0;
    M2C_FIELD(arg0, s32 *, 0x170) = 0;
    M2C_FIELD(arg0, s32 *, 0x174) = 0;
    M2C_FIELD(arg0, s32 *, 0x178) = 0;
    M2C_FIELD(arg0, s32 *, 0x17c) = 0;
    M2C_FIELD(arg0, s32 *, 0x180) = 0;
    M2C_FIELD(arg0, s32 *, 0x184) = 0;
    M2C_FIELD(arg0, s32 *, 0x188) = 0;
    M2C_FIELD(arg0, s32 *, 0x18c) = 0;
    M2C_FIELD(arg0, s32 *, 0x190) = 0;
    M2C_FIELD(arg0, s32 *, 0x194) = 0;
    obj = fn_8003D1D4(&lbl_802B2900, (s32) arg0, -1, 0x3a0);
    if (obj != 0) {
        M2C_FIELD(obj, M2C_UNK **, 0x20) = (int *)(&fn_800490CC);
        M2C_FIELD(obj, M2C_UNK **, 0x28) = (int *)(&fn_800490A0);
        if (arg1 == 2) {
            for (i = 0; i < 2; i++) {
                u8 *src = (u8 *)&lbl_80227618 + i * 0x30;
                u8 *dst = (u8 *)obj + i * 0x180;
        M2C_FIELD((u8*)(dst) + 0x80, f32 *, 0x0) = M2C_FIELD(src, f32 *, 0x4);
        M2C_FIELD((u8*)(dst) + 0x80, f32 *, 0x4) = M2C_FIELD(src, f32 *, 0x8);
        M2C_FIELD((u8*)(dst) + 0x80, f32 *, 0x8) = M2C_FIELD(src, f32 *, 0xc);
        M2C_FIELD((u8*)(dst) + 0x80, s32 *, 0x18) = 0;
        M2C_FIELD((u8*)(dst) + 0x80, s32 *, 0x14) = 0;
        M2C_FIELD((u8*)(dst) + 0x80, s32 *, 0x10) = 0;
        M2C_FIELD((u8*)(dst) + 0x80, f32 *, 0x24) = lbl_80387770;
        M2C_FIELD((u8*)(dst) + 0x80, f32 *, 0x20) = lbl_80387770;
        M2C_FIELD((u8*)(dst) + 0x80, f32 *, 0x1c) = lbl_80387770;
        M2C_FIELD((u8*)(dst) + 0x80, s8 *, 0x2c) = 0;
        M2C_FIELD((u8*)(dst) + 0x80, s16 *, 0x30) = 0;
        ((M2C_UNK **) (arg0))[0x5a + i * 3 + 0] = (int*)((u8*)(dst) + 0x40);
        M2C_FIELD((u8*)(dst) + 0x100, f32 *, 0x0) = M2C_FIELD(src, f32 *, 0x14);
        M2C_FIELD((u8*)(dst) + 0x100, f32 *, 0x4) = M2C_FIELD(src, f32 *, 0x18);
        M2C_FIELD((u8*)(dst) + 0x100, f32 *, 0x8) = M2C_FIELD(src, f32 *, 0x1c);
        M2C_FIELD((u8*)(dst) + 0x100, s32 *, 0x18) = 0;
        M2C_FIELD((u8*)(dst) + 0x100, s32 *, 0x14) = 0;
        M2C_FIELD((u8*)(dst) + 0x100, s32 *, 0x10) = 0;
        M2C_FIELD((u8*)(dst) + 0x100, f32 *, 0x24) = lbl_80387770;
        M2C_FIELD((u8*)(dst) + 0x100, f32 *, 0x20) = lbl_80387770;
        M2C_FIELD((u8*)(dst) + 0x100, f32 *, 0x1c) = lbl_80387770;
        M2C_FIELD((u8*)(dst) + 0x100, s8 *, 0x2c) = 0;
        M2C_FIELD((u8*)(dst) + 0x100, s16 *, 0x30) = 0;
        ((M2C_UNK **) (arg0))[0x5a + i * 3 + 1] = (int*)((u8*)(dst) + 0xc0);
        M2C_FIELD((u8*)(dst) + 0x180, f32 *, 0x0) = M2C_FIELD(src, f32 *, 0x24);
        M2C_FIELD((u8*)(dst) + 0x180, f32 *, 0x4) = M2C_FIELD(src, f32 *, 0x28);
        M2C_FIELD((u8*)(dst) + 0x180, f32 *, 0x8) = M2C_FIELD(src, f32 *, 0x2c);
        M2C_FIELD((u8*)(dst) + 0x180, s32 *, 0x18) = 0;
        M2C_FIELD((u8*)(dst) + 0x180, s32 *, 0x14) = 0;
        M2C_FIELD((u8*)(dst) + 0x180, s32 *, 0x10) = 0;
        M2C_FIELD((u8*)(dst) + 0x180, f32 *, 0x24) = lbl_80387770;
        M2C_FIELD((u8*)(dst) + 0x180, f32 *, 0x20) = lbl_80387770;
        M2C_FIELD((u8*)(dst) + 0x180, f32 *, 0x1c) = lbl_80387770;
        M2C_FIELD((u8*)(dst) + 0x180, s8 *, 0x2c) = 0;
        M2C_FIELD((u8*)(dst) + 0x180, s16 *, 0x30) = 0;
        ((M2C_UNK **) (arg0))[0x5a + i * 3 + 2] = (int*)((u8*)(dst) + 0x140);
            }
        } else {
            for (i = 0; i < 2; i++) {
                u8 *src = (u8 *)&lbl_80227558 + i * 0x30;
                u8 *dst = (u8 *)obj + i * 0x180;
        M2C_FIELD((u8*)(dst) + 0x80, f32 *, 0x0) = M2C_FIELD(src, f32 *, 0x4);
        M2C_FIELD((u8*)(dst) + 0x80, f32 *, 0x4) = M2C_FIELD(src, f32 *, 0x8);
        M2C_FIELD((u8*)(dst) + 0x80, f32 *, 0x8) = M2C_FIELD(src, f32 *, 0xc);
        M2C_FIELD((u8*)(dst) + 0x80, s32 *, 0x18) = 0;
        M2C_FIELD((u8*)(dst) + 0x80, s32 *, 0x14) = 0;
        M2C_FIELD((u8*)(dst) + 0x80, s32 *, 0x10) = 0;
        M2C_FIELD((u8*)(dst) + 0x80, f32 *, 0x24) = lbl_80387770;
        M2C_FIELD((u8*)(dst) + 0x80, f32 *, 0x20) = lbl_80387770;
        M2C_FIELD((u8*)(dst) + 0x80, f32 *, 0x1c) = lbl_80387770;
        M2C_FIELD((u8*)(dst) + 0x80, s8 *, 0x2c) = 0;
        M2C_FIELD((u8*)(dst) + 0x80, s16 *, 0x30) = 0;
        ((M2C_UNK **) (arg0))[0x5a + i * 3 + 0] = (int*)((u8*)(dst) + 0x40);
        M2C_FIELD((u8*)(dst) + 0x100, f32 *, 0x0) = M2C_FIELD(src, f32 *, 0x14);
        M2C_FIELD((u8*)(dst) + 0x100, f32 *, 0x4) = M2C_FIELD(src, f32 *, 0x18);
        M2C_FIELD((u8*)(dst) + 0x100, f32 *, 0x8) = M2C_FIELD(src, f32 *, 0x1c);
        M2C_FIELD((u8*)(dst) + 0x100, s32 *, 0x18) = 0;
        M2C_FIELD((u8*)(dst) + 0x100, s32 *, 0x14) = 0;
        M2C_FIELD((u8*)(dst) + 0x100, s32 *, 0x10) = 0;
        M2C_FIELD((u8*)(dst) + 0x100, f32 *, 0x24) = lbl_80387770;
        M2C_FIELD((u8*)(dst) + 0x100, f32 *, 0x20) = lbl_80387770;
        M2C_FIELD((u8*)(dst) + 0x100, f32 *, 0x1c) = lbl_80387770;
        M2C_FIELD((u8*)(dst) + 0x100, s8 *, 0x2c) = 0;
        M2C_FIELD((u8*)(dst) + 0x100, s16 *, 0x30) = 0;
        ((M2C_UNK **) (arg0))[0x5a + i * 3 + 1] = (int*)((u8*)(dst) + 0xc0);
        M2C_FIELD((u8*)(dst) + 0x180, f32 *, 0x0) = M2C_FIELD(src, f32 *, 0x24);
        M2C_FIELD((u8*)(dst) + 0x180, f32 *, 0x4) = M2C_FIELD(src, f32 *, 0x28);
        M2C_FIELD((u8*)(dst) + 0x180, f32 *, 0x8) = M2C_FIELD(src, f32 *, 0x2c);
        M2C_FIELD((u8*)(dst) + 0x180, s32 *, 0x18) = 0;
        M2C_FIELD((u8*)(dst) + 0x180, s32 *, 0x14) = 0;
        M2C_FIELD((u8*)(dst) + 0x180, s32 *, 0x10) = 0;
        M2C_FIELD((u8*)(dst) + 0x180, f32 *, 0x24) = lbl_80387770;
        M2C_FIELD((u8*)(dst) + 0x180, f32 *, 0x20) = lbl_80387770;
        M2C_FIELD((u8*)(dst) + 0x180, f32 *, 0x1c) = lbl_80387770;
        M2C_FIELD((u8*)(dst) + 0x180, s8 *, 0x2c) = 0;
        M2C_FIELD((u8*)(dst) + 0x180, s16 *, 0x30) = 0;
        ((M2C_UNK **) (arg0))[0x5a + i * 3 + 2] = (int*)((u8*)(dst) + 0x140);
            }
        }
    }
    obj = fn_8003D1D4(&lbl_802B2900, (s32) arg0, -1, 0x380);
    if (obj != 0) {
        M2C_FIELD(obj, M2C_UNK **, 0x20) = (int *)(&fn_800489A8);
        M2C_FIELD(obj, M2C_UNK **, 0x28) = (int *)(&fn_80048954);
        if (arg1 == 2) {
            for (i = 0; i < 6; i += 2) {
                u8 *dst = (u8 *)obj + (i * 0x80);
                u8 *s1 = (u8 *)&lbl_80227618 + (i + 6) * 0x10;
                u8 *s2 = (u8 *)&lbl_80227618 + (i + 7) * 0x10;
        M2C_FIELD((u8*)(dst) + 0x80, f32 *, 0x0) = M2C_FIELD(s1, f32 *, 0x4);
        M2C_FIELD((u8*)(dst) + 0x80, f32 *, 0x4) = M2C_FIELD(s1, f32 *, 0x8);
        M2C_FIELD((u8*)(dst) + 0x80, f32 *, 0x8) = M2C_FIELD(s1, f32 *, 0xc);
        M2C_FIELD((u8*)(dst) + 0x80, s32 *, 0x18) = 0;
        M2C_FIELD((u8*)(dst) + 0x80, s32 *, 0x14) = 0;
        M2C_FIELD((u8*)(dst) + 0x80, s32 *, 0x10) = 0;
        M2C_FIELD((u8*)(dst) + 0x80, f32 *, 0x24) = lbl_80387770;
        M2C_FIELD((u8*)(dst) + 0x80, f32 *, 0x20) = lbl_80387770;
        M2C_FIELD((u8*)(dst) + 0x80, f32 *, 0x1c) = lbl_80387770;
        M2C_FIELD((u8*)(dst) + 0x80, s8 *, 0x2c) = 0;
        M2C_FIELD((u8*)(dst) + 0x80, s16 *, 0x30) = 0;
        ((M2C_UNK **) (arg0))[0x60 + i + 0] = (int*)((u8*)(dst) + 0x40);
        M2C_FIELD((u8*)(dst) + 0x100, f32 *, 0x0) = M2C_FIELD(s2, f32 *, 0x4);
        M2C_FIELD((u8*)(dst) + 0x100, f32 *, 0x4) = M2C_FIELD(s2, f32 *, 0x8);
        M2C_FIELD((u8*)(dst) + 0x100, f32 *, 0x8) = M2C_FIELD(s2, f32 *, 0xc);
        M2C_FIELD((u8*)(dst) + 0x100, s32 *, 0x18) = 0;
        M2C_FIELD((u8*)(dst) + 0x100, s32 *, 0x14) = 0;
        M2C_FIELD((u8*)(dst) + 0x100, s32 *, 0x10) = 0;
        M2C_FIELD((u8*)(dst) + 0x100, f32 *, 0x24) = lbl_80387770;
        M2C_FIELD((u8*)(dst) + 0x100, f32 *, 0x20) = lbl_80387770;
        M2C_FIELD((u8*)(dst) + 0x100, f32 *, 0x1c) = lbl_80387770;
        M2C_FIELD((u8*)(dst) + 0x100, s8 *, 0x2c) = 0;
        M2C_FIELD((u8*)(dst) + 0x100, s16 *, 0x30) = 0;
        ((M2C_UNK **) (arg0))[0x60 + i + 1] = (int*)((u8*)(dst) + 0xc0);
            }
        } else {
            for (i = 0; i < 6; i += 2) {
                u8 *dst = (u8 *)obj + (i * 0x80);
                u8 *s1 = (u8 *)&lbl_80227558 + (i + 6) * 0x10;
                u8 *s2 = (u8 *)&lbl_80227558 + (i + 7) * 0x10;
        M2C_FIELD((u8*)(dst) + 0x80, f32 *, 0x0) = M2C_FIELD(s1, f32 *, 0x4);
        M2C_FIELD((u8*)(dst) + 0x80, f32 *, 0x4) = M2C_FIELD(s1, f32 *, 0x8);
        M2C_FIELD((u8*)(dst) + 0x80, f32 *, 0x8) = M2C_FIELD(s1, f32 *, 0xc);
        M2C_FIELD((u8*)(dst) + 0x80, s32 *, 0x18) = 0;
        M2C_FIELD((u8*)(dst) + 0x80, s32 *, 0x14) = 0;
        M2C_FIELD((u8*)(dst) + 0x80, s32 *, 0x10) = 0;
        M2C_FIELD((u8*)(dst) + 0x80, f32 *, 0x24) = lbl_80387770;
        M2C_FIELD((u8*)(dst) + 0x80, f32 *, 0x20) = lbl_80387770;
        M2C_FIELD((u8*)(dst) + 0x80, f32 *, 0x1c) = lbl_80387770;
        M2C_FIELD((u8*)(dst) + 0x80, s8 *, 0x2c) = 0;
        M2C_FIELD((u8*)(dst) + 0x80, s16 *, 0x30) = 0;
        ((M2C_UNK **) (arg0))[0x60 + i + 0] = (int*)((u8*)(dst) + 0x40);
        M2C_FIELD((u8*)(dst) + 0x100, f32 *, 0x0) = M2C_FIELD(s2, f32 *, 0x4);
        M2C_FIELD((u8*)(dst) + 0x100, f32 *, 0x4) = M2C_FIELD(s2, f32 *, 0x8);
        M2C_FIELD((u8*)(dst) + 0x100, f32 *, 0x8) = M2C_FIELD(s2, f32 *, 0xc);
        M2C_FIELD((u8*)(dst) + 0x100, s32 *, 0x18) = 0;
        M2C_FIELD((u8*)(dst) + 0x100, s32 *, 0x14) = 0;
        M2C_FIELD((u8*)(dst) + 0x100, s32 *, 0x10) = 0;
        M2C_FIELD((u8*)(dst) + 0x100, f32 *, 0x24) = lbl_80387770;
        M2C_FIELD((u8*)(dst) + 0x100, f32 *, 0x20) = lbl_80387770;
        M2C_FIELD((u8*)(dst) + 0x100, f32 *, 0x1c) = lbl_80387770;
        M2C_FIELD((u8*)(dst) + 0x100, s8 *, 0x2c) = 0;
        M2C_FIELD((u8*)(dst) + 0x100, s16 *, 0x30) = 0;
        ((M2C_UNK **) (arg0))[0x60 + i + 1] = (int*)((u8*)(dst) + 0xc0);
            }
        }
    }
    {
        u32 r = 0;
        M2C_FIELD(arg0, f32 *, 0x88) = lbl_8038775C;
        M2C_FIELD(arg0, f32 *, 0x84) = lbl_8038775C;
        M2C_FIELD(arg0, f32 *, 0x80) = lbl_8038775C;
        M2C_FIELD(arg0, s32 *, 0x98) = r;
        M2C_FIELD(arg0, s32 *, 0x94) = r;
        M2C_FIELD(arg0, s32 *, 0x90) = r;
        M2C_FIELD(arg0, f32 *, 0xa4) = lbl_80387770;
        M2C_FIELD(arg0, f32 *, 0xa0) = lbl_80387770;
        M2C_FIELD(arg0, f32 *, 0x9c) = lbl_80387770;
        M2C_FIELD(arg0, s8 *, 0xac) = 2;
        M2C_FIELD(arg0, s16 *, 0xb0) = r;
        return r;
    }
}
