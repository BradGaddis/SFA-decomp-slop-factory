#include "types.h"

extern u8 lbl_802B2900[];
extern u8 lbl_12_data_D68[];
extern u8 lbl_12_rodata_F3C[];
extern u8 lbl_12_rodata_C98[];
extern u8 lbl_12_rodata_CA4[];
extern const f32 lbl_12_rodata_D58;
extern s16 lbl_12_bss_2E0;
extern u8 lbl_12_bss_2E4[];

extern void *fn_8003D1D4(void *, s32, s32, s32);
extern void fn_8002010C(void *, s32, s32);
extern void fn_8001F4C0(void *, s32);
extern void fn_800139B8(void *, void *, s32, void *);
extern void fn_80013454(void *, void *, void *);
extern void fn_80011CCC(void *, void *);
extern u32 fn_12_29FD0(void *, void *, void *, void *);
extern u32 fn_12_29DC8(void *, void *, void *, void *);
extern u32 fn_12_2A1EC(void *, void *, void *, void *);
extern void fn_8003CE84(void *, void *);
extern void fn_8003CFD0(void *, void *);
extern void fn_800FCD0C();
extern void fn_12_269E8(void);
extern void fn_12_26A14(void);
extern void fn_12_268B0(void);
extern void fn_12_268AC(void);
extern void fn_12_20210(void);

u32 fn_12_2AA94(s32 arg0)
{
    u8 frame[0x54];
    u8 *p;
    u8 *base;
    u8 *v28;
    u8 *v7;
    u8 *v29;
    s32 i;
    u8 *q;
    s16 mask;
    s32 j;
    u32 m2;
    u8 *q2;

#define SP(n) (frame + ((n) - 8))
    base = lbl_12_data_D68;
    v28 = base + 0x150;
    p = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400);
    if (p == 0) {
        goto done;
    }
    *(s16 *)(p + 0xE) = 0x210;
    fn_8002010C(p, 4, 2);
    fn_8001F4C0(p, 0x4E20);
    *(s16 *)(p + 0x17A) = *(s16 *)(p + 0xDE);
    *(s16 *)(p + 0x17C) = *(s16 *)(p + 0x17A) - 0x2328;
    *(s16 *)(p + 0xE4) = 0xB;
    *(u32 *)(p + 0x1C) = (u32)lbl_12_rodata_F3C;
    v7 = base + 0x15C;
    v29 = base + 0x168;
    *(u32 *)(p + 0x20) = (u32)fn_12_26A14;
    *(u32 *)(p + 0x24) = (u32)fn_12_269E8;
    *(u16 *)(p + 6) = *(u16 *)(p + 6) | 1;
    *(u32 *)(p + 0x2C) = (u32)fn_12_268B0;
    *(u32 *)(p + 0x28) = (u32)fn_12_268AC;
    *(u32 *)(p + 0xC4) = (u32)fn_12_20210;
    *(s16 *)(p + 0xC8) = 0x20;
    *(f32 *)(p + 0x118) = *(f32 *)(v28 + 0);
    *(f32 *)(p + 0x11C) = *(f32 *)(v28 + 4);
    *(f32 *)(p + 0x120) = *(f32 *)(v28 + 8);
    *(f32 *)(p + 0x100) = *(f32 *)(v7 + 0);
    *(f32 *)(p + 0x104) = *(f32 *)(v7 + 4);
    *(f32 *)(p + 0x108) = *(f32 *)(v7 + 8);
    *(f32 *)(p + 0x10C) = *(f32 *)(v28 + 0);
    *(f32 *)(p + 0x110) = *(f32 *)(v28 + 4);
    *(f32 *)(p + 0x114) = *(f32 *)(v28 + 8);
    *(s16 *)(p + 0x130) = *(s16 *)(v29 + 0);
    *(s16 *)(p + 0x132) = *(s16 *)(v29 + 2);
    *(s16 *)(p + 0x134) = *(s16 *)(v29 + 4);
    *(s16 *)(p + 0x13C) = *(s16 *)(v29 + 0);
    *(s16 *)(p + 0x13E) = *(s16 *)(v29 + 2);
    *(s16 *)(p + 0x140) = *(s16 *)(v29 + 4);
    *(f32 *)(p + 0x124) = lbl_12_rodata_D58;
    *(f32 *)(p + 0x128) = lbl_12_rodata_D58;
    *(f32 *)(p + 0x12C) = lbl_12_rodata_D58;
    *(s16 *)(p + 0x136) = 0;
    *(s16 *)(p + 0x138) = 0;
    *(s16 *)(p + 0x13A) = 0;
    fn_800139B8(p + 0x144, p + 0x130, 0, p + 0x118);
    *(f32 *)(p + 0x80) = *(f32 *)(p + 0x118);
    *(f32 *)(p + 0x84) = *(f32 *)(p + 0x11C);
    *(f32 *)(p + 0x88) = *(f32 *)(p + 0x120);
    *(s32 *)(p + 0x90) = *(s16 *)(p + 0x130);
    *(s32 *)(p + 0x94) = *(s16 *)(p + 0x132);
    *(s32 *)(p + 0x98) = *(s16 *)(p + 0x134);
    fn_80011CCC(p + 0x40, p + 0x144);
    *(s16 *)(p + 0x174) = 0;
    *(s16 *)(p + 0x176) = *(s16 *)(p + 0x174);
    *(s16 *)(p + 0x178) = 0;
    *(s32 *)(p + 0x180) = 0;
    *(s32 *)(p + 0x184) = 0;
    *(s32 *)(p + 0x188) = 0;
    *(s32 *)(p + 0x18C) = 0;
    *(s32 *)(p + 0x190) = 0x25800;
    *(s32 *)(p + 0x194) = 0;
    *(s16 *)(p + 0x17E) = 0;
    *(s16 *)(p + 0x1A2) = 0;
    *(s16 *)(p + 0x19C) = 0;
    *(s16 *)(p + 0x19E) = 0;
    *(s16 *)(SP(0x8)) = 0;
    *(s16 *)(SP(0xA)) = 0;
    *(s16 *)(SP(0xC)) = 0;
    q = p;
    i = 0;
    mask = 0x2000;
    for (; i < 4; i++) {
        *(u32 *)(SP(0x1C)) = *(u32 *)(lbl_12_rodata_C98 + 0);
        *(u32 *)(SP(0x20)) = *(u32 *)(lbl_12_rodata_C98 + 4);
        *(u32 *)(SP(0x24)) = *(u32 *)(lbl_12_rodata_C98 + 8);
        *(s16 *)(SP(0xC)) = mask;
        fn_800139B8(SP(0x34), SP(0x8), 0, 0);
        fn_80013454(SP(0x28), SP(0x1C), SP(0x34));
        *(u32 *)(q + 0x1A4) = fn_12_29FD0(p, SP(0x28), SP(0x8), q + 0x1A4);
        if (*(u32 *)(q + 0x1A4) == 0) {
            fn_8003CE84(lbl_802B2900, p);
            fn_8003CFD0(lbl_802B2900, p);
            return 0;
        }
        q += 4;
        mask += 0x4000;
    }
    j = 0;
    m2 = j;
    q2 = p;
    for (; j < 4; j++) {
        *(u32 *)(SP(0x10)) = *(u32 *)(lbl_12_rodata_CA4 + 0);
        *(u32 *)(SP(0x14)) = *(u32 *)(lbl_12_rodata_CA4 + 4);
        *(u32 *)(SP(0x18)) = *(u32 *)(lbl_12_rodata_CA4 + 8);
        *(s16 *)(SP(0xC)) = m2;
        fn_800139B8(SP(0x34), SP(0x8), 0, 0);
        fn_80013454(SP(0x28), SP(0x10), SP(0x34));
        *(u32 *)(q2 + 0x1B4) = fn_12_29DC8(p, SP(0x28), SP(0x8), q2 + 0x1B4);
        if (*(u32 *)(q2 + 0x1B4) == 0) {
            fn_8003CE84(lbl_802B2900, p);
            fn_8003CFD0(lbl_802B2900, p);
            return 0;
        }
        q2 += 4;
        m2 += 0x4000;
    }
    *(s16 *)(SP(0x8)) = 0;
    *(s16 *)(SP(0xA)) = 0;
    *(f32 *)(SP(0x28)) = lbl_12_rodata_D58;
    *(f32 *)(SP(0x2C)) = lbl_12_rodata_D58;
    *(f32 *)(SP(0x30)) = lbl_12_rodata_D58;
    *(s16 *)(SP(0xC)) = 0;
    *(u32 *)(p + 0x1C4) = fn_12_2A1EC(p, SP(0x28), SP(0x8), p + 0x1C4);
    if (*(u32 *)(p + 0x1C4) == 0) {
        fn_8003CE84(lbl_802B2900, p);
        fn_8003CFD0(lbl_802B2900, p);
        return 0;
    }
    *(s16 *)(p + 0x1D0) = 0;
    *(s16 *)(p + 0x1D2) = 0;
    *(s16 *)(p + 0x1D4) = 0;
    *(u8 *)(p + 0x202) = 1;
    *(s16 *)(p + 0x1D6) = 0;
    *(s16 *)(p + 0x1D8) = 0;
    *(s16 *)(p + 0x1DA) = 0x2000;
    *(u8 *)(p + 0x203) = 1;
    *(s16 *)(p + 0x1DC) = 0;
    *(s16 *)(p + 0x1DE) = 0;
    *(s16 *)(p + 0x1E0) = 0x4000;
    *(u8 *)(p + 0x204) = 1;
    *(s16 *)(p + 0x1E2) = 0;
    *(s16 *)(p + 0x1E4) = 0;
    *(s16 *)(p + 0x1E6) = 0x6000;
    *(u8 *)(p + 0x205) = 1;
    *(s16 *)(p + 0x1E8) = 0;
    *(s16 *)(p + 0x1EA) = 0;
    *(s16 *)(p + 0x1EC) = -0x8000;
    *(u8 *)(p + 0x206) = 1;
    *(s16 *)(p + 0x1EE) = 0;
    *(s16 *)(p + 0x1F0) = 0;
    *(s16 *)(p + 0x1F2) = -0x6000;
    *(u8 *)(p + 0x207) = 1;
    *(s16 *)(p + 0x1F4) = 0;
    *(s16 *)(p + 0x1F6) = 0;
    *(s16 *)(p + 0x1F8) = -0x4000;
    *(u8 *)(p + 0x208) = 1;
    *(s16 *)(p + 0x1FA) = 0;
    *(s16 *)(p + 0x1FC) = 0;
    *(s16 *)(p + 0x1FE) = -0x2000;
    *(u8 *)(p + 0x209) = 1;
    *(s16 *)(p + 0x200) = 0;
    *(s16 *)(p + 0x1A0) = 0;
    lbl_12_bss_2E0 = 0;
    lbl_12_bss_2E4[0] = 0;
    lbl_12_bss_2E4[1] = 0;
    lbl_12_bss_2E4[2] = 0;
    lbl_12_bss_2E4[3] = 0;
    lbl_12_bss_2E4[4] = 0;
    lbl_12_bss_2E4[5] = 0;
    fn_800FCD0C(0);
done:
    return (u32)p;
}
