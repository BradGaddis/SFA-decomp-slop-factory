#include "types.h"

typedef struct { u8 rest : 6; u8 b1 : 1; u8 b0 : 1; } B177;


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" {

extern u8 lbl_12_bss_0[];
extern u8 lbl_12_bss_4[];
extern u8 lbl_12_data_0[];
extern f32 lbl_12_rodata_70;
extern f32 lbl_12_rodata_74;
extern f32 lbl_12_rodata_78;
extern const f32 lbl_12_rodata_7C;
extern f32 lbl_12_rodata_80;
extern u8 lbl_80223560[];
extern u8 lbl_802A2B50[];
extern u8 lbl_802A2B60[];
extern u8 lbl_802A2D20[];
extern u8 lbl_802B2900[];
extern u32 lbl_80385AF4[];
extern const f32 lbl_80385B08;

extern void fn_12_B7C(void*);
extern s32 fn_8001AF34(void);
extern void fn_8001D398(s32);
extern void fn_8001D458(s32);
extern void fn_8001D4F8(void);
extern void fn_8001DC3C(void);
extern void fn_8001DCD4(void);
extern void fn_8001E04C(void);
extern void fn_8003CE84(void*, void*);
extern void fn_8003CFD0(void*, void*);
extern u32 fn_8003DBDC(void*);
extern void* fn_8003DBF4(u32, s32, s32, s32, f32);
extern void fn_8003E828(s32);
extern void fn_8003E878(s32);
extern void fn_800433EC(s32, void*);
extern void* fn_80050F24(u32);
extern void fn_80057E9C(void);
extern s32 fn_80059138(s32);
extern void fn_8007323C(s32);
extern void fn_80073C40(void);
extern void fn_800796A4(u32, s32, u8, void*, void*, void*);
extern void fn_8008A00C(s32);
extern void fn_8008FD50(s32, s32);
extern void fn_800B4028(void);
extern void fn_800C29C4(void);
extern void fn_800D12E8(void);
extern void fn_800D309C(void);
extern void fn_800FCC74(void);
extern void fn_8010712C(s32);
extern void fn_80107118(f32, f32, f32);
extern void fn_8010C3C4(void);
extern void fn_8010C6BC(u8);
extern void fn_8010C758(void);
extern void fn_801143CC(void);
extern s32 fn_8011442C(void);
extern void fn_80114454(void);
extern void fn_80114A18(s32, f32);
extern void fn_80123EA4(void);

void fn_12_330(void* obj) {
    u16 s0;
    s16 v;
    void* r;
    u32 i;

    fn_8001DCD4();

    if (M2C_FIELD(lbl_802A2B60, u8*, 0x14C) != 0) {
        fn_8001D398(7);
        return;
    }

    if (M2C_FIELD(lbl_802A2B60, u16*, 0x148) == 0) {
        M2C_FIELD(lbl_802A2B60, u32*, 0x15C)++;
    }

    if (M2C_FIELD(lbl_802A2B60, u16*, 0x148) & 1) {
        return;
    }

    if (M2C_FIELD(lbl_12_bss_0, u32*, 0) != 0) {
        if (fn_8001AF34() <= 0) {
            if (fn_80059138(0x1000) != 0) {
                fn_80057E9C();
            }
        }
    }

    if (M2C_FIELD(lbl_802A2B60, u16*, 0x148) & 1) {
        return;
    }

    switch (M2C_FIELD(obj, s32*, 0x34)) {
        case 0:
            switch (M2C_FIELD(obj, s32*, 0x38)) {
                case 0:
                    M2C_FIELD(lbl_802A2B60, u32*, 0x15C) = 0;
                    fn_12_B7C(obj);
                    fn_8003E878(0);
                    fn_8003E828(0);
                    fn_8010C758();
                    fn_80114454();
                    fn_8001DC3C();
                    fn_8001D398(1);
                    M2C_FIELD(obj, s32*, 0x38)++;
                    break;
                case 1:
                    if (M2C_FIELD(lbl_802A2B60, u8*, 0x142) < 3) {
                        break;
                    }
                    fn_8010712C(M2C_FIELD(lbl_802A2B60, s16*, 0x150));
                    fn_80107118(lbl_12_rodata_70, lbl_12_rodata_70, lbl_12_rodata_70);
                    lbl_80385AF4[0] = 0x3C;
                    fn_8003E878(1);
                    fn_8010C6BC(M2C_FIELD(lbl_802A2B60, u8*, 0x13C));
                    fn_8010C3C4();
                    fn_8001D398(4);
                    fn_8001D398(5);
                    M2C_FIELD(obj, s32*, 0x34) = 1;
                    M2C_FIELD(obj, s32*, 0x38) = 0;
                    break;
                default:
                    break;
            }
            break;
        case 1:
            switch (M2C_FIELD(obj, s32*, 0x38)) {
                case 0:
                    fn_8008A00C(1);
                    fn_8003E828(1);
                    M2C_FIELD(lbl_12_bss_0, u32*, 0) = 1;
                    if (M2C_FIELD(obj, u32*, 0x48) != 0) {
                        fn_8003CFD0(lbl_802B2900, (void*)M2C_FIELD(obj, u32*, 0x48));
                        M2C_FIELD(obj, u32*, 0x48) = 0;
                    }
                    M2C_FIELD(obj, u32*, 0x48) = (u32)fn_8003DBF4(
                        M2C_FIELD(lbl_802A2B60, u32*, 0x178), 0xFF, 0, 1, lbl_12_rodata_74);
                    fn_8001D4F8();
                    fn_80123EA4();
                    M2C_FIELD(lbl_802A2B60, u16*, 0x148) = 0;
                    M2C_FIELD(obj, s32*, 0x38)++;
                    /* fallthrough */
                case 1:
                    if (M2C_FIELD(obj, u32*, 0x48) != 0) {
                        if (fn_8003DBDC((void*)M2C_FIELD(obj, u32*, 0x48)) != 0) {
                            fn_8003CFD0(lbl_802B2900, (void*)M2C_FIELD(obj, u32*, 0x48));
                            M2C_FIELD(obj, u32*, 0x48) = 0;
                        }
                    }
                    if (M2C_FIELD(lbl_802A2B60, u8*, 0x142) == 5) {
                        f32 d = lbl_80385B08;
                        M2C_FIELD(lbl_802A2B60, f32*, 0x160) += d;
                        if (M2C_FIELD(lbl_802A2B60, f32*, 0x160) > lbl_12_rodata_78) {
                            M2C_FIELD(lbl_802A2B60, f32*, 0x160) = lbl_12_rodata_78;
                        }
                        M2C_FIELD(lbl_802A2B60, f32*, 0x164) -= d;
                        if (M2C_FIELD(lbl_802A2B60, f32*, 0x164) < lbl_12_rodata_70) {
                            M2C_FIELD(lbl_802A2B60, f32*, 0x164) = lbl_12_rodata_70;
                        }
                        M2C_FIELD(lbl_12_bss_0, u32*, 0) = 1;
                    } else {
                        M2C_FIELD(lbl_12_bss_0, u32*, 0) = 0;
                        if (M2C_FIELD(lbl_802A2B60, u8*, 0x142) < 6) {
                            break;
                        }
                        if (M2C_FIELD(lbl_802A2D20, u8*, 0xA8) != 0) {
                            M2C_FIELD(obj, s32*, 0x34) = 2;
                            M2C_FIELD(obj, s32*, 0x38) = 0;
                        } else {
                            M2C_FIELD(obj, s32*, 0x34) = 5;
                            M2C_FIELD(obj, s32*, 0x38) = 0;
                        }
                    }
                    break;
                default:
                    break;
            }
            break;
        case 5:
            switch (M2C_FIELD(obj, s32*, 0x38)) {
                case 0:
                    M2C_FIELD(lbl_802A2D20, f32*, 0xB4) -= lbl_80385B08;
                    if (M2C_FIELD(lbl_802A2D20, f32*, 0xB4) <= lbl_12_rodata_70) {
                        M2C_FIELD(lbl_802A2D20, f32*, 0xB4) = lbl_12_rodata_70;
                        fn_8001D398(7);
                        M2C_FIELD(obj, s32*, 0x38)++;
                    }
                    break;
                case 1:
                    break;
                default:
                    break;
            }
            break;
        case 2:
            switch (M2C_FIELD(obj, s32*, 0x38)) {
                case 0:
                    if (M2C_FIELD(lbl_802A2D20, s8*, 0) <= 0) {
                        fn_8008FD50(6, 2);
                    }
                    fn_800C29C4();
                    M2C_FIELD(obj, f32*, 0x3C) = lbl_12_rodata_70;
                    M2C_FIELD(obj, s32*, 0x38)++;
                    /* fallthrough */
                case 1:
                    M2C_FIELD(obj, f32*, 0x3C) += lbl_80385B08;
                    if (!(M2C_FIELD(obj, f32*, 0x3C) > lbl_12_rodata_7C)) {
                        break;
                    }
                    if (M2C_FIELD(obj, u32*, 0x48) != 0) {
                        fn_8003CFD0(lbl_802B2900, (void*)M2C_FIELD(obj, u32*, 0x48));
                        M2C_FIELD(obj, u32*, 0x48) = 0;
                    }
                    M2C_FIELD(obj, u32*, 0x48) = (u32)fn_8003DBF4(
                        M2C_FIELD(lbl_802A2B60, u32*, 0x178), 0, 0xFF, 1, lbl_12_rodata_80);
                    M2C_FIELD(lbl_802A2B60, u16*, 0x14A) |= 0x400;
                    M2C_FIELD(obj, s32*, 0x38)++;
                    break;
                case 2:
                    if (fn_8003DBDC((void*)M2C_FIELD(obj, u32*, 0x48)) == 0) {
                        break;
                    }
                    fn_8001E04C();
                    fn_8003E828(0);
                    ((B177*)(lbl_802A2B60 + 0x177))->b1 = 1;
                    if (M2C_FIELD(lbl_802A2D20, s8*, 0) > 0) {
                        M2C_FIELD(lbl_802A2D20, s8*, 0)--;
                        M2C_FIELD(obj, s32*, 0x34) = 3;
                        M2C_FIELD(obj, s32*, 0x38) = 0;
                    } else {
                        M2C_FIELD(lbl_802A2D20, u8*, 1) = 1;
                        M2C_FIELD(obj, s32*, 0x34) = 4;
                        M2C_FIELD(obj, s32*, 0x38) = 0;
                    }
                    break;
                default:
                    break;
            }
            break;
        case 3:
            switch (M2C_FIELD(obj, s32*, 0x38)) {
                case 0:
                    fn_8003CE84(lbl_802B2900, (void*)M2C_FIELD(lbl_802A2B60, u32*, 0x188));
                    fn_8003CE84(lbl_802B2900, (void*)M2C_FIELD(lbl_802A2B60, u32*, 0x18C));
                    fn_8003CE84(lbl_802B2900, (void*)M2C_FIELD(lbl_802A2B60, u32*, 0x190));
                    fn_8003CE84(lbl_802B2900, (void*)M2C_FIELD(lbl_802A2B60, u32*, 0x184));
                    ((B177*)(lbl_802A2B60 + 0x177))->b0 = 0;
                    ((B177*)(lbl_802A2B60 + 0x177))->b1 = 0;
                    if (M2C_FIELD(lbl_802A2D20, u8*, 0xAE) != 0) {
                        v = M2C_FIELD(lbl_802A2D20, u8*, 0xAF);
                    } else {
                        v = M2C_FIELD(lbl_80223560, s16*, 0x14 * M2C_FIELD(lbl_802A2B60, u8*, 0x13C) + 8);
                    }
                    M2C_FIELD(lbl_802A2B60, s16*, 0x150) = v;
                    fn_8010712C(v);
                    fn_80107118(lbl_12_rodata_70, lbl_12_rodata_70, lbl_12_rodata_70);
                    fn_80114A18(M2C_FIELD(lbl_802A2B60, s16*, 0x150), lbl_12_rodata_70);
                    fn_80073C40();
                    fn_8007323C(0);
                    fn_8007323C(1);
                    fn_800B4028();
                    fn_800FCC74();
                    fn_800D309C();
                    fn_800D12E8();
                    if (M2C_FIELD(lbl_802A2D20, s8*, 0) >= 0) {
                        fn_8001D458(0);
                        M2C_FIELD(lbl_802A2B60, u8*, 0x15) = M2C_FIELD(lbl_802A2D20, u8*, 0);
                        r = fn_80050F24(M2C_FIELD(lbl_802A2B60, u32*, 0x188));
                        fn_800796A4(M2C_FIELD(lbl_802A2B60, u32*, 0x17C), 0,
                                    M2C_FIELD(lbl_802A2B60, u8*, 0x143), lbl_802A2B50, lbl_802A2B50, r);
                        fn_800433EC(0, r);
                    }
                    M2C_FIELD(obj, s32*, 0x38)++;
                    break;
                default:
                    M2C_FIELD(obj, s32*, 0x38)++;
                    break;
                case 5:
                    fn_8010C758();
                    fn_80114454();
                    fn_8001D398(4);
                    fn_8001D398(5);
                    M2C_FIELD(obj, s32*, 0x34) = 1;
                    M2C_FIELD(obj, s32*, 0x38) = 0;
                    break;
            }
            break;
        case 4:
            M2C_FIELD(lbl_12_bss_0, u32*, 0) = 1;
            switch (M2C_FIELD(obj, s32*, 0x38)) {
                case 0: {
                    u32* data = (u32*)lbl_12_data_0;
                    M2C_FIELD(lbl_802A2B60, u16*, 0x14A) |= 0x400;
                    if (M2C_FIELD(lbl_12_bss_4, s8*, 0) == 0) {
                        data[0] = M2C_FIELD(lbl_802A2B60, u32*, 0x17C);
                        data[1] = M2C_FIELD(lbl_802A2B60, u32*, 0x180);
                        data[2] = M2C_FIELD(lbl_802A2B60, u32*, 0x184);
                        data[3] = M2C_FIELD(lbl_802A2B60, u32*, 0x188);
                        data[4] = M2C_FIELD(lbl_802A2B60, u32*, 0x18C);
                        data[5] = M2C_FIELD(lbl_802A2B60, u32*, 0x190);
                        data[6] = M2C_FIELD(lbl_802A2B60, u32*, 0x194);
                        M2C_FIELD(lbl_12_bss_4, u8*, 0) = 1;
                    }
                    u32* p = (u32*)lbl_12_data_0;
                    for (i = 0; i < 7; i++) {
                        fn_8003CE84(lbl_802B2900, (void*)p[i]);
                        fn_8003CFD0(lbl_802B2900, (void*)p[i]);
                    }
                    fn_8003CFD0(lbl_802B2900, (void*)M2C_FIELD(obj, u32*, 0x48));
                    M2C_FIELD(lbl_802A2D20, u8*, 0xAE) = 0;
                    fn_801143CC();
                    M2C_FIELD(obj, s32*, 0x38)++;
                    /* fallthrough */
                }
                case 1:
                    if (fn_8011442C() == 0) {
                        fn_8001D398(7);
                    }
                    break;
                default:
                    break;
            }
            break;
    }
}

}
