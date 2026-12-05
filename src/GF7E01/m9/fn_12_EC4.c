#include "types.h"

extern u8 lbl_802B2900[];
extern const f32 lbl_12_rodata_234;
extern const f32 lbl_12_rodata_238;
extern const f32 lbl_12_rodata_23C;
extern const f32 lbl_12_rodata_240;
extern const f32 lbl_12_rodata_244;
extern const f32 lbl_12_rodata_248;
extern const f32 lbl_12_rodata_24C;
extern const f32 lbl_12_rodata_250;
extern const f32 lbl_12_data_33C[];

extern void *fn_8003D1D4(void *, s32, s32, s32);
extern void fn_8002010C(void *, s32, s32);
extern u32 fn_80123238(void *, u8 *);
extern void fn_8003CFD0(void *, void *);
extern void fn_8001F4C0(void *, s32);
extern u32 fn_12_2E40(u32, const f32 *, s32);
extern void fn_800D335C(void *, void *, void *, s32, s32, s32, s32, s32, f32);
extern void fn_800D2D78(void *, void *);
extern void fn_800D2250(void *, u32, f32);
extern void fn_800D1834(void *, void *, s32);
extern void fn_800D32DC(void *, s32, f32, f32);
extern void fn_800131C4(void *, void *, void *);
extern void fn_80123F20(void *, void *);
extern void fn_80123034(void);
extern void fn_801239BC(void);
extern void fn_12_11BC(void);
extern void fn_12_2C54(void);

u8 *fn_12_EC4(s32 arg0, u8 *arg1)
{
    u8 frame[0x34];
    u8 *p;
    u8 ok;
    s32 i;

#define SP(n) (frame + ((n) - 8))
    p = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x3C0);
    if (p != 0) {
        fn_8002010C(p, 4, 0x7B);
        *(u16 *)(p + 0xC8) = 0xC100;
        *(u32 *)(p + 0xC4) = (u32)fn_801239BC;
        *(u16 *)(p + 6) = *(u16 *)(p + 6) & ~2;
        *(u32 *)(p + 0x20) = (u32)fn_12_11BC;
        *(u32 *)(p + 0x2C) = (u32)fn_80123034;
        if (fn_80123238(p, arg1) != 0) {
            *(u16 *)(p + 0x100) = *(u16 *)(p + 0x100) & ~0x1000;
            *(f32 *)(p + 0x184) = lbl_12_rodata_234;
            *(u32 *)(p + 0x1D8) = (u32)fn_12_2C54;
            *(u32 *)(p + 0xA8) = 0x16B5;
            fn_8001F4C0(p, 0x4B0);
            *(u16 *)(p + 0xE4) = 6;
            *(f32 *)(p + 0x180) = lbl_12_rodata_234;
            *(u16 *)(p + 0x1C4) = 0x30;
            *(f32 *)(p + 0x1CC) = lbl_12_rodata_238;
            *(f32 *)(p + 0x1D0) = lbl_12_rodata_23C;
            ok = 0;
            if (*(u32 **)(p + 0x204) != 0 &&
                **(u32 **)(p + 0x204) == *(u32 *)(p + 0x208)) {
                ok = 1;
            }
            if (!ok) {
                fn_800D335C(SP(0xC), p + 0x204, p, 0x49, 0, 0, 0, 1,
                            lbl_12_rodata_240);
                *(u32 *)(SP(0x14)) = *(u32 *)(p + 0x204);
                *(u32 *)(SP(0x18)) = *(u32 *)(p + 0x208);
                fn_800D2D78(SP(0x14), p + 0x210);
                {
                    u32 v204 = *(u32 *)(p + 0x204);
                    u32 v208 = *(u32 *)(p + 0x208);
                    *(u32 *)(SP(0x1C)) = v204;
                    *(u32 *)(SP(0x20)) = v208;
                    fn_800D2250(SP(0x1C), v204, lbl_12_rodata_244);
                }
                *(u8 *)(p + 0x230) = 0xFF;
                *(u8 *)(p + 0x231) = 0x4C;
                *(u8 *)(p + 0x232) = 0x7F;
                *(u8 *)(p + 0x233) = 0x7F;
                *(u32 *)(SP(0x8)) = *(u32 *)(p + 0x230);
                *(u32 *)(SP(0x24)) = *(u32 *)(p + 0x204);
                *(u32 *)(SP(0x28)) = *(u32 *)(p + 0x208);
                fn_800D1834(SP(0x24), SP(0x8), 0xFF);
                *(f32 *)(p + 0x210) = lbl_12_rodata_234;
                *(f32 *)(p + 0x214) = lbl_12_rodata_248;
                *(f32 *)(p + 0x218) = lbl_12_rodata_24C;
                *(f32 *)(SP(0x34)) = lbl_12_rodata_234;
                *(f32 *)(SP(0x38)) = lbl_12_rodata_234;
                *(f32 *)(SP(0x3C)) = lbl_12_rodata_250;
                fn_800131C4(SP(0x34), SP(0x34), p + 0x120);
                fn_80123F20(p + 0x220, SP(0x34));
                {
                    u32 w204 = *(u32 *)(p + 0x204);
                    u32 w208 = *(u32 *)(p + 0x208);
                    *(u32 *)(SP(0x2C)) = w204;
                    *(u32 *)(SP(0x30)) = w208;
                    fn_800D32DC(SP(0x2C), 1, lbl_12_rodata_234,
                                lbl_12_rodata_234);
                }
            }
            for (i = 0; i < 2; i++) {
                *(u32 *)(p + 0x234 + i * 8) =
                    fn_12_2E40((u32)p, lbl_12_data_33C, (i == 0) ? 0 : 4);
                if (*(u32 **)(p + 0x234 + i * 8) != 0) {
                    *(u32 *)(p + 0x238 + i * 8) =
                        **(u32 **)(p + 0x234 + i * 8);
                }
            }
        } else {
            fn_8003CFD0(lbl_802B2900, p);
        }
    }
    return p;
}
