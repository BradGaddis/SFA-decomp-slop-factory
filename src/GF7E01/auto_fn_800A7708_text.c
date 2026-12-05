#include "types.h"

typedef f32 Mtx[3][4];

extern u32 fn_801819CC();
__declspec(section ".data") extern M2C_UNK lbl_80248CA8;
__declspec(section ".data") extern M2C_UNK lbl_80248CD8;
__declspec(section ".data") extern u32 lbl_802D1CA0;
__declspec(section ".data") extern M2C_UNK lbl_802D1D00;
__declspec(section ".data") extern M2C_UNK lbl_802FA170;
extern s32 lbl_80385940;
extern s32 lbl_80385944;
extern s32 lbl_80385948;
extern s32 lbl_80386038;
extern void *lbl_803869E0;
extern f32 lbl_80386908;
extern f32 lbl_8038690C;
extern f32 lbl_80386910;
extern f32 lbl_80386914;
extern f32 lbl_80386918;
extern f32 lbl_8038691C;
extern const f32 lbl_80388E50;

extern void fn_8018687C(u32, u32, u32, u32, u32);
extern void fn_80186694(s32, u16, u16, u32);
extern void fn_80186430(u32, u32, u32, u32, u32, f32, f32, f32, u8, u8, u32);
extern void fn_80186B70(u32, u16, u8, u8, u16, u8, u8);
extern void fn_80186794(s32, u32);
extern void fn_80186E00(u32, u32, u32);
extern void fn_80186A80(u32, u32, u32);
extern void fn_8017BAAC(u32, s32 *, s32 *);
extern void fn_8017B684(u32, s32 *, s32 *, u32);
extern u32 fn_80141898();
extern void fn_801891D4(u32, f32, f32, f32, f32, f32, f32);
extern u32 fn_801EFB1C(f32);
extern void fn_80189314(u32, u32, u32, u32);
extern void fn_801884DC(u32 *, u32);
extern void PSMTXIdentity(Mtx);
extern void fn_80187990(Mtx, u32, u32);
extern void fn_80187260(Mtx, u32);
extern void fn_80184810(u32, s32 *);
extern void fn_80188110(u32, u32, u32, u32, u32, u32, u32, u32, u32);
extern void fn_80181D70(u32, u32 *);
extern void fn_80182604(u32, u32, u32, u32, u32);
extern void fn_80182218(u32, u32, u32, u32, u32);
extern void fn_801862C0(u32, u32, u32, u32, u32, u32, u32);
extern void fn_80185370(u32, u32, u32, u32, u32, u32, u32, u32, u32, u32);
extern void fn_801855BC(u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32);
extern void fn_801849A4(u32, u32, u32, u32, u32, u32, u32);
extern void fn_801861BC(u32, u32, u32, u32, u32);
extern void fn_8018507C(u32, u32, u32);
extern void fn_80184FD0(u32, u32, u32, u32, u32, u32, u32);
extern void fn_8018916C(u32);

u32 fn_800A7708(u32 arg0, s32 *arg1) {
    Mtx mtx;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    u32 v1;
    u32 v0;
    u32 handle;

    switch (arg0) {
    case 0:
    case 0x20000000:
        handle = lbl_80386038;
        fn_8018687C(0, 0, 0, 0x40000, 0);
        fn_80186694(0, 0x400, 0x400, 8);
        fn_80186430(0, 0, 0, 5, 1, lbl_80388E50, lbl_80388E50, lbl_80388E50, 1, 1, 0);
        fn_80186B70(0, 1, 0, 0, 1, 0, 0);
        fn_80186794(0, handle);
        fn_80186E00((u32) &lbl_802D1D00, 0xC0000, 1);
        fn_80186A80(0, 0xC0000, 2);
        break;
    case 0x40000000: {
        u32 p;
        u32 t;
        u16 w;
        u16 h;

        fn_8017BAAC(0x10002A2A, &sp28, &sp24);
        fn_8017B684(0x10002A2A, &sp20, &sp1C, 0);
        h = sp1C;
        w = sp20;
        t = sp24;
        p = sp28;
        fn_8018687C(0, 0, 0, 0x40000, 0);
        fn_80186694(0, w, h, 8);
        fn_80186430(0, 0, 0, 5, 1, lbl_80388E50, lbl_80388E50, lbl_80388E50, 1, 1, 0);
        fn_80186B70(0, 1, 0, 0, 1, 0, 0);
        fn_80186794(0, p);
        fn_80186E00(t, 0xC0000, 1);
        fn_80186A80(0, 0xC0000, 2);
        break;
    }
    case 0x60000000: {
        u32 p;
        u32 t;
        u16 w;
        u16 h;

        fn_8017BAAC(0x100029F9, &sp28, &sp24);
        fn_8017B684(0x100029F9, &sp20, &sp1C, 0);
        h = sp1C;
        w = sp20;
        t = sp24;
        p = sp28;
        fn_8018687C(0, 0, 0, 0x40000, 0);
        fn_80186694(0, w, h, 8);
        fn_80186430(0, 0, 0, 5, 1, lbl_80388E50, lbl_80388E50, lbl_80388E50, 1, 1, 0);
        fn_80186B70(0, 1, 0, 0, 1, 0, 0);
        fn_80186794(0, p);
        fn_80186E00(t, 0xC0000, 1);
        fn_80186A80(0, 0xC0000, 2);
        break;
    }
    case 0x80000000: {
        u32 p;
        u32 t;
        u16 w;
        u16 h;

        fn_8017BAAC(0x10002AF9, &sp28, &sp24);
        fn_8017B684(0x10002AF9, &sp20, &sp1C, 0);
        h = sp1C;
        w = sp20;
        t = sp24;
        p = sp28;
        fn_8018687C(0, 0, 0, 0x40000, 0);
        fn_80186694(0, w, h, 8);
        fn_80186430(0, 0, 0, 5, 1, lbl_80388E50, lbl_80388E50, lbl_80388E50, 1, 1, 0);
        fn_80186B70(0, 1, 0, 0, 1, 0, 0);
        fn_80186794(0, p);
        fn_80186E00(t, 0xC0000, 1);
        fn_80186A80(0, 0xC0000, 2);
        break;
    }
    }

    if (lbl_802D1CA0 != 0) {
        fn_801891D4(M2C_FIELD(lbl_803869E0, u8 *, 0x18) != 0 ? (u8) (fn_80141898() == 0) : 1,
                    lbl_8038691C, lbl_80386918, lbl_80386914, lbl_80386910, lbl_8038690C, lbl_80386908);
        v0 = fn_801EFB1C(lbl_80386910);
        v1 = fn_801EFB1C(lbl_80386914);
        handle = fn_801EFB1C(lbl_80386918);
        fn_80189314(fn_801EFB1C(lbl_8038691C), handle, v1, v0);
    }
    fn_801884DC((u32 *) &lbl_802FA170, 1);
    PSMTXIdentity(mtx);
    fn_80187990(mtx, 0, 1);
    fn_80187260(mtx, 0);
    sp18 = *arg1;
    fn_80184810(4, &sp18);
    fn_80188110(0, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C);
    fn_80181D70(0, (u32 *) &lbl_80248CA8);
    fn_80182604(1, 1, 1, 0, 0);
    fn_80182218(0, 1, 4, 0, 0x7D);
    fn_801862C0(0, 0, 0, 4, 0xFF, 0xFF, 0xFF);
    fn_80185370(0, 0xF, 8, 0xA, 0xF, 0, 0, 0, 1, 0);
    fn_801855BC(0, 7, 4, 5, 7, 0, 0, 0, 1, 0, 0, 0);
    fn_801849A4(4, 0, 0, 0, 0, 0, 2);
    fn_801849A4(5, 0, 0, 0, 0, 0, 2);
    fn_801861BC(7, 0, 0, 7, 0);
    fn_8018507C(0, 0, 0);
    fn_80184FD0(1, 4, 5, 0xF, (u8) lbl_80385940, (u8) lbl_80385944, (u8) lbl_80385948);
    fn_8018916C(1);
    return fn_801819CC(&lbl_80248CD8);
}
