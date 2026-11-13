#include "types.h"

extern void fn_7_1808();
extern void fn_7_1944();
extern void fn_7_1AE4();
extern u32 lbl_7_bss_0;
extern u8 lbl_7_bss_4;
extern u8 lbl_7_data_18C;
extern const f32 lbl_7_rodata_7C;
extern const f32 lbl_7_rodata_80;
extern u8 lbl_802B2900;

extern void *fn_8003D1D4();
extern void fn_8009FA0C();
extern void fn_80177C48();
extern void fn_80177DE8();
extern void fn_80177E2C();
extern void fn_80177EC8();
extern void fn_80177EF0();
extern void fn_80177E7C();
extern void fn_80177F18();

void fn_7_1C0(s32 arg0) {
    u8 *obj;
    u8 *p;
    u32 t;
    u32 off;
    u32 n;
    u32 i;
    s32 v;

    t = (u32)fn_8003D1D4((s32)&lbl_802B2900, arg0, -1, 0x348);
    if (t == 0) {
        return;
    }
    obj = (u8 *)t;
    {
        *(u32 *)(obj + 0x20) = (u32)&fn_7_1AE4;
        *(u32 *)(obj + 0x24) = (u32)fn_8009FA0C;
        *(u32 *)(obj + 0x2C) = (u32)&fn_7_1944;
        *(u32 *)(obj + 0x28) = (u32)&fn_7_1808;
        v = *(u16 *)(obj + 6) | 1;
        *(u16 *)(obj + 6) = v;
        *(s32 *)(obj + 0x34) = 0x15;
        fn_80177C48(obj, v, &fn_7_1944);
        fn_80177DE8(0, 1);
        fn_80177E2C(0, 1);
        fn_80177EC8(0, lbl_7_rodata_7C, lbl_7_rodata_7C, lbl_7_rodata_7C);
        fn_80177EF0(0, lbl_7_rodata_7C, lbl_7_rodata_7C, lbl_7_rodata_7C);
        fn_80177E7C(0, lbl_7_rodata_80, lbl_7_rodata_80, lbl_7_rodata_80);
        fn_80177F18(0, 0x40);
        *(u8 *)(obj + 0xA4) = lbl_7_bss_4;
        lbl_7_bss_0 = (u32)obj;
        p = (u8 *)fn_8003D1D4((s32)&lbl_802B2900, 0, -1, 0x240);
        if (p != 0) {
            *(u32 *)(obj + 0x64) = (u32)p;
        }
        p = (u8 *)fn_8003D1D4((s32)&lbl_802B2900, 0, -1, 0x240);
        if (p != 0) {
            *(u32 *)(obj + 0x68) = (u32)p;
        }
        p = &lbl_7_data_18C;
        off = 0;
        for (i = 3; i != 0; i--) {
            p[2] = 0;
            off += 0x18;
            p[5] = 0;
            p[8] = 0;
            p[0xB] = 0;
            p[0xE] = 0;
            p[0x11] = 0;
            p[0x14] = 0;
            p[0x17] = 0;
            p[0x1A] = 0;
            p[0x1D] = 0;
            p[0x20] = 0;
            p[0x23] = 0;
            p[0x26] = 0;
            p[0x29] = 0;
            p[0x2C] = 0;
            p[0x2F] = 0;
            p[0x32] = 0;
            p[0x35] = 0;
            p[0x38] = 0;
            p[0x3B] = 0;
            p[0x3E] = 0;
            p[0x41] = 0;
            p[0x44] = 0;
            p[0x47] = 0;
            p += 0x48;
        }
        if (off < 0x4C) {
            p = &lbl_7_data_18C + off * 3;
            n = 0x4C - off;
            for (;;) {
                p[2] = 0;
                p += 3;
                if (--n == 0) {
                    break;
                }
            }
        }
    }
}
