#include "types.h"
extern u32 fn_80123034();
extern u32 fn_800CA318();
extern void fn_12_6C18();
extern void fn_12_6C1C();
extern void fn_12_6E34();
extern void fn_12_6EB4();
extern u32 fn_801239BC();
extern void fn_8003CFD0();
extern u32 fn_80123238();
extern void fn_801EF254();
extern void fn_800C9B60();
extern void fn_8001F4C0();


__declspec(section ".data") extern u8 lbl_12_bss_20;
__declspec(section ".data") extern M2C_UNK lbl_12_bss_8;
__declspec(section ".data") extern M2C_UNK lbl_12_rodata_1C8;
__declspec(section ".data") extern s32 lbl_12_rodata_1EC;
__declspec(section ".data") extern f32 lbl_12_rodata_234;
__declspec(section ".data") extern f32 lbl_12_rodata_240;
__declspec(section ".data") extern f32 lbl_12_rodata_244;
__declspec(section ".data") extern const f32 lbl_12_rodata_254;
__declspec(section ".data") extern const f32 lbl_12_rodata_258;
__declspec(section ".data") extern f32 lbl_12_rodata_25C;
__declspec(section ".data") extern f32 lbl_12_rodata_2EC;
__declspec(section ".data") extern f32 lbl_12_rodata_308;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

/* 12-byte element: a pointer pair plus a halfword and a byte tag. */
typedef struct {
    u32 f0;
    u32 f4;
    u16 f8;
    u8 fA;
    u8 fB;
} E12;

/* the 36-byte rodata blob is three E12s. */
typedef struct {
    E12 e[3];
} E36;

/* the three f32 a vendor table row starts with. */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} C3;

/* the 8-byte pair copied before each lookup. */
typedef struct {
    u32 f0;
    u32 f4;
} T2;

__declspec(section ".data") extern C3 lbl_12_data_20;
__declspec(section ".data") extern C3 lbl_12_data_80;

typedef struct {
    u32 w[9];
} W36;

extern u8 *fn_8003D1D4();
extern void fn_8002010C();
extern s32 fn_80015AFC();
extern s32 fn_800D14F0();

/* (f32) of a signed char reaches fn_800D335C as a single, so the callee
   needs a prototype: an unprototyped float argument is promoted to double
   and the subtract becomes fsub instead of fsubs. */
extern void fn_800D335C(T2 *dst, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f,
                        u32 g, f32 h);
extern s32 fn_800D13CC(T2 *dst, u32 a, void *b, u32 c, f32 f, s32 *status);
extern s32 fn_800D14F0(T2 *src, u32 a);

u32 fn_12_6018(s32 arg0, void *arg1) {
    u8 *obj;
    u8 *sub;
    u8 *el;
    u8 *sp;
    u8 *walk;
    s32 magic;
    s32 mode;
    f32 f1;

    obj = fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x200);
    if (obj != 0) {
    fn_8002010C(obj, 4, 0x79);
    M2C_FIELD(obj, u16 *, 0xC8) = 0x100;
    M2C_FIELD(obj, u32 *, 0xC4) = (u32) fn_801239BC;
    M2C_FIELD(obj, u16 *, 6) = (u16) (M2C_FIELD(obj, u16 *, 6) & 0xFFFFFFFD);
    sub = fn_8003D1D4((s32) &lbl_802B2900, (s32) obj, -1, 0x29C);
    M2C_FIELD(obj, u8 **, 0x1F0) = sub;
    if (sub != 0) {
        fn_8002010C(M2C_FIELD(obj, u8 **, 0x1F0), 0, 0);
        M2C_FIELD(M2C_FIELD(obj, u8 **, 0x1F0), M2C_UNK **, 0x24) =  (int *) (&fn_12_6EB4);
        M2C_FIELD(M2C_FIELD(obj, u8 **, 0x1F0), u8 **, 0x294) = obj;
        M2C_FIELD(M2C_FIELD(obj, u8 **, 0x1F0), u32 *, 0x298) = M2C_FIELD(obj, u32 *, 0);
    } else {
        fn_8003CFD0((s32) &lbl_802B2900, obj);
        return 0;
    }

    M2C_FIELD(obj, u32 *, 0x1F4) = M2C_FIELD(M2C_FIELD(obj, u8 **, 0x1F0), u32 *, 0);

    mode = M2C_FIELD(arg1, u8 *, 0x31) & 0xF;
    switch (mode) {
    case 0:
    default: {
        E36 arr;
        C3 *src;
        E12 *item;
        T2 t3;
        T2 t2;
        T2 t1;
        u16 *q;
        s32 off;
        s32 i;
        s32 j;
        s32 k;
        u32 first;
        s32 status;
        f32 c234;
        f32 c25C;
        f32 c308;
        f32 c258;
        f32 c244;
        f32 c240;

        M2C_FIELD(obj, M2C_UNK **, 0x1D8) =  (int *) (&fn_12_6E34);
        M2C_FIELD(M2C_FIELD(obj, u8 **, 0x1F0), u8 *, 0x290) = 6;
        c234 = lbl_12_rodata_234;
        src = &lbl_12_data_80;
        c25C = lbl_12_rodata_25C;
        c240 = lbl_12_rodata_240;
        c308 = lbl_12_rodata_308;
        c258 = lbl_12_rodata_258;
        c244 = lbl_12_rodata_244;
        magic = 0x16AF;
        k = 0;
        el = (u8 *) (M2C_FIELD(obj, u8 **, 0x1F0) + 0x38);
        do {
            M2C_FIELD(el, f32 *, 0x00) = src->x;
            M2C_FIELD(el, f32 *, 0x04) = src->y;
            M2C_FIELD(el, f32 *, 0x08) = src->z;
            if (src->y < c234) {
                f1 = lbl_12_rodata_2EC;
            } else {
                f1 = lbl_12_rodata_25C;
            }
            M2C_FIELD(el, f32 *, 0x0C) = M2C_FIELD(el, f32 *, 0x00) + c234;
            M2C_FIELD(el, f32 *, 0x10) = M2C_FIELD(el, f32 *, 0x04) + f1;
            M2C_FIELD(el, f32 *, 0x14) = M2C_FIELD(el, f32 *, 0x08) + c25C;
            M2C_FIELD(el, f32 *, 0x18) = M2C_FIELD(el, f32 *, 0x0C);
            M2C_FIELD(el, f32 *, 0x1C) = M2C_FIELD(el, f32 *, 0x10);
            M2C_FIELD(el, f32 *, 0x20) = M2C_FIELD(el, f32 *, 0x20) + c308;
            M2C_FIELD(el, u32 *, 0x24) = (u32) (obj + 0x40);
            k += 1;
            src += 1;
            M2C_FIELD(el, f32 *, 0x30) = c244 * ((f32) fn_80015AFC(3) / c258);
            M2C_FIELD(el, f32 *, 0x34) = lbl_80385B08;
            M2C_FIELD(el, f32 *, 0x38) = c240;
            M2C_FIELD(el, u8 *, 0x40) = 0xC8;
            M2C_FIELD(el, u8 *, 0x41) = 0x7F;
            M2C_FIELD(el, u8 *, 0x42) = 0x2F;
            M2C_FIELD(el, u8 *, 0x43) = 0xFF;
            M2C_FIELD(el, u8 *, 0x44) = 1;
            el += 0x48;
        } while (k < 6);
        M2C_FIELD(M2C_FIELD(obj, u8 **, 0x1F0), u8 *, 0x292) = 1;
        M2C_FIELD(M2C_FIELD(obj, u8 **, 0x1F0), u8 *, 0x291) = 2;
        sub = M2C_FIELD(obj, u8 **, 0x1F0);
        if ((s8) M2C_FIELD(sub, u8 *, 0x291) > 0) {
            j = 0;
            sp = sub;
            while (j < (s8) M2C_FIELD(sub, u8 *, 0x291)) {
                if ((s8) M2C_FIELD(sub, u8 *, 0x292) == 0) {
                    M2C_FIELD(sp, s16 *, 0x278) = (j & 1) ? 0x1000 : -0x1000;
                } else {
                    M2C_FIELD(sp, s16 *, 0x278) = 0;
                }
                M2C_FIELD(sp, s16 *, 0x27A) = -0x8000;
                j += 1;
                M2C_FIELD(sp, s16 *, 0x27C) = 0;
                sp += 6;
            }
            if ((s8) lbl_12_bss_20 == 0) {
                fn_801EF254((u32) &lbl_12_bss_8, (u32) fn_800CA318, 0U, 8U, 3U);
                lbl_12_bss_20 = 1;
            }
            arr = *(E36 *) &lbl_12_rodata_1C8;
            item = &arr.e[(s8) M2C_FIELD(sub, u8 *, 0x292)];
            off = 0;
            walk = sub;
            for (i = 0; i < (s8) M2C_FIELD(sub, u8 *, 0x291); i++) {
                q = (u16 *) (walk + 0x278);
                first = 1;
                while ((status = lbl_12_rodata_1EC,
                        t3 = *(T2 *) item->f0,
                        fn_800D13CC(&t3, item->f4 + off, q,
                                    M2C_FIELD(sub, u32 *, 0x10) + 0x40,
                                    lbl_80385B08, &status) == -1) && first) {
                    fn_800D335C(&t1, item->f0, 0, item->f8, 0, 0, 0, 1, (f32) (s8) item->fA);
                    t2 = *(T2 *) item->f0;
                    if (fn_800D14F0(&t2, 0x2B00) == 0) {
                        fn_800C9B60((void *) item->f0);
                    }
                    first = 0;
                }
                off += 0xC;
                walk += 6;
            }
        }
        break;
    }
    case 1: {
        E36 arr;
        C3 *src;
        E12 *item;
        T2 t3;
        T2 t2;
        T2 t1;
        u16 *q;
        s32 off;
        s32 i;
        s32 j;
        s32 k;
        u32 first;
        s32 status;
        f32 c234;
        f32 c25C;
        f32 c308;
        f32 c258;
        f32 c244;
        f32 c240;

        M2C_FIELD(obj, M2C_UNK **, 0x1D8) =  (int *) (&fn_12_6E34);
        M2C_FIELD(M2C_FIELD(obj, u8 **, 0x1F0), u8 *, 0x290) = 8;
        c234 = lbl_12_rodata_234;
        src = &lbl_12_data_20;
        c25C = lbl_12_rodata_25C;
        c240 = lbl_12_rodata_240;
        c308 = lbl_12_rodata_308;
        c258 = lbl_12_rodata_258;
        c244 = lbl_12_rodata_244;
        magic = 0x5B1;
        k = 0;
        el = (u8 *) (M2C_FIELD(obj, u8 **, 0x1F0) + 0x38);
        do {
            M2C_FIELD(el, f32 *, 0x00) = src->x;
            M2C_FIELD(el, f32 *, 0x04) = src->y;
            M2C_FIELD(el, f32 *, 0x08) = src->z;
            if (src->y < c234) {
                f1 = lbl_12_rodata_2EC;
            } else {
                f1 = lbl_12_rodata_25C;
            }
            M2C_FIELD(el, f32 *, 0x0C) = M2C_FIELD(el, f32 *, 0x00) + c234;
            M2C_FIELD(el, f32 *, 0x10) = M2C_FIELD(el, f32 *, 0x04) + f1;
            M2C_FIELD(el, f32 *, 0x14) = M2C_FIELD(el, f32 *, 0x08) + c25C;
            M2C_FIELD(el, f32 *, 0x18) = M2C_FIELD(el, f32 *, 0x0C);
            M2C_FIELD(el, f32 *, 0x1C) = M2C_FIELD(el, f32 *, 0x10);
            M2C_FIELD(el, f32 *, 0x20) = M2C_FIELD(el, f32 *, 0x20) + c308;
            M2C_FIELD(el, u32 *, 0x24) = (u32) (obj + 0x40);
            k += 1;
            src += 1;
            M2C_FIELD(el, f32 *, 0x30) = c244 * ((f32) fn_80015AFC(3) / c258);
            M2C_FIELD(el, f32 *, 0x34) = lbl_80385B08;
            M2C_FIELD(el, f32 *, 0x38) = c240;
            M2C_FIELD(el, u8 *, 0x40) = 0x5F;
            M2C_FIELD(el, u8 *, 0x41) = 0xFF;
            M2C_FIELD(el, u8 *, 0x42) = 0xFF;
            M2C_FIELD(el, u8 *, 0x43) = 0xFF;
            M2C_FIELD(el, u8 *, 0x44) = 0;
            el += 0x48;
        } while (k < 8);
        M2C_FIELD(M2C_FIELD(obj, u8 **, 0x1F0), u8 *, 0x292) = 0;
        M2C_FIELD(M2C_FIELD(obj, u8 **, 0x1F0), u8 *, 0x291) = 4;
        sub = M2C_FIELD(obj, u8 **, 0x1F0);
        if ((s8) M2C_FIELD(sub, u8 *, 0x291) > 0) {
            j = 0;
            sp = sub;
            while (j < (s8) M2C_FIELD(sub, u8 *, 0x291)) {
                if ((s8) M2C_FIELD(sub, u8 *, 0x292) == 0) {
                    M2C_FIELD(sp, s16 *, 0x278) = (j & 1) ? 0x1000 : -0x1000;
                } else {
                    M2C_FIELD(sp, s16 *, 0x278) = 0;
                }
                M2C_FIELD(sp, s16 *, 0x27A) = -0x8000;
                j += 1;
                M2C_FIELD(sp, s16 *, 0x27C) = 0;
                sp += 6;
            }
            if ((s8) lbl_12_bss_20 == 0) {
                fn_801EF254((u32) &lbl_12_bss_8, (u32) fn_800CA318, 0U, 8U, 3U);
                lbl_12_bss_20 = 1;
            }
            arr = *(E36 *) &lbl_12_rodata_1C8;
            item = &arr.e[(s8) M2C_FIELD(sub, u8 *, 0x292)];
            off = 0;
            walk = sub;
            for (i = 0; i < (s8) M2C_FIELD(sub, u8 *, 0x291); i++) {
                q = (u16 *) (walk + 0x278);
                first = 1;
                while ((status = lbl_12_rodata_1EC,
                        t3 = *(T2 *) item->f0,
                        fn_800D13CC(&t3, item->f4 + off, q,
                                    M2C_FIELD(sub, u32 *, 0x10) + 0x40,
                                    lbl_80385B08, &status) == -1) && first) {
                    fn_800D335C(&t1, item->f0, 0, item->f8, 0, 0, 0, 1, (f32) (s8) item->fA);
                    t2 = *(T2 *) item->f0;
                    if (fn_800D14F0(&t2, 0x2B00) == 0) {
                        fn_800C9B60((void *) item->f0);
                    }
                    first = 0;
                }
                off += 0xC;
                walk += 6;
            }
        }
        break;
    }
    case 2: {
        E36 arr;
        E12 *item;
        T2 t3;
        T2 t2;
        T2 t1;
        u16 *q;
        s32 off;
        s32 i;
        s32 j;
        u32 first;
        s32 status;

        M2C_FIELD(M2C_FIELD(obj, u8 **, 0x1F0), u8 *, 0x292) = 2;
        M2C_FIELD(M2C_FIELD(obj, u8 **, 0x1F0), u8 *, 0x291) = 4;
        sub = M2C_FIELD(obj, u8 **, 0x1F0);
        magic = 0x169F;
        if ((s8) M2C_FIELD(sub, u8 *, 0x291) > 0) {
            j = 0;
            sp = sub;
            while (j < (s8) M2C_FIELD(sub, u8 *, 0x291)) {
                if ((s8) M2C_FIELD(sub, u8 *, 0x292) == 0) {
                    M2C_FIELD(sp, s16 *, 0x278) = (j & 1) ? 0x1000 : -0x1000;
                } else {
                    M2C_FIELD(sp, s16 *, 0x278) = 0;
                }
                M2C_FIELD(sp, s16 *, 0x27A) = -0x8000;
                j += 1;
                M2C_FIELD(sp, s16 *, 0x27C) = 0;
                sp += 6;
            }
            if ((s8) lbl_12_bss_20 == 0) {
                fn_801EF254((u32) &lbl_12_bss_8, (u32) fn_800CA318, 0U, 8U, 3U);
                lbl_12_bss_20 = 1;
            }
            arr = *(E36 *) &lbl_12_rodata_1C8;
            item = &arr.e[(s8) M2C_FIELD(sub, u8 *, 0x292)];
            off = 0;
            walk = sub;
            for (i = 0; i < (s8) M2C_FIELD(sub, u8 *, 0x291); i++) {
                q = (u16 *) (walk + 0x278);
                first = 1;
                while ((status = lbl_12_rodata_1EC,
                        t3 = *(T2 *) item->f0,
                        fn_800D13CC(&t3, item->f4 + off, q,
                                    M2C_FIELD(sub, u32 *, 0x10) + 0x40,
                                    lbl_80385B08, &status) == -1) && first) {
                    fn_800D335C(&t1, item->f0, 0, item->f8, 0, 0, 0, 1, (f32) (s8) item->fA);
                    t2 = *(T2 *) item->f0;
                    if (fn_800D14F0(&t2, 0x2B00) == 0) {
                        fn_800C9B60((void *) item->f0);
                    }
                    first = 0;
                }
                off += 0xC;
                walk += 6;
            }
        }
        break;
    }
    }
    M2C_FIELD(obj, M2C_UNK **, 0x20) =  (int *) (&fn_12_6C1C);
    M2C_FIELD(obj, u32 *, 0x2C) = (u32) fn_80123034;
    M2C_FIELD(obj, M2C_UNK **, 0x28) =  (int *) (&fn_12_6C18);
    if (fn_80123238(obj, arg1) != 0) {
        M2C_FIELD(obj, s32 *, 0xA8) = magic;
        fn_8001F4C0((void *) obj, 0xFFFF);
        M2C_FIELD(obj, s16 *, 0xE4) = 0;
        M2C_FIELD(obj, f32 *, 0x180) = (f32) (lbl_12_rodata_25C * (f32) M2C_FIELD(arg1, u8 *, 0x33));
        M2C_FIELD(obj, f32 *, 0xF0) = (f32) lbl_12_rodata_254;
    } else {
        fn_8003CFD0((u32) &lbl_802B2900, obj);
    }
    }
    return (u32) obj;
}
