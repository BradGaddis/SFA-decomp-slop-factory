#include "types.h"

/*
 * fn_12_1EA50 (module 12 / m9) - per-frame update of a 9-slot "ring" of
 * rotating sub-objects plus the head pose that follows them.
 *
 * Object layout used here (offsets into the 0x7xx-byte owner object):
 *   0x0C0  matrix, world transform                  (fn_800134B4 dst)
 *   0x0E4  f32 xyz, current position
 *   0x0F0  f32 xyz, interpolated position           (fn_800139B8 src2)
 *   0x0FC  f32 xyz, previous position               (fn_800139B8 src2)
 *   0x108  s16 xyz, current euler angles            (fn_800139B8 src)
 *   0x10E  s16 xyz, previous euler angles           (fn_800139B8 src)
 *   0x114  f32, interpolation factor of the head
 *   0x118  s16 xyz, previous/current/next angle     0x118 0x11A 0x11C
 *   0x11E  s16, next vertical angle
 *   0x120  s16, "head active" flag
 *   0x122  s16, countdown for the head state
 *   0x124  s16, index of the slot being (re)spawned
 *   0x126  s16, sound handle
 *   0x128  s32, frame accumulator (32.32 fixed point)
 *   0x12C  f32, sound repeat distance
 *   0x130  9 * 0x4C bytes, the rotating slots
 *   0x3DC  sound emitter state passed to fn_80013454/fn_800911D4
 */

extern u8 lbl_12_rodata_C08;
extern f32 lbl_12_rodata_C18;
extern f32 lbl_12_rodata_C20;
extern f32 lbl_12_rodata_C38;
extern f32 lbl_12_rodata_C54;
extern f32 lbl_12_rodata_C58;
extern f32 lbl_12_rodata_C5C;
extern f32 lbl_12_rodata_C60;
extern f32 lbl_12_rodata_C64;
extern f32 lbl_12_rodata_C68;
extern f32 lbl_12_rodata_C6C;
extern f32 lbl_12_rodata_C70;
extern f32 lbl_12_rodata_C74;
extern f32 lbl_12_rodata_C78;
extern u8 lbl_12_data_CDC;
extern u8 lbl_8029B2F0;
extern u8 lbl_802B2900;
extern s32 lbl_80385AFC;
extern f32 lbl_80385B00;
extern u8 lbl_80385C90;
extern u8 *lbl_12_bss_68;

/* rotation matrix from euler angles + translation (dst, angles, mode, pos) */
extern void fn_800139B8(void *dst, void *src, s32 n, void *src2);
/* project a world position into screen space */
extern void fn_80013160(void *out, void *in, void *m);
/* dst = a * b */
extern void fn_800134B4(void *dst, void *a, void *b);
/* position a 3D sound emitter */
extern void fn_80013454(void *a, void *b, void *c);
extern void fn_8003CFD0(void *a, void *b);
/* per-slot animation tick / start */
extern void fn_80067A14(s32 a);
extern void fn_800679D4(s32 a);
extern s32 fn_80015AFC(s32 a);
extern s32 fn_80091020(s32 a, f32 b);
extern s32 fn_800911D4(s32 a, void *b, s32 c, void *d, f32 e, f32 f);

#define S16(o) (*(s16 *)(arg0 + (o)))
#define F32(o) (*(f32 *)(arg0 + (o)))
#define S32(o) (*(s32 *)(arg0 + (o)))

void fn_12_1EA50(u8 *arg0)
{
    s16 ang[3];      /* euler angles handed to the matrix builder        */
    f32 q[12];       /* 3x4 matrix built from the previous pose         */
    f32 vec[3];      /* scratch xyz: position, then per-slot delta      */
    s32 tbl[4];      /* 4 (state) pairs copied out of rodata            */
    u8 mtx[0x30];    /* 3x4 matrix scratch                              */
    f32 t114;
    f32 inv;
    f32 c20v;
    f32 c5c;
    s16 t11c;
    s32 phi;
    s32 i;
    s32 nxt;
    u8 *ent;
    u8 *p;
    f32 zero;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 d2;
    f32 d3;
    f32 d4;

    /* state-pair table (two s16 per entry, indexed by lbl_80385C90) */
    tbl[0] = ((s32 *)&lbl_12_rodata_C08)[0];
    tbl[1] = ((s32 *)&lbl_12_rodata_C08)[1];
    tbl[2] = ((s32 *)&lbl_12_rodata_C08)[2];
    tbl[3] = ((s32 *)&lbl_12_rodata_C08)[3];
    fn_800139B8(q, arg0 + 0x10E, 4, arg0 + 0xFC);
    t114 = F32(0x114);
    if (t114 <= lbl_12_rodata_C18) {
        /* head state machine -------------------------------------------------- */
        S16(0x122) = S16(0x122) - 1;
        if (S16(0x120) == 0) {
            if (S16(0x122) <= 0) {
                S16(0x120) = 1;
                S16(0x122) = *(s16 *)((u8 *)tbl + lbl_80385C90 * 4);
            }
        } else if (S16(0x122) <= 0) {
            S16(0x120) = 0;
            S16(0x122) = *(s16 *)((u8 *)tbl + (lbl_80385C90 * 4 + 2));
        }
        vec[0] = F32(0xE4) - *(f32 *)(&lbl_8029B2F0 + 0);
        vec[1] = F32(0xE8) - *(f32 *)(&lbl_8029B2F0 + 4);
        vec[2] = F32(0xEC) - *(f32 *)(&lbl_8029B2F0 + 8);
        fn_80013160(vec, vec, &lbl_8029B2F0 + 0x2C);
        if (vec[2] > lbl_12_rodata_C54) {
            S16(0x120) = 0;
            S16(0x122) = 0;
        }
        if (S16(0x11E) > -0x14) {
            /* steer the head angle towards the slot angle -------------------- */
            t11c = S16(0x11C);
            if (t11c <= -3) {
                if (t11c < S16(0x118)) {
                    phi = 0;
                } else {
                    phi = (fn_80015AFC(2) * 2) >> 8;
                }
            } else if (t11c >= 3) {
                if (t11c > S16(0x118)) {
                    phi = 0;
                } else {
                    phi = ((fn_80015AFC(2) * 2) >> 8) - 1;
                }
            } else {
                if (t11c < S16(0x118)) {
                    phi = ((fn_80015AFC(2) * 2) >> 8) - 1;
                } else if (t11c > S16(0x118)) {
                    phi = (fn_80015AFC(2) * 2) >> 8;
                } else {
                    phi = ((fn_80015AFC(2) * 3) >> 8) - 1;
                }
            }
            S16(0x118) = S16(0x11C);
            S16(0x11A) = S16(0x11E);
            S16(0x11C) = S16(0x118) + phi;
            if (phi == 0) {
                S16(0x11E) = S16(0x11A) - 1;
            } else {
                S16(0x11E) = S16(0x11A);
            }
            c20v = lbl_12_rodata_C20;
            F32(0x114) = c20v;
            if (S16(0x120) != 0) {
                /* spawn a slot every time the head comes back up ------------- */
                ent = arg0 + (S16(0x124) * 0x4C) + 0x130;
                *(f32 *)(ent + 0x44) = lbl_12_rodata_C58;
                *(f32 *)(ent + 0x30) = c20v;
                *(f32 *)(ent + 0x38) = lbl_12_rodata_C18;
                ang[0] = 0;
                if (S16(0x11C) < S16(0x118)) {
                    ang[1] = 0x4000;
                } else if (S16(0x11C) > S16(0x118)) {
                    ang[1] = -0x4000;
                } else {
                    ang[1] = 0;
                }
                ang[2] = 0;
                vec[0] = lbl_12_rodata_C5C * (f32)S16(0x118);
                vec[1] = lbl_12_rodata_C60;
                vec[2] = lbl_12_rodata_C5C * (f32)S16(0x11A);
                fn_800139B8(mtx, ang, 4, vec);
                fn_800134B4(ent, mtx, q);
                *(f32 *)(ent + 0x40) = lbl_12_rodata_C18;
                S16(0x124) = S16(0x124) + 1;
                if (S16(0x124) >= 9) {
                    S16(0x124) = 0;
                }
            }
        }
    } else {
        F32(0x114) = t114 - lbl_12_rodata_C64;
    }

    /* head pose: lerp between the previous and the next head angle ---------- */
    t114 = F32(0x114);
    inv = lbl_12_rodata_C20 - t114;
    c5c = lbl_12_rodata_C5C;
    F32(0xF0) = c5c * (((f32)S16(0x118) * t114) + ((f32)S16(0x11C) * inv));
    F32(0xF8) = c5c * (((f32)S16(0x11A) * t114) + ((f32)S16(0x11E) * inv));
    fn_800139B8(mtx, arg0 + 0x108, 4, arg0 + 0xF0);
    fn_800134B4(arg0 + 0xC0, mtx, q);

    /* per-slot update ------------------------------------------------------- */
    zero = lbl_12_rodata_C18;
    i = 0;
    ent = arg0 + 0x130;
    do {
        fn_80067A14(*(s16 *)(ent + 0x48));
        if (*(f32 *)(ent + 0x44) > zero) {
            if (*(f32 *)(ent + 0x44) < lbl_12_rodata_C68) {
                *(f32 *)(ent + 0x30) = *(f32 *)(ent + 0x30) - lbl_12_rodata_C64;
                if (*(f32 *)(ent + 0x30) < lbl_12_rodata_C18) {
                    *(f32 *)(ent + 0x30) = lbl_12_rodata_C18;
                }
            }
            if (*(f32 *)(ent + 0x44) < lbl_12_rodata_C6C) {
                *(f32 *)(ent + 0x38) = *(f32 *)(ent + 0x38) + lbl_12_rodata_C64;
                if (*(f32 *)(ent + 0x38) > lbl_12_rodata_C20) {
                    *(f32 *)(ent + 0x38) = lbl_12_rodata_C20;
                }
            }
            if (*(f32 *)(ent + 0x38) > lbl_12_rodata_C38) {
                fn_800679D4(*(s16 *)(ent + 0x48));
            }
            nxt = (i == 8) ? 0 : i + 1;
            p = arg0 + (nxt * 0x4C);
            dx = *(f32 *)(p + 0x154) - *(f32 *)(ent + 0x24);
            vec[0] = dx;
            dy = *(f32 *)(p + 0x158) - *(f32 *)(ent + 0x28);
            vec[1] = dy;
            dz = *(f32 *)(p + 0x15C) - *(f32 *)(ent + 0x2C);
            vec[2] = dz;
            d2 = dx * dx;
            d3 = dy * dy;
            d4 = dz * dz;
            if (d2 + d3 + d4 <= lbl_12_rodata_C70) {
                *(f32 *)(ent + 0x34) = *(f32 *)(p + 0x160);
                *(f32 *)(ent + 0x3C) = *(f32 *)(p + 0x168);
            } else {
                *(f32 *)(ent + 0x34) = *(f32 *)(ent + 0x30);
                *(f32 *)(ent + 0x3C) = *(f32 *)(ent + 0x38);
            }
            if ((nxt == S16(0x124)) && (S16(0x120) != 0)) {
                *(f32 *)(ent + 0x40) = lbl_12_rodata_C5C *
                                       (lbl_12_rodata_C20 - F32(0x114));
            } else {
                *(f32 *)(ent + 0x40) = lbl_12_rodata_C5C;
            }
            *(f32 *)(ent + 0x44) = *(f32 *)(ent + 0x44) - lbl_80385B00;
        } else {
            *(f32 *)(ent + 0x44) = lbl_12_rodata_C18;
        }
        i++;
        ent += 0x4C;
    } while (i < 9);

    S32(0x128) = S32(0x128) + lbl_80385AFC;
    fn_80013454(arg0 + 0x3DC, &lbl_12_data_CDC, arg0 + 0xC0);
    if (S16(0x120) != 0) {
        if (S16(0x126) < 0) {
            S16(0x126) = fn_800911D4(0x1A, arg0 + 0x3DC, 0, arg0,
                                      lbl_12_rodata_C20, lbl_12_rodata_C74);
        }
    } else {
        S16(0x126) = fn_80091020(S16(0x126), lbl_12_rodata_C74);
    }
    if (lbl_12_bss_68 == NULL) {
        fn_8003CFD0(&lbl_802B2900, arg0);
    } else if (*(f32 *)(lbl_12_bss_68 + 0x38) > (lbl_12_rodata_C78 + F32(0x12C))) {
        fn_8003CFD0(&lbl_802B2900, arg0);
    }
}
