#include "types.h"

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

extern void *memset(void *, int, unsigned int);
extern void fn_801E0538(u8 *, ...);
extern u8 *fn_801E420C(void);
extern u32 fn_801E3E14(s32);
extern u32 fn_801E27F4(u8 *, void *, u32);
extern void fn_801E4588(u8 *);
extern void fn_801E0D0C(u8 *);
extern void fn_801E1178(u32);
extern void fn_801A8644(void *);
extern void fn_801E088C(u32);
extern s32 fn_801D71A0(u32);
extern void fn_801E5BFC(u8 *);
extern s32 fn_801E3EE8(void);
extern void fn_801D5984(u32, void *, u32, u32);
extern void fn_801D95B8(u32, u32, u32);
extern void fn_801D5C94(u32, s32, s32);
extern void *fn_801AA304(u32, u32, u32);
extern void *fn_801A94D4(s32, s32);
extern s32 fn_801D93E0(u32, s32, void *);
extern void fn_801E53E4(u8 *, s32);
extern void fn_801E53DC(u8 *, s32);
extern u32 fn_801E08AC(u32);
extern void fn_801E4264(u8 *, s32);
extern void *fn_801A871C(void *);
extern void fn_801A863C(void *, u32);
extern s32 fn_801E13B8(u8 *);
extern u32 fn_801E1198(u32, u32, u32, u32);
extern void fn_801E0EE0(u8 *, u32);
extern u32 fn_801E0D44(u8 *);
extern s32 fn_801E0CA0(u8 *);
extern void fn_801E0C84(u8 *);
extern void fn_801DFB98(u8 *);
extern void fn_801DFB40(u8 *);

extern u8 lbl_8021B150[];
extern u8 lbl_802981A8[];

#define SLOT_CLEANUP(_SLOT, _BASE) \
    do { \
        u8 *_s = (u8 *)(_SLOT); \
        u8 *_b = (u8 *)(_BASE); \
        if (_s != 0) { \
            s32 _i; \
            fn_801E4588(_s); \
            *(s32 *)(_s + 4) = 0; \
            fn_801E0D0C(_s); \
            { u32 _v = *(u32 *)(_s + 0xAC); if (_v) fn_801E1178(_v); } \
            { void *_v = *(void **)(_s + 0x4C); if (_v != 0) fn_801A8644(_v); } \
            { u32 _v = *(u32 *)(_s + 0x44); if (_v != 0) fn_801E088C(_v); } \
            { void **_o = *(void ***)(_s + 0x1D4); if (_o != 0) { void **_vt = *_o; (*(void (**)(void *))((u8 *)_vt + 0xC))(_o); } } \
            { void **_o = *(void ***)(_s + 0x1F4); if (_o != 0) { void **_vt = *_o; (*(void (**)(void *))((u8 *)_vt + 0xC))(_o); } } \
            { u32 _v = *(u32 *)(_s + 0x40); if (_v != 0) { if (fn_801D71A0(_v) != 0) { fn_801E3E14(-0x132); fn_801E0538(_b + 0xE4); } } } \
            fn_801E5BFC(_s + 0x294); \
            _i = 0; \
            do { \
                s32 _off = ((0x1F - _i) * 4) + 0x214; \
                u32 _it = *(u32 *)(_s + _off); \
                if (_it != 0) { \
                    if (*(u32 *)(_s + 0x200) == 0) { \
                        u8 *_ctx = fn_801E420C(); \
                        (*(void (**)(u32, u32))(*(u32 *)(_ctx + 0x2C)))(*(u32 *)(_ctx + 0x30), _it); \
                    } \
                    *(s32 *)(_s + 0x210) = *(s32 *)(_s + 0x210) - 1; \
                    *(u32 *)(_s + _off) = 0; \
                } \
                _i++; \
            } while (_i < 0x20); \
            if (*(s32 *)(_s + 0x210) != 0) { \
                fn_801E0538(_b + 0x104); \
            } \
            memset(_s, 0, 0x2B8); \
            *(s32 *)(_s + 4) = 0; \
            *(u8 **)_s = lbl_802981A8; \
        } \
    } while (0)

u32 fn_801E167C(void *arg0)
{
    void *a0;
    u8 *base;
    u8 *ctx;
    u8 *slot;
    s32 idx;
    u32 v40;
    u32 ac;

    a0 = arg0;
    base = lbl_8021B150;

    if (a0 == 0) {
        fn_801E0538(base + 0x18C);
        return 0;
    }

    {
        s32 t = *(s32 *)((u8 *)a0 + 0x24);
        s32 ok = 1;
        if (t != 0 && t != 3) {
            fn_801E0538(base + 0x168);
            ok = 0;
        }
        if (ok != 1) {
            return 0;
        }
    }

    ctx = fn_801E420C();
    idx = 0;
    slot = ctx + 0x6C;
    if (*(s32 *)(ctx + 0x70) != 0) {
        slot = ctx + 0x324;
        idx = 1;
        if (*(s32 *)(ctx + 0x328) != 0) {
            slot = ctx + 0x5DC;
            idx = 2;
            if (*(s32 *)(ctx + 0x5E0) != 0) {
                slot = ctx + 0x894;
                idx = 3;
                if (*(s32 *)(ctx + 0x898) != 0) {
                    slot = ctx + 0xB4C;
                    idx = 4;
                    if (*(s32 *)(ctx + 0xB50) != 0) {
                        slot = ctx + 0xE04;
                        idx = 5;
                        if (*(s32 *)(ctx + 0xE08) != 0) {
                            slot = ctx + 0x10BC;
                            idx = 6;
                            if (*(s32 *)(ctx + 0x10C0) != 0) {
                                slot = ctx + 0x1374;
                                idx = 7;
                                if (*(s32 *)(ctx + 0x1378) != 0) {
                                    idx = 8;
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    if (idx == 8) {
        fn_801E3E14(-0xB);
        fn_801E0538(base + 0x1B8);
        return 0;
    }

    ctx = fn_801E420C();
    if (*(u32 *)((u8 *)a0 + 0x18) == 0) {
        s32 bad = 0;
        if (*(u32 *)(ctx + 0x28) == 0) bad = -1;
        if (*(u32 *)(ctx + 0x2C) == 0) bad = -1;
        if (bad == -1) {
            fn_801E0538(base + 0x208, bad);
            return 0;
        }
    }

    if (slot != 0) {
        memset(slot, 0, 0x2B8);
    }

    *(u32 *)(slot + 0x200) = *(u32 *)((u8 *)a0 + 0x18);
    *(s32 *)(slot + 0x204) = *(s32 *)((u8 *)a0 + 0x1C);
    *(u32 *)(slot + 0x208) = *(u32 *)((u8 *)a0 + 0x18);
    *(s32 *)(slot + 0x20C) = 0;
    *(s32 *)(slot + 0x210) = 0;
    {
        s32 j = 0;
        if (j < 0x20) {
            s32 *p = (s32 *)(slot + 0x214);
            p[0]=0;p[1]=0;p[2]=0;p[3]=0;p[4]=0;p[5]=0;p[6]=0;p[7]=0;
            p[8]=0;p[9]=0;p[10]=0;p[11]=0;p[12]=0;p[13]=0;p[14]=0;p[15]=0;
            p[16]=0;p[17]=0;p[18]=0;p[19]=0;p[20]=0;p[21]=0;p[22]=0;p[23]=0;
            p[24]=0;p[25]=0;p[26]=0;p[27]=0;p[28]=0;p[29]=0;p[30]=0;p[31]=0;
        }
    }

    *(s32 *)(slot + 0x0C) = *(s32 *)((u8 *)a0 + 0x00);
    *(s32 *)(slot + 0x10) = *(s32 *)((u8 *)a0 + 0x04);
    *(s32 *)(slot + 0x14) = *(s32 *)((u8 *)a0 + 0x08);
    *(s32 *)(slot + 0x18) = *(s32 *)((u8 *)a0 + 0x0C);
    *(s32 *)(slot + 0x1C) = *(s32 *)((u8 *)a0 + 0x10);
    *(s32 *)(slot + 0x20) = *(s32 *)((u8 *)a0 + 0x14);
    *(u32 *)(slot + 0x24) = *(u32 *)((u8 *)a0 + 0x18);
    *(s32 *)(slot + 0x28) = *(s32 *)((u8 *)a0 + 0x1C);
    *(s32 *)(slot + 0x2C) = *(s32 *)((u8 *)a0 + 0x20);
    *(s32 *)(slot + 0x30) = *(s32 *)((u8 *)a0 + 0x24);
    *(u32 *)(slot + 0x34) = *(u32 *)((u8 *)a0 + 0x28);
    *(s32 *)(slot + 0x38) = *(s32 *)((u8 *)a0 + 0x2C);

    v40 = fn_801E27F4(slot, a0, *(u32 *)((u8 *)a0 + 0x28));
    *(u32 *)(slot + 0x40) = v40;
    if (!v40) {
        fn_801E0538(base + 0x244);
        SLOT_CLEANUP(slot, base);
        return 0;
    }

    {
        u32 *p17c = *(u32 **)(slot + 0x17C);
        if (p17c == 0) {
            fn_801E0538(base + 0x268);
        } else {
            s32 v1c = *(s32 *)(slot + 0x1C);
            u32 p8 = p17c[2];
            u32 p4 = p17c[1];
            void *p0 = (void *)p17c[0];
            s32 need = (v1c + 3) * (s32)p8;
            if ((s32)p4 < need) {
                fn_801E0538(base + 0x2A0);
            } else {
                if (fn_801E3EE8() == 1) {
                    fn_801D5984(v40, p0, (u32)(v1c + 3), p8);
                }
            }
        }
    }

    {
        s32 a14 = *(s32 *)((u8 *)a0 + 0x14);
        s32 a00 = *(s32 *)((u8 *)a0 + 0x00);
        s32 a04 = *(s32 *)((u8 *)a0 + 0x04);
        s32 v27;
        s32 t;
        if (a14 <= 0) a14 = 1;
        if (a00 == 2) {
            t = a04 >> 3; if (t < 0) t = 0; t = t >> 11; if (t < 0) t += 0; v27 = a14 * (t << 11);
        } else if (a00 == 3) {
            t = a04 >> 3; if (t < 0) t = 0; t = t >> 11; if (t < 0) t += 0; v27 = a14 * (t << 11);
        } else {
            t = a04 >> 3; if (t < 0) t = 0; t = t >> 11; if (t < 0) t += 0; v27 = a14 * (t << 11);
        }
        *(s32 *)(slot + 0x5C) = v27;
    }

    {
        u8 *ctx3 = fn_801E420C();
        s32 v23v = *(s32 *)(ctx3 + 0x0C);
        s32 v25v = *(s32 *)(ctx3 + 0x08);
        fn_801D95B8(v40, 8, 0);
        fn_801D95B8(v40, 1, 1);
        fn_801D95B8(v40, 0, 0);
        fn_801D95B8(v40, 0x17, 4);
        {
            union { f64 d; u32 u[2]; } conv;
            union { f64 d; u32 u[2]; } conv2;
            f64 magic = *(f64 *)(base + 0x370);
            f32 basef = *(f32 *)(base + 0x2DC);
            s32 prod = v25v * v23v;
            s32 val = prod * 1000;
            f32 result;
            s32 ival;

            conv.u[0] = 0x43300000; conv.u[1] = (u32)val ^ 0x80000000;
            result = basef + (f32)(conv.d - magic);
            ival = (s32)result;
            conv2.u[0] = 0x43300000; conv2.u[1] = (u32)ival ^ 0x80000000;
            if ((conv2.d - magic) > (f64)result) ival = ival - 1;

            fn_801D95B8(v40, 0x2D, (u32)ival);
            fn_801D95B8(v40, 0x2C, (u32)ival);
            fn_801D95B8(v40, 0x2A, (u32)ival);
        }
        fn_801D95B8(v40, 0x0F, 2);
        fn_801D95B8(v40, 0x33, 0);
        fn_801D95B8(v40, 0x0E, 0);
        fn_801D95B8(v40, 0x1C, 0);
        fn_801D5C94(v40, 5, 0);
    }

    {
        void *p = fn_801AA304(*(u32 *)(slot + 0x1D8), *(u32 *)(slot + 0x1DC), *(u32 *)(slot + 0x1E0));
        *(void **)(slot + 0x1D4) = p;
        if (p == 0) { fn_801E0538(base + 0x2E0); SLOT_CLEANUP(slot, base); return 0; }
    }
    {
        void *p = fn_801A94D4(0, 0);
        *(void **)(slot + 0x1F4) = p;
        if (p == 0) { fn_801E0538(base + 0x304); SLOT_CLEANUP(slot, base); return 0; }
    }

    *(u8 **)slot = lbl_802981A8;
    *(s32 *)(slot + 0x3C) = 1;
    *(s32 *)(slot + 0x6C) = 0;
    *(s32 *)(slot + 0x08) = 0;
    *(s32 *)(slot + 0x50) = *(s32 *)((u8 *)a0 + 0x20);
    *(s32 *)(slot + 0x54) = *(s32 *)((u8 *)a0 + 0x20);

    if (fn_801D93E0(v40, 3, (void *)(slot + 0x48)) != 0) {
        *(s32 *)(slot + 0x48) = 0;
    }

    *(s32 *)(slot + 0x70) = 1;
    *(u8 *)(slot + 0x74) = 0;
    *(u8 *)(slot + 0x75) = 0;
    *(u8 *)(slot + 0x76) = 0;
    *(u8 *)(slot + 0x77) = 0;
    *(s32 *)(slot + 0x60) = 0;
    fn_801E53E4(slot, 0);
    fn_801E53DC(slot, 0);
    *(s32 *)(slot + 0x58) = 1;
    *(s32 *)(slot + 0x88) = 0;

    *(u32 *)(slot + 0x44) = fn_801E08AC(*(u32 *)(slot + 0x1D4));
    if (*(u32 *)(slot + 0x44) == 0) {
        SLOT_CLEANUP(slot, base);
        return 0;
    }

    fn_801E4264(slot, 0);
    *(void **)(slot + 0x4C) = fn_801A871C(*(void **)(slot + 0x1D4));
    *(s32 *)(slot + 0x78) = 0;
    fn_801A863C(*(void **)(slot + 0x4C), *(u32 *)(slot + 0x44));

    if (fn_801E13B8(slot) == -1) {
        SLOT_CLEANUP(slot, base);
        return 0;
    }

    ac = fn_801E1198(*(u32 *)(slot + 0xB0), *(u32 *)(slot + 0xB4), *(u32 *)((u8 *)a0 + 0x08), *(u32 *)((u8 *)a0 + 0x0C));
    if (ac == 0) {
        fn_801E0538(base + 0x328);
        SLOT_CLEANUP(slot, base);
        return 0;
    }
    *(u32 *)(slot + 0xAC) = ac;

    fn_801E0EE0(slot, *(u32 *)(slot + 0x2C));
    *(u32 *)(slot + 0x190) = fn_801E0D44(slot);

    if (fn_801E0CA0(slot) != 0) {
        fn_801E0538(base + 0x344);
        SLOT_CLEANUP(slot, base);
        return 0;
    }

    fn_801E0C84(slot);
    fn_801DFB98(slot);
    fn_801DFB40(slot);
    *(s32 *)(slot + 4) = 1;
    return (u32)(u8 *)slot;
}
