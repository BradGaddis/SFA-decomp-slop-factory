typedef unsigned int u32;
typedef unsigned char u8;
typedef signed int s32;
typedef signed short s16;
typedef float f32;
typedef double f64;


extern "C" {
extern void fn_80014854(void *dst);
extern s32 fn_80068ABC(void *p, s32 f, f32 a, f32 b);
extern f32 fn_80068C7C(void *p, s32 f, f32 a, f32 b);
extern void fn_800139B8(void *dst, void *src, s32 mode, void *data);
extern void fn_80013454(void *dst, void *src, void *mtx);
extern void fn_8008ABF4(void *p, f32 a, f32 b, f32 c, f32 d);
extern void fn_800958A8(s32 i, void *m, f32 a, f32 b);
extern void fn_8008ABB4(void);

extern void *lbl_80385DD0;
extern f32 lbl_80385DD4;
extern u8 *lbl_80385E3C;
extern const f32 lbl_80387DE8;
extern const f32 lbl_80387DEC;
extern const f32 lbl_80387E08;
extern const f32 lbl_80387E14;
extern const f32 lbl_80387E18;
extern const f32 lbl_80387E40;
extern const f32 lbl_80387F00;
extern const f64 lbl_80387F08;
extern u8 lbl_8022F2F8[];

void fn_8006E2A8(s32 arg0, s32 arg1, s32 arg2) {
    f32 v8[3];
    f32 mtx[12];
    u8 *ent;
    u8 *table;
    u32 a, b;
    u32 t;
    s32 total, off20, off19, i, n, did;
    f32 f31, f30, f3, f1, ret;

    if (lbl_80385DD0 == 0) {
        return;
    }
    ent = (u8 *)(*(u32 *)((u8 *)lbl_80385DD0 + 8)) + arg0 * 0x30;
    a = *(u32 *)(ent + 0x14);
    b = *(u32 *)(ent + 0x18);
    if (a == 0) {
        return;
    }
    table = lbl_8022F2F8 + arg1 * 0xD4;
    total = 0;
    off20 = 0;
    off19 = 0;
    fn_80014854(mtx);
    while (total < *(s16 *)(ent + 0x12)) {
        t = *(u32 *)(ent + 0x20);
        if (t != 0) {
            n = *(s16 *)((u8 *)t + off19);
        } else {
            n = *(s16 *)(ent + 0x12);
        }
        t = *(u32 *)(ent + 0x1C);
        if (t != 0) {
            if (fn_80068ABC((u8 *)t + off20, 0, *(f32 *)(ent + 0x24),
                            *(f32 *)(table + 0xD0)) != 0) {
                goto cont;
            }
            a += n * 0xC;
            if (b != 0) {
                b += n * 6;
            }
            total += n;
            off20 += 0x10;
            off19 += 2;
            continue;
        }
    cont:
        f31 = lbl_80387DEC;
        for (i = 0; i < n; i++) {
            if (b != 0) {
                fn_800139B8(mtx, (void *)b, 2, (void *)a);
            } else {
                mtx[9] = *(f32 *)(a + 0);
                mtx[10] = *(f32 *)(a + 4);
                mtx[11] = *(f32 *)(a + 8);
            }
            v8[0] = f31;
            v8[1] = *(f32 *)(table + 0xCC);
            v8[2] = f31;
            fn_80013454(v8, v8, mtx);
            ret = fn_80068C7C(v8, 0, *(f32 *)(table + 0xD0),
                              lbl_80385DD4 * *(f32 *)(ent + 0x24));
            if (!(ret >= f31)) {
                goto next;
            }
            if (*(f32 *)(ent + 0x24) > f31) {
                if (ret < f31) {
                    f3 = f31;
                } else {
                    f3 = lbl_80387DE8;
                    if (ret >= lbl_80387DE8) {
                        f3 = f31;
                    } else if (ret >= lbl_80387E14) {
                        f3 = lbl_80387E18 * (lbl_80387DE8 - ret);
                    }
                }
                f30 = f3;
                f1 = lbl_80387E08 * ret;
                if (f1 < lbl_80387DEC || f1 >= lbl_80387DE8) {
                    goto after;
                }
                goto after;
            } else {
                f30 = lbl_80387DE8;
            }
        after:
            did = 0;
            if (lbl_80385E3C != 0) {
                t = lbl_80385E3C[total];
                did = 1;
                if (t > 0x80) {
                    fn_8008ABF4(&mtx[9], lbl_80387DE8, lbl_80387DE8,
                                lbl_80387DE8, lbl_80387F00);
                } else {
                    f30 *= (f32)t * lbl_80387E40;
                }
            }
            fn_800958A8(arg1 + total - (total / arg2) * arg2, mtx, f30, f30);
            if (did != 0) {
                fn_8008ABB4();
            }
        next:
            a += 0xC;
            if (b != 0) {
                b += 6;
            }
            total += 1;
        }
        off20 += 0x10;
        off19 += 2;
    }
}
}
