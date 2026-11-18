#include "types.h"

typedef struct {
    u32 unk0;
    s16 unk4;
    s16 unk6;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
} Entry;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 unk0C;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    void *unk28;
    s32 unk2C;
    f32 unk30;
    f32 unk34;
    f32 unk38;
    f32 unk3C;
    u32 unk40;
    u32 unk44;
} Scratch;

extern Entry *lbl_803851D8[];
extern s32 lbl_80385D00;
extern const f32 lbl_80387370;
extern const f32 lbl_80387380;
extern const f32 lbl_803873A8;
extern const f32 lbl_8038741C;
extern const f64 lbl_80387378;
extern f32 lbl_80385CE8;
extern f32 lbl_80385CEC;
extern f32 lbl_80225D50[];

extern f32 fn_8015F068(void *);
extern f32 fn_8015EFD0(void *);
extern void fn_8016F89C(f32 *);

void fn_80038E68(s16 arg0, s16 arg1, s16 arg2, void *arg3, s32 arg4, s32 arg5, s32 arg6, f32 farg0, f32 farg1) {
    Scratch s __attribute__((aligned(16)));
    Entry *e;
    f32 cosA;
    f32 sinA;
    s32 i;

    e = lbl_803851D8[lbl_80385D00] + arg4;
    s.x = (f32) arg0;
    s.z = lbl_803873A8;
    s.y = (f32) arg1;
    s.unk10 = lbl_80387370;
    s.unk14 = lbl_80387370;
    s.unk18 = (f32) e->unk4;
    cosA = (f32) -arg2 * lbl_80385CE8;
    sinA = (f32) -arg2 * lbl_80385CEC;
    s.unk1C = (f32) e->unk6;
    if (arg6 == 0) {
        s.unk20 = e->unk8 * lbl_80385CE8;
        s.unk24 = e->unk8 * lbl_80385CEC;
    } else {
        s.unk20 = e->unk8;
        s.unk24 = e->unk8;
    }
    s.unk28 = NULL;
    s.unk2C = 0;
    s.unk30 = e->unk10;
    s.unk34 = e->unk14;
    s.unk38 = e->unk18;
    s.unk3C = e->unk1C;
    s.unk40 = 0x01020004;
    s.unk44 = e->unk0;
    if (arg5 >= 0) {
        s.unk3C = lbl_80387380;
        s.unk30 = lbl_80225D50[arg5 * 4];
        s.unk34 = lbl_80225D50[arg5 * 4 + 1];
        s.unk38 = lbl_80225D50[arg5 * 4 + 2];
    }
    if (farg1 <= lbl_80387370) {
        farg1 = lbl_80387380;
    }
    s.unk3C = farg1;
    s.unk2C = 0;
    s.unk28 = arg3;
    s.z = s.z - (lbl_8038741C + farg0);
    for (i = 0; i < 4; i++) {
        f32 c;
        f32 d;

        c = fn_8015F068(s.unk28);
        /* add `extern f32 fn_8015EFD0(s32);` at file scope if retail shows a bare `bl` with no conversion */
        d = fn_8015EFD0(s.unk28);
        s.x = (f32) arg0 + d * cosA - c * sinA;
        s.y = (f32) arg1 + c * cosA + d * sinA;
        fn_8016F89C(&s.x);
        s.unk28 = (u8 *) s.unk28 + 0x4000;
    }
}
