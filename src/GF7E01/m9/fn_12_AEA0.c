typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;

extern u8 lbl_802B2900[];
extern u8 fn_12_B140[];
extern u8 fn_801239BC[];
extern u8 fn_80123034[];
extern u8 lbl_12_rodata_554[];
extern u8 lbl_12_rodata_560[];
extern f32 lbl_12_rodata_568;
extern f64 lbl_12_rodata_570;
extern f32 lbl_12_rodata_588;
extern f32 lbl_12_rodata_58C;
extern f32 lbl_12_rodata_590;
extern f32 lbl_12_rodata_594;
extern f32 lbl_12_rodata_598;
extern f32 lbl_12_rodata_59C;
extern f32 lbl_12_rodata_5A0;

typedef struct { f32 x, y, z; } V3;
typedef struct { s32 x, y; } V2;
typedef struct { s32 a; u16 b; } S6;

extern u8 *fn_8003D1D4();
extern void fn_8002010C();
extern u32 fn_80123238();
extern void fn_8001F4C0();
extern void fn_80123C54();
extern void fn_800D335C();
extern void fn_800D2EF8();
extern void fn_800D32DC();
extern void fn_80123D10();
extern void fn_8003CFD0();

u8 *fn_12_AEA0(s32 arg0, u8 *arg1)
{
    V3 vv;
    volatile V2 a;
    S6 s6;
    V2 out;
    V2 b;
    V2 c;
    u8 *temp_r3;
    u8 temp_r3_2;
    u8 temp_r4;
    u8 var_r0;
    f32 var_f0;

    temp_r3 = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x200);
    if (temp_r3 != 0) {
        fn_8002010C(temp_r3, 4, 99);
        *(u16 *)(temp_r3 + 0xC8) = 0xC100;
        *(u32 *)(temp_r3 + 0xC4) = (u32)fn_801239BC;
        *(u32 *)(temp_r3 + 0x20) = (u32)fn_12_B140;
        *(u32 *)(temp_r3 + 0x2C) = (u32)fn_80123034;
        if (fn_80123238(temp_r3, arg1) != 0) {
            *(s32 *)(temp_r3 + 0xA8) = 0x5F9;
            fn_8001F4C0(temp_r3, 0x3C);
            temp_r3_2 = *(u8 *)(arg1 + 0x32);
            var_r0 = 1;
            if (temp_r3_2 != 0) {
                var_r0 = temp_r3_2;
            }
            *(u16 *)(temp_r3 + 0xE4) = var_r0;
            temp_r4 = *(u8 *)(arg1 + 0x33);
            if (temp_r4 != 0) {
                var_f0 = lbl_12_rodata_568 * (f32)temp_r4;
            } else {
                var_f0 = lbl_12_rodata_588;
            }
            *(f32 *)(temp_r3 + 0x180) = var_f0;
            *(f32 *)(temp_r3 + 0x1F0) = *(f32 *)(temp_r3 + 0x110);
            *(f32 *)(temp_r3 + 0x1F4) = *(f32 *)(temp_r3 + 0x114);
            *(f32 *)(temp_r3 + 0x1F8) = *(f32 *)(temp_r3 + 0x118);
            *(u16 *)(temp_r3 + 0x1C4) = 0x32;
            *(f32 *)(temp_r3 + 0x1CC) = lbl_12_rodata_58C;
            *(f32 *)(temp_r3 + 0x1D0) = lbl_12_rodata_590;
            *(u8 *)(temp_r3 + 0x1C6) = 3;
            *(u8 *)(temp_r3 + 0x1C7) = 3;
            vv = *(V3 *)lbl_12_rodata_554;
            fn_80123C54(temp_r3, temp_r3 + 0x40, &vv, 0, 0,
                        lbl_12_rodata_594, lbl_12_rodata_58C,
                        *(f32 *)(temp_r3 + 0x118));
            a.x = 0;
            a.y = -1;
            s6.a = *(s32 *)(lbl_12_rodata_560 + 0);
            s6.b = *(u16 *)(lbl_12_rodata_560 + 4);
            vv.x = lbl_12_rodata_594;
            vv.y = lbl_12_rodata_598;
            vv.z = lbl_12_rodata_59C;
            fn_800D335C(&out, 0, temp_r3, 0xD9, &vv, &s6, 4, 1,
                        lbl_12_rodata_5A0, lbl_12_rodata_598, lbl_12_rodata_594);
            a = out;
            b = a;
            fn_800D2EF8(&b, temp_r3 + 0x40);
            c = a;
            fn_800D32DC(&c, 1, lbl_12_rodata_594, lbl_12_rodata_594);
            fn_80123D10(temp_r3);
        } else {
            fn_8003CFD0(lbl_802B2900, temp_r3);
        }
    }
    return temp_r3;
}
