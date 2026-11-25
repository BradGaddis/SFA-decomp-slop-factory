#include "types.h"

typedef struct Unk90470 {
    u8 pad0[0x24];
    s16 unk24;
    s8 unk26;
    s8 unk27;
    s8 unk28;
    s8 unk29;
    u8 pad2A[2];
    s16 unk2C;
    s16 unk2E;
    u8 pad30[2];
    s16 unk32;
    s16 unk34;
    u8 pad36[2];
    f32 unk38;
    f32 unk3C;
    f32 unk40;
    u32 unk44;
    f32 unk48;
    f32 unk4C;
    f32 unk50;
    f32 unk54;
    f32 unk58;
    f32 unk5C;
    f32 unk60;
    f32 unk64;
} Unk90470;

extern u8 lbl_80223560[];
extern u8 lbl_802A2B60[];
extern u8 lbl_802C07B0[];
extern u8 *lbl_80385190;
extern f32 lbl_80385F24;
extern f32 lbl_803885C8;
extern f32 lbl_803885E8;
extern f32 lbl_803885EC;
extern f32 lbl_803885F0;
extern f32 lbl_803885F4;
extern f32 lbl_803885F8;
extern f32 lbl_803885FC;
extern f32 lbl_80388600;
extern f32 lbl_80388604;

extern void fn_80013454(f32 *, void *, void *);
extern s32 fn_8003FC38(void);
extern s32 fn_8015F1BC(f32, f32);
extern s32 fn_8018A740(void);
extern void fn_8018A7C0(u32, u32, s32, u32, void *, f32);
extern s32 fn_8018AF44(void *);
extern void fn_8018B01C(void *);
extern void fn_8018AFDC(u32, u32, s32, s32, s32, void *, f32);
extern void fn_8018AB98(s32, void *);
extern void fn_8018A940(void *);
extern void fn_8018AD34(u32, void *);
extern s32 fn_8018AAB4(void *, f32);

void fn_80090470(void *arg0) {
    f32 sp8[3];
    f32 f31;
    Unk90470 *p;
    Unk90470 *end;
    s32 ret;

    if (*(s16 *)((u8 *)arg0 + 0x38) == 0) {
        f32 zero = lbl_803885E8;
        f32 *q = (f32 *)lbl_802C07B0;
        s32 count = 16;
        do {
            q[0x58 / 4] = zero;
            q[0x5C / 4] = zero;
            q[0x60 / 4] = zero;
            q[0x64 / 4] = zero;
            q[0xCC / 4] = zero;
            q[0xD0 / 4] = zero;
            q[0xD4 / 4] = zero;
            q[0xD8 / 4] = zero;
            q[0x140 / 4] = zero;
            q[0x144 / 4] = zero;
            q[0x148 / 4] = zero;
            q[0x14C / 4] = zero;
            q[0x1B4 / 4] = zero;
            q[0x1B8 / 4] = zero;
            q[0x1BC / 4] = zero;
            q[0x1C0 / 4] = zero;
            q[0x228 / 4] = zero;
            q[0x22C / 4] = zero;
            q[0x230 / 4] = zero;
            q[0x234 / 4] = zero;
            q[0x29C / 4] = zero;
            q[0x2A0 / 4] = zero;
            q[0x2A4 / 4] = zero;
            q[0x2A8 / 4] = zero;
            q[0x310 / 4] = zero;
            q[0x314 / 4] = zero;
            q[0x318 / 4] = zero;
            q[0x31C / 4] = zero;
            q[0x384 / 4] = zero;
            q[0x388 / 4] = zero;
            q[0x38C / 4] = zero;
            q[0x390 / 4] = zero;
            q = (f32 *)((u8 *)q + 0x3A0);
        } while (--count != 0);
    }

    {
        u8 *a2 = lbl_802A2B60;
        u8 *idxp = lbl_80223560 + ((u32)a2[0x13C] * 0x14);
        if (idxp[5] == 1) {
            f31 = lbl_803885EC;
        } else if (a2[0x13E] == 5) {
            f31 = lbl_803885F0;
        } else if (a2[0x13E] == 7) {
            f31 = lbl_803885F4;
        } else {
            f31 = lbl_803885F8;
        }
    }

    p = (Unk90470 *)lbl_802C07B0;
    end = (Unk90470 *)((u8 *)p + 0x80 * 0x74);
    for (; p < end; p = (Unk90470 *)((u8 *)p + 0x74)) {
        if (p->unk24 == 1 || p->unk27 != 0) {
            s8 t = p->unk26;
            if (t >= 1) {
                if (t == 2) {
                    sp8[0] = p->unk38;
                    sp8[1] = p->unk3C;
                    sp8[2] = p->unk40;
                } else if (p->unk29 != 0) {
                    fn_80013454(sp8, (void *)((u8 *)lbl_80385190 + 0x5C), (void *)0);
                } else {
                    fn_80013454(sp8, (void *)((u8 *)lbl_80385190 + 0x5C), (void *)((u8 *)p + 0x38));
                }
                {
                    f32 x = sp8[0];
                    f32 y = sp8[1];
                    f32 z = sp8[2];
                    f32 f8 = p->unk54;
                    f32 f2 = lbl_803885C8;
                    f32 f3 = p->unk4C;
                    f32 d = z * z + (x * x + y * y);
                    f32 f1 = f3 / (f2 + f8 * (d * f31 * f8));
                    p->unk58 = p->unk58 + f1;
                    p->unk5C = p->unk5C + x * f1;
                    p->unk60 = p->unk60 + y * f1;
                    p->unk64 = p->unk64 + z * f1;
                }
            }
        }
    }

    *(s16 *)((u8 *)arg0 + 0x38) = *(s16 *)((u8 *)arg0 + 0x38) + 1;
    ret = (u32)fn_8003FC38();
    if ((s32)ret < 1) {
        ret = 1;
    }
    if (*(s16 *)((u8 *)arg0 + 0x38) < (s32)ret) {
        return;
    }

    p = (Unk90470 *)lbl_802C07B0;
    end = (Unk90470 *)((u8 *)p + 0x80 * 0x74);
    for (; p < end; p = (Unk90470 *)((u8 *)p + 0x74)) {
        s16 s24 = p->unk24;
        if (s24 == 1) {
            f32 v58 = p->unk58;
            f32 zero = lbl_803885E8;
            f32 one;
            f32 local31;
            s32 s29;
            if (v58 < zero) {
                v58 = zero;
            } else {
                one = lbl_803885C8;
                if (v58 > one) {
                    v58 = one;
                }
            }
            p->unk50 = v58;
            if (p->unk29 != 0) {
                local31 = v58 * lbl_803885C8;
            } else {
                local31 = v58 * lbl_80385F24;
            }
            if (local31 > lbl_803885FC) {
                s29 = (s32)fn_8015F1BC(p->unk5C, -p->unk64) >> 8;
                p->unk34 = (s16)s29;
                if (p->unk48 <= lbl_803885E8) {
                    s32 a740 = fn_8018A740();
                    s32 cond = !(s16)a740;
                    s32 r5 = ((s16)s29) & -cond;
                    fn_8018A7C0((u32)(u16)p->unk2C, (u32)(u16)p->unk2E, (s32)(s16)r5, (u32)p->unk32, (void *)p, local31);
                    if (fn_8018AF44((void *)p) == 0) {
                        fn_8018B01C((void *)p);
                    }
                } else {
                    s32 a740b = fn_8018A740();
                    s32 cond2 = !(s16)a740b;
                    s32 r5b = ((s16)s29) & -cond2;
                    f32 f0 = (lbl_80388600 * p->unk48) / lbl_80388604;
                    s32 r7 = (s32)f0;
                    fn_8018AFDC((u32)(u16)p->unk2C, (u32)(u16)p->unk2E, (s32)(s16)r5b, (u32)p->unk32, r7, (void *)p, local31);
                }
                if (fn_8018AF44((void *)p) == 0) {
                    p->unk24 = 2;
                } else if (p->unk28 == 0) {
                    p->unk24 = 0;
                }
            } else if (p->unk28 == 0) {
                p->unk24 = 0;
            }
        } else if (s24 == 2) {
            if (p->unk27 != 0) {
                f32 f31b = p->unk58;
                f32 zero2 = lbl_803885E8;
                s32 s29b;
                if (f31b < zero2) {
                    f31b = zero2;
                } else {
                    f32 one2 = lbl_803885C8;
                    if (f31b > one2) {
                        f31b = one2;
                    }
                }
                if (p->unk28 == 0 || f31b > lbl_803885F0) {
                    s29b = (s32)fn_8015F1BC(p->unk5C, -p->unk64) >> 8;
                    p->unk34 = (s16)s29b;
                    p->unk50 = f31b;
                    {
                        s32 a740c = fn_8018A740();
                        s32 cond3 = !(s16)a740c;
                        s32 val = ((s16)s29b) & -cond3;
                        fn_8018AB98((s32)(s16)val, (void *)p);
                    }
                } else {
                    fn_8018A940((void *)p);
                    p->unk24 = 1;
                }
            }
        }
        if (p->unk24 == 2) {
            fn_8018AD34((u32)p->unk32, (void *)p);
        }
    }

    p = (Unk90470 *)lbl_802C07B0;
    end = (Unk90470 *)((u8 *)p + 0x80 * 0x74);
    for (; p < end; p = (Unk90470 *)((u8 *)p + 0x74)) {
        if (p->unk24 == 2) {
            f32 f1v;
            if (p->unk29 != 0) {
                f1v = p->unk50 * lbl_803885C8;
            } else {
                f1v = p->unk50 * lbl_80385F24;
            }
            fn_8018AAB4((void *)p, f1v);
        }
    }

}