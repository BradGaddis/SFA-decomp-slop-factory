#include "types.h"

typedef struct Slot {
    s16 unk0;
    u8 pad2[0xE];
} Slot;

typedef struct Glo {
    u8 pad[0x68];
    s32 unk68;
} Glo;

typedef struct Obj {
    u8 pad00[0x34];
    s32 unk34;
    u8 pad38[4];
    u32 unk3C;
    u8 pad40[8];
    void* unk48;
    u8 pad4C[8];
    f32 unk54;
    u8 pad58[4];
    f32 unk5C;
    s32 unk60;
    u8 unk64;
    u8 pad65[7];
    s32 unk6C;
    u8 pad70[0xC];
    s32 unk7C;
} Obj;

extern Slot lbl_7_data_CE8[];
extern Glo* lbl_7_bss_20;
extern s32 lbl_7_bss_24;
extern u32 lbl_8029A8B0[];
extern u8 lbl_802B2900[];
extern f32 lbl_7_rodata_2E0;
extern f32 lbl_7_rodata_2FC;
extern f32 lbl_7_rodata_308;
extern f32 lbl_7_rodata_30C;
extern f32 lbl_7_rodata_310;
extern u8 lbl_7_rodata_314[];
extern f32 lbl_80385AF8;
extern f32 lbl_80385B00;
extern s8 lbl_80386148;

extern s32 fn_8_40D0(u32, s32);
extern s32 fn_8_4104(u32, s32);
extern void fn_8_4144(u32, s32, s32, s32, Glo*, Glo**);
extern void fn_8_4174(u32, s32, s32);
extern void fn_8_4DDC(void);
extern void fn_8_4E04(u32);
extern s32 fn_8_7CC0(void);
extern void fn_7_971C(void);
extern f32 fn_8015EFD0(s32);
extern s32 fn_8001AF34(void);
extern s32 fn_80067F84(s32);
extern s32 fn_80017064(s32);
extern void fn_801050A4(void);
extern void fn_80044770(void);
extern void fn_8005760C(void);
extern void fn_800714F8(void);
extern void fn_800C4AF0(void*);
extern void* fn_80017B64(void);
extern void fn_800C53EC(void*, void*);
extern void fn_800A0E4C(u32, u32);
extern void fn_800A0E08(u32);
extern void fn_8003CE84(void*, void*);
extern void fn_8003CFD0(void*, void*);

void fn_7_9424(Obj* arg0) {
    s32 v;
    s32 a;
    s32 b;
    f32 f;

    if (arg0->unk3C != 0) {
        v = fn_8_7CC0();
        if (v > lbl_7_bss_24) {
            lbl_7_bss_24 = v;
        }
        arg0->unk6C = fn_8_40D0(arg0->unk3C, 0);
        if (fn_8_4104(arg0->unk3C, 0) == 0) {
            arg0->unk7C = 1;
        }
    }
    v = arg0->unk60 + (s32)(lbl_7_rodata_30C * (lbl_7_rodata_310 / lbl_80385AF8));
    arg0->unk60 = v;
    {
        f32 r = fn_8015EFD0(v);
        f32 k = lbl_7_rodata_308;
        arg0->unk5C = k * r + k;
    }

    switch (arg0->unk34) {
    case 0:
        a = fn_8001AF34();
        if (a == 0) {
            b = fn_80067F84(a);
            b = fn_80017064(b);
            fn_80067F84(b);
            fn_801050A4();
            fn_80044770();
            fn_8005760C();
            fn_800714F8();
            arg0->unk64 = 0;
            lbl_80386148 = 1;
            fn_800C4AF0(lbl_7_rodata_314);
            arg0->unk48 = fn_80017B64();
            fn_800C53EC(arg0->unk48, (void*)&fn_7_971C);
            fn_800C53EC(arg0->unk48, (void*)&fn_7_971C);
            arg0->unk34 = arg0->unk34 + 1;
        }
    case 1:
        if ((s8)arg0->unk64 != 0) {
            fn_8_4E04(arg0->unk3C);
            arg0->unk54 = lbl_7_rodata_2E0;
            fn_800A0E4C(0x44, 0);
            lbl_7_bss_20->unk68 = 0;
            fn_8_4144(arg0->unk3C, 0, lbl_7_data_CE8[lbl_7_bss_20->unk68].unk0 - 1, 0,
                      lbl_7_bss_20, &lbl_7_bss_20);
            fn_8_4174(arg0->unk3C, 0, 0);
            arg0->unk6C = lbl_7_data_CE8[lbl_7_bss_20->unk68].unk0 - 1;
            arg0->unk7C = 0;
            arg0->unk34 = arg0->unk34 + 1;
        }
        break;
    case 2:
        if (arg0->unk7C != 0) {
            arg0->unk34 = 0xA;
        } else if (lbl_8029A8B0[4] & 0x1000) {
            arg0->unk54 = lbl_7_rodata_2E0;
            arg0->unk34 = arg0->unk34 + 1;
        }
        break;
    case 3:
        f = arg0->unk54 + lbl_80385B00;
        arg0->unk54 = f;
        if (f == lbl_7_rodata_2FC) {
            arg0->unk54 = lbl_7_rodata_2FC;
            arg0->unk34 = 0xA;
        }
    case 10:
        arg0->unk54 = lbl_7_rodata_2FC;
        fn_800A0E08(0x5A);
        fn_8003CE84(lbl_802B2900, arg0);
        fn_8003CFD0(lbl_802B2900, arg0);
        return;
    }

    if (arg0->unk3C != 0) {
        fn_8_4DDC();
    }
}
