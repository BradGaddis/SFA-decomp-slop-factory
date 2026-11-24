#include "types.h"
extern u32 fn_800B2298();
extern u32 fn_800B22F0();
extern u32 fn_800B2BA8();
extern u32 fn_800B2C9C();
extern u32 fn_800B4B64();
extern u32 fn_800B4B6C();
extern u32 fn_800B4BE0();
extern u32 fn_800B4BE8();
extern u32 fn_800B6244();
extern u32 fn_800B624C();
extern u32 fn_800B76E0();
extern u32 fn_800B76E8();
extern u32 fn_800B8C48();
extern u32 fn_800B8C50();
extern u32 fn_800BB358();
extern u32 fn_800BB360();
extern u32 fn_800BB368();
extern u32 fn_800BB370();
extern u32 fn_800BD638();
extern u32 fn_800BD640();
extern u32 fn_800BFA10();
extern u32 fn_800BFA18();
extern u32 fn_800C1C0C();
extern u32 fn_800C1C14();
extern u32 fn_8003CFD0();
extern u32 fn_8003D1D4();
extern u32 fn_8009F818();
extern u32 fn_800A9104();
extern u32 fn_800B49DC();
extern u32 fn_8017B684();
extern u32 fn_80196640();
__declspec(section ".data") extern M2C_UNK lbl_802496B0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2D0C;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern u32 lbl_803854B0;
extern u32 lbl_803854B4;
extern u32 lbl_803854B8;
extern u32 lbl_803854BC;
extern u32 lbl_803854C0;
extern u32 lbl_803854C4;
extern u32 lbl_803854C8;
extern u32 lbl_803854CC;
extern u32 lbl_803854D0;
extern u32 lbl_803854D4;
extern u32 lbl_80386068;
extern u32 lbl_80386118;
extern s8 lbl_8038611C;
extern u32 lbl_80386120;
extern const f32 lbl_80388FE0;
extern const f32 lbl_80388FE4;
extern const f32 lbl_80388FE8;
extern const f32 lbl_80388FEC;
extern const f32 lbl_80388FF0;
extern const f32 lbl_80388FF4;
extern const f32 lbl_80388FF8;
extern const f32 lbl_80388FFC;
extern const f32 lbl_80389000;
extern const f32 lbl_80389004;
extern const f32 lbl_80389008;
extern const f32 lbl_8038900C;
extern const f32 lbl_80389010;
extern const f32 lbl_80389014;
extern const f32 lbl_80389018;

typedef union {
    u32 w[8];
    f32 f[8];
} BlkM;

typedef union {
    u32 w[2];
    f32 f[2];
} BlkN;

typedef struct {
    BlkM m;
    f32 f0;
    f32 f1;
    BlkN n;
} Blk;

typedef struct {
    u8 pad00[4];
    s8 f04;
    u8 pad05;
    u16 f06;
    u8 pad08[0x18];
    u32 f20;
    u32 f24;
    u32 f28;
    u32 f2c;
    u8 pad30[0x10];
    u32 f40;
    u32 f44;
    u32 f48;
    u8 pad4c[0x0c];
    u32 f58;
    u32 f5c;
    u32 f60;
    s32 f64;
    u8 pad68[0x0a];
    u16 f72;
    u16 f74;
    u8 pad76[0x0a];
    s32 f80;
    u8 pad84[0x08];
    u32 f8c;
    s32 f90;
    u32 f94;
    u8 pad98[0x08];
    f32 fa0;
    f32 fa4;
    f32 fa8;
    u8 padac[4];
    f32 fb0;
    f32 fb4;
    f32 fb8;
    f32 fbc;
    f32 fc0;
    f32 fc4;
    s32 fc8;
    s32 fcc;
    f32 fd0;
    f32 fd4;
    f32 fd8;
    f32 fdc;
    u32 fe0;
    u32 fe4;
    u8 pade8[0x58];
    Blk b[12];
    u32 f380;
    u32 f384;
} Obj;

#define COPY_BLK(d, s) do { (d)->m = (s)->m; (d)->f0 = (s)->f0; (d)->f1 = (s)->f1; (d)->n = (s)->n; } while (0)

u32 fn_800B16D4(Obj *o, f32 farg0, f32 farg1, f32 farg2) {
    u8 *tbl = (u8 *) &lbl_802496B0;
    u8 *tblhi = (u8 *) &lbl_802496B0 + 0x10000;
    u32 v;
    u32 sp1C;
    u32 sp18;
    u32 s1C;
    u32 s18;
    u32 sp14;
    u32 sp10;
    u32 spC;
    u32 sp8;
    s32 i;
    u8 *p;

    if ((u32) lbl_80386068 == 0U) {
        return 0U;
    }
    o = (Obj *) fn_8003D1D4((s32) &lbl_802B2900, (s32) o, -1, 0x390);
    if (o != 0) {
    o->f20 = (u32) fn_800B2C9C;
    o->f24 = (u32) fn_800B2BA8;
    o->f2c = (u32) fn_800B22F0;
    o->f28 = (u32) fn_800B2298;
    o->f04 = 0;
    o->f06 = (u16) (o->f06 | 1);
    fn_80196640(0x10100020, 0x45, 0x41, 3, 0);
    fn_8017B684(0x10100020, &spC, &sp8, 0);
    fn_8017B684(0x10002AFD, &sp1C, &sp18, 0);
    s1C = sp1C;
    s18 = sp18;
    o->f72 = 0x98U;
    o->f74 = 0x156U;
    o->f80 = -1;
    lbl_8038611C = 0;
    o->fa0 = (f32) s1C * lbl_80388FE0 + (f32) o->f72;
    o->fa4 = (f32) s18 * lbl_80388FE0 + (f32) o->f74;
    o->fa8 = lbl_80388FE4;
    o->fb0 = lbl_80388FE8;
    o->fb4 = lbl_80388FE8;
    o->fb8 = (f32) s1C;
    o->fbc = (f32) s18;
    o->fc0 = lbl_80388FE4;
    o->fc4 = lbl_80388FE4;
    o->fc8 = 0;
    o->fcc = 4;
    o->fd0 = lbl_80388FE4;
    o->fd4 = lbl_80388FE4;
    o->fd8 = lbl_80388FE4;
    o->fdc = lbl_80388FE0;
    o->fe0 = 0x01000214;
    o->fe4 = 0x10002AFD;
    o->f94 = 0x10100020;
    o->b[0].m.f[0] = lbl_80388FEC + (f32) o->f72;
    o->b[0].m.f[1] = lbl_80388FF0 + (f32) o->f74;
    o->b[0].m.f[4] = lbl_80388FE4;
    o->b[0].m.f[5] = lbl_80388FE4;
    o->b[0].m.f[6] = lbl_80388FE4;
    o->b[0].m.f[7] = lbl_80388FE8;
    o->b[0].f0 = lbl_80388FE8;
    o->b[0].f1 = lbl_80388FE8;
    COPY_BLK(&o->b[1], &o->b[0]);
    COPY_BLK(&o->b[2], &o->b[0]);
    COPY_BLK(&o->b[3], &o->b[0]);
    o->b[1].m.f[0] = o->b[1].m.f[0] + lbl_80388FF4;
    o->b[1].f0 = lbl_80388FF8;
    o->b[2].m.f[1] = o->b[2].m.f[1] + lbl_80388FFC;
    o->b[2].f1 = lbl_80388FF8;
    o->b[3].m.f[0] = o->b[3].m.f[0] + lbl_80388FF4;
    o->b[3].m.f[1] = o->b[3].m.f[1] + lbl_80388FFC;
    o->b[3].f0 = lbl_80388FF8;
    o->b[3].f1 = lbl_80388FF8;
    p = (u8 *) o;
    for (i = 0; i < 2; i++) {
        COPY_BLK((Blk *) (p + 0x200), (Blk *) (p + 0x140));
        ((Blk *) (p + 0x200))->m.f[6] = lbl_80388FE8;
        ((Blk *) (p + 0x200))->m.f[5] = lbl_80388FE8;
        ((Blk *) (p + 0x200))->m.f[4] = lbl_80388FE8;
        ((Blk *) (p + 0x200))->m.f[7] = lbl_80389000;
        COPY_BLK((Blk *) (p + 0x230), (Blk *) (p + 0x170));
        ((Blk *) (p + 0x230))->m.f[6] = lbl_80388FE8;
        ((Blk *) (p + 0x230))->m.f[5] = lbl_80388FE8;
        ((Blk *) (p + 0x230))->m.f[4] = lbl_80388FE8;
        ((Blk *) (p + 0x230))->m.f[7] = lbl_80389000;
        p += 0x60;
    }
    fn_8017B684(0x10002AFC, &sp14, &sp10, 0);
    o->b[8].m.f[0] = lbl_80389004 + (f32) o->f72;
    o->b[8].m.f[1] = lbl_80389008 + (f32) o->f74;
    o->b[8].m.f[4] = lbl_8038900C;
    o->b[8].m.f[5] = lbl_8038900C;
    o->b[8].m.f[6] = lbl_8038900C;
    o->b[8].m.f[7] = lbl_8038900C;
    o->b[8].f0 = lbl_80388FE8;
    o->b[8].f1 = lbl_80388FE8;
    COPY_BLK(&o->b[9], &o->b[8]);
    COPY_BLK(&o->b[10], &o->b[8]);
    COPY_BLK(&o->b[11], &o->b[8]);
    o->b[9].m.f[0] = o->b[9].m.f[0] + lbl_80389010;
    o->b[9].m.f[1] = o->b[9].m.f[1] + lbl_80389014;
    o->b[9].f0 = lbl_80389010;
    o->b[10].m.f[1] = o->b[10].m.f[1] + lbl_80389010;
    o->b[10].f1 = lbl_80389010;
    o->b[11].m.f[0] = o->b[11].m.f[0] + lbl_80389018;
    o->b[11].m.f[1] = o->b[11].m.f[1] + lbl_80389010;
    o->b[11].f0 = lbl_80389010;
    o->b[11].f1 = lbl_80389010;
    o->f40 = 0;
    o->f58 = 0;
    o->f44 = 0;
    o->f5c = 0;
    o->f48 = 0;
    o->f60 = 0;
    switch (((u8 *) &lbl_802A2B60)[0x140]) {
    case 0:
        v = (u32) lbl_80386120;
        o->f8c = v;
        if (v != 0U) {
            o->f90 = (s32) fn_8009F818((s32) o->f8c, 0);
            fn_800A9104(((u8 *) &lbl_802A2D0C)[6], o->f90);
            o->f64 = (s32) fn_8009F818((s32) o->f8c, 1);
            fn_800B49DC(o, (u32) (tbl + 0x6F4), lbl_803854B0, 0x19U);
            o->f380 = (u32) fn_800C1C14;
            o->f384 = (u32) fn_800C1C0C;
        }
        break;
    case 1:
        v = (u32) lbl_80386120;
        o->f8c = v;
        if (v != 0U) {
            o->f90 = (s32) fn_8009F818((s32) o->f8c, 0);
            fn_800A9104(((u8 *) &lbl_802A2D0C)[6], o->f90);
            o->f64 = (s32) fn_8009F818((s32) o->f8c, 1);
            fn_800B49DC(o, (u32) (tbl + 0x1BF4), lbl_803854B4, 0x1AU);
            o->f380 = (u32) fn_800BFA18;
            o->f384 = (u32) fn_800BFA10;
        }
        break;
    case 2:
        v = (u32) lbl_80386120;
        o->f8c = v;
        if (v != 0U) {
            o->f90 = (s32) fn_8009F818((s32) o->f8c, 0);
            fn_800A9104(((u8 *) &lbl_802A2D0C)[6], o->f90);
            o->f64 = (s32) fn_8009F818((s32) o->f8c, 1);
            fn_800B49DC(o, (u32) (tbl + 0x2FF4), lbl_803854B8, 0x1BU);
            o->f380 = (u32) fn_800BD640;
            o->f384 = (u32) fn_800BD638;
        }
        break;
    case 3:
        v = (u32) lbl_80386120;
        o->f8c = v;
        if (v != 0U) {
            o->f90 = (s32) fn_8009F818((s32) o->f8c, 0);
            fn_800A9104(((u8 *) &lbl_802A2D0C)[6], o->f90);
            o->f64 = (s32) fn_8009F818((s32) o->f8c, 1);
            fn_800B49DC(o, (u32) (tbl + 0x4ED4), lbl_803854BC, 0x1CU);
            o->f380 = (u32) fn_800BB370;
            o->f384 = (u32) fn_800BB368;
        }
        break;
    case 4:
        v = (u32) lbl_80386120;
        o->f8c = v;
        if (v != 0U) {
            o->f90 = (s32) fn_8009F818((s32) o->f8c, 0);
            fn_800A9104(((u8 *) &lbl_802A2D0C)[6], o->f90);
            o->f64 = (s32) fn_8009F818((s32) o->f8c, 1);
            fn_800B49DC(o, (u32) (tbl + 0x6874), lbl_803854C0, 0x1DU);
            o->f380 = (u32) fn_800BB360;
            o->f384 = (u32) fn_800BB358;
        }
        break;
    case 5:
        v = (u32) lbl_80386120;
        o->f8c = v;
        if (v != 0U) {
            o->f90 = (s32) fn_8009F818((s32) o->f8c, 0);
            fn_800A9104(((u8 *) &lbl_802A2D0C)[6], o->f90);
            o->f64 = (s32) fn_8009F818((s32) o->f8c, 1);
            fn_800B49DC(o, (u32) (tbl + 0x7E74), lbl_803854C4, 0x17U);
            o->f380 = (u32) fn_800B8C50;
            o->f384 = (u32) fn_800B8C48;
        }
        break;
    case 6:
        v = (u32) lbl_80386120;
        o->f8c = v;
        if (v != 0U) {
            o->f90 = (s32) fn_8009F818((s32) o->f8c, 0);
            fn_800A9104(((u8 *) &lbl_802A2D0C)[6], o->f90);
            o->f64 = (s32) fn_8009F818((s32) o->f8c, 1);
            fn_800B49DC(o, (u32) (tblhi - 0x66EC), lbl_803854C8, 0x18U);
            o->f380 = (u32) fn_800B76E8;
            o->f384 = (u32) fn_800B76E0;
        }
        break;
    case 7:
        v = (u32) lbl_80386120;
        o->f8c = v;
        if (v != 0U) {
            o->f90 = (s32) fn_8009F818((s32) o->f8c, 0);
            fn_800A9104(((u8 *) &lbl_802A2D0C)[6], o->f90);
            o->f64 = (s32) fn_8009F818((s32) o->f8c, 1);
            fn_800B49DC(o, (u32) (tblhi - 0x66EC), lbl_803854CC, 0x1EU);
            o->f380 = (u32) fn_800B624C;
            o->f384 = (u32) fn_800B6244;
        }
        break;
    case 8:
        v = (u32) lbl_80386120;
        o->f8c = v;
        if (v != 0U) {
            o->f90 = (s32) fn_8009F818((s32) o->f8c, 0);
            fn_800A9104(((u8 *) &lbl_802A2D0C)[6], o->f90);
            o->f64 = (s32) fn_8009F818((s32) o->f8c, 1);
            fn_800B49DC(o, (u32) (tblhi - 0x498C), lbl_803854D0, 0x1FU);
            o->f380 = (u32) fn_800B4BE8;
            o->f384 = (u32) fn_800B4BE0;
        }
        break;
    case 9:
        v = (u32) lbl_80386120;
        o->f8c = v;
        if (v != 0U) {
            o->f90 = (s32) fn_8009F818((s32) o->f8c, 0);
            fn_800A9104(((u8 *) &lbl_802A2D0C)[6], o->f90);
            o->f64 = (s32) fn_8009F818((s32) o->f8c, 1);
            fn_800B49DC(o, (u32) (tblhi - 0x17EC), lbl_803854D4, 0x20U);
            o->f380 = (u32) fn_800B4B6C;
            o->f384 = (u32) fn_800B4B64;
        }
        break;
    }
    if (o->f8c == 0U) {
        fn_8003CFD0((u32) &lbl_802B2900, o);
        return 0U;
    }
    lbl_80386118 = (u32) o;
    }
    return (u32) o;
}
