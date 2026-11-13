#include "types.h"

extern M2C_UNK fn_80016560();
extern M2C_UNK fn_8007FE88();
extern M2C_UNK fn_80084DE4();
extern M2C_UNK fn_80013454();
extern M2C_UNK fn_80014E84();
extern M2C_UNK fn_80022BF0();
extern M2C_UNK fn_80077634();
extern M2C_UNK fn_80077328();
extern M2C_UNK fn_80084434();
extern M2C_UNK fn_8003FC38();
extern M2C_UNK fn_8008C92C();
extern M2C_UNK fn_80016388();
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2E54;
__declspec(section ".data") extern M2C_UNK lbl_802BF8E0;
extern s8 lbl_80385EB0;
extern const f32 lbl_803881A8;

typedef struct Obj {
    u8 pad_000[0x06];
    u16 f006;
    u8 pad_008[0x80 - 0x008];
    f32 f080;
    f32 f084;
    f32 f088;
    u8 pad_08C[4];
    s32 f090;
    s32 f094;
    s32 f098;
    u8 pad_09C[0xDE - 0x09C];
    s16 f0DE;
    u8 pad_0E0[0xE7 - 0x0E0];
    u8 f0E7;
    u8 f0E8;
    u8 f0E9;
    u8 pad_0EA[0x104 - 0x0EA];
    u32 f104;
    u8 pad_108[0x13A - 0x108];
    u8 f13A;
    u8 pad_13B[0x13C - 0x13B];
    u8 f13C;
    u8 pad_13D[0x154 - 0x13D];
    s16 f154;
    s16 f156;
    s16 f158;
    u8 pad_15A[0x1FA - 0x15A];
    u8 f1FA;
    u8 pad_1FB[0x1FE - 0x1FB];
    s8 f1FE;
    u8 pad_1FF[0x21A - 0x1FF];
    s16 f21A[17];
    u8 pad_23C[0x2A4 - 0x23C];
    u8 f2A4;
    u8 pad_2A5[0x32C - 0x2A5];
    u32 f32C;
} Obj;

u32 fn_8007871C(Obj *arg0) {
    f32 v24[3];
    u8 buf14[16];
    u8 buf08[12];
    s32 i;
    s32 ctr;
    u32 obj;
    u32 ret;
    u8 c;
    s16 *src;
    s16 *dst;
    s16 v;
    Obj *p;

    p = arg0;
    if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 4)) {
        fn_80016560(3, 0, -0x80);
        fn_8007FE88(p);
        fn_80084DE4(p);
        if (p->f1FE != 0) {
            fn_80013454(v24, (u8 *) p->f32C + 0x78C, &p->f2A4);
            p->f080 = v24[0];
            p->f084 = v24[1];
            p->f088 = v24[2];
            p->f090 = p->f154;
            p->f094 = p->f156;
            p->f098 = p->f158;
            fn_80014E84((u8 *) p + 0x40, &p->f154, 4, v24);
            p->f006 = (u16) (p->f006 | 2);
            if (p->f0DE > 0) {
                u32 t = fn_80022BF0((u8 *) p + 0x13C, p, lbl_803881A8);
                fn_80084434(p, t);
            }
        } else {
            p->f006 = (u16) (p->f006 & ~2);
        }
        obj = p->f104;
        if (obj != 0) {
            fn_80013454(buf08, (u8 *) p->f32C + 0x78C, &p->f2A4);
            if (fn_8003FC38() <= 1) {
                fn_8008C92C(buf08, (u8 *) (obj + 0x68), (u8 *) (obj + 0x50),
                            (u8 *) (obj + 0x40), p, 1, 0);
                fn_8008C92C(buf08, (u8 *) (obj + 0x80), (u8 *) (obj + 0x5C),
                            buf14, p, 1, 1);
            } else {
                fn_8008C92C(buf08, (u8 *) (obj + 0x68), (u8 *) (obj + 0x50),
                            (u8 *) (obj + 0x40), p, 1, -1);
            }
        }
        {
        s8 c2 = p->f1FE;
        if (c2 != 0 && c2 != 0x15 && c2 != 0x17) {
            fn_80077634(p);
        }
        }
        fn_80077328(p);
        p->f13A = M2C_FIELD(&lbl_802A2E54, u8 *, 0x10 + (s8) p->f1FA);
        if ((s8) p->f1FA == 0) {
            dst = (s16 *) &lbl_802BF8E0;
            for (i = 0; i < 0x11; i++) {
                dst[i] = p->f21A[i];
            }
            M2C_FIELD(&lbl_802BF8E0, u8 *, 0x22) = p->f0E7;
            M2C_FIELD(&lbl_802BF8E0, u8 *, 0x23) = p->f0E8;
            M2C_FIELD(&lbl_802BF8E0, u8 *, 0x24) = p->f0E9;
            lbl_80385EB0 = 1;
        }
        ret = (u32) fn_80016388(3, 0);
    }
    return ret;
}

/* ---- auto_fn_80078A00_text (matched) ---- */
M2C_UNK fn_80091020(s16, f32);                      /* extern */
M2C_UNK fn_800D31D8(void *, M2C_UNK, f32);          /* extern */
extern const f32 lbl_80388178;
extern f32 lbl_803881A0;

void fn_80078A00(u8 *arg0) {
    void *temp_r4;

    fn_80091020(M2C_FIELD(arg0, s16 *, 0x134), lbl_80388178);
    fn_80091020(M2C_FIELD(arg0, s16 *, 0x136), lbl_80388178);
    fn_800D31D8(arg0 + 0x12C, 1, lbl_803881A0);
    temp_r4 = M2C_FIELD(arg0, void **, 0x38);
    if ((u32) (M2C_FIELD(temp_r4, s32 *, 0) + 0x10000) != 0xFFFFU) {
        M2C_FIELD(temp_r4, s32 *, 0x104) = 0;
    }
}
