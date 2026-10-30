#include "types.h"

typedef struct NewObj {
    u8 pad[0x40];
    s32 unk40;
    f32 unk44;
} NewObj;

typedef struct New {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u8 pad8[0x14];
    void* unk1C;
    void* unk20;
    u8 pad24[8];
    void* unk2C;
    u8 pad30[8];
    void* unk38;
    void* unk3C;
    s32 unk40;
    f32 unk44;
} New;

typedef struct Obj {
    u8 pad[0x48];
    void* unk48;
} Obj;

extern u8 lbl_802B2900[];
extern s8 lbl_80386148;
extern const f32 lbl_6_rodata_514;
extern u8 lbl_6_rodata_518[];
extern u8 lbl_6_rodata_52C[];
extern u8 lbl_6_rodata_53C[];
extern u8 lbl_6_rodata_558[];

extern void fn_6_85C(void);
extern void fn_6_880(void);
extern s32 fn_6_96C(void);

extern void* fn_8003D1D4(void*, u32, s32, s32);
extern void fn_8001A8AC(void);
extern void fn_80016FA8(void);
extern void fn_8017A6A8(void);
extern void fn_80018960(void);
extern void fn_80067F84(void);
extern void fn_8005760C(void);
extern void fn_80044770(void);
extern void fn_800A984C(void);
extern void fn_800B1578(void);
extern void fn_800C4AF0(void*);
extern void* fn_80017B64(void);
extern void fn_800C53EC(void*, void*);
extern void fn_8001A884(void*, void*, s32, void*);
extern void* fn_8001A128(void);
extern void fn_800C6808(void*, s32);

New* fn_6_6F0(u32 id) {
    New* p;
    void* v;

    p = (New*)fn_8003D1D4(lbl_802B2900, id, -1, 0x50);
    if (p != NULL) {
        p->unk1C = lbl_6_rodata_518;
        lbl_80386148 = 1;
        fn_8001A8AC();
        fn_80016FA8();
        fn_8017A6A8();
        fn_80018960();
        fn_80067F84();
        fn_8005760C();
        fn_80044770();
        fn_800A984C();
        fn_800B1578();
        if (lbl_80386148 != 0) {
            fn_800C4AF0(lbl_6_rodata_52C);
            ((Obj*)id)->unk48 = fn_80017B64();
            fn_800C53EC(((Obj*)id)->unk48, fn_6_96C);
            fn_800C53EC(((Obj*)id)->unk48, fn_6_96C);
        } else {
            ((Obj*)id)->unk48 = fn_80017B64();
            fn_8001A884(((Obj*)id)->unk48, lbl_6_rodata_53C, 0x600000, fn_6_96C);
            fn_8001A884(((Obj*)id)->unk48, lbl_6_rodata_558, 0x600000, fn_6_96C);
        }
        v = fn_8001A128();
        p->unk3C = v;
        p->unk38 = v;
        p->unk44 = lbl_6_rodata_514;
        p->unk40 = 0x1E;
        p->unk20 = fn_6_880;
        p->unk2C = fn_6_85C;
        p->unk6 |= 1;
        fn_800C6808(p, 0);
    }
    return p;
}
