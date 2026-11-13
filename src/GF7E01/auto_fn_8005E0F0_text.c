#include "types.h"

extern const f32 lbl_80387CD0;
extern const f32 lbl_80385B08;
extern const f64 lbl_80387CD8;

extern f32 fn_8003C8C4(f32);
extern f32 fn_8003C890(f32);
extern void fn_8003B898(void *, void *, void *, s32, f32);

s32 fn_8005E0F0(u8 *arg0, f32 dt) {
    f32 sp20[3];
    f32 sp14[3];
    f32 sp08[3];
    u8 *ent;
    f32 a;
    s32 k;
    u8 *src;
    f32 f;

    if (arg0 == NULL) {
        return 0;
    }
    if (*(u32 *) (arg0 + 0) == 0 || *(u32 *) (arg0 + 4) == 0) {
        return 0;
    }
    if (*(s16 *) (arg0 + 8) >= 0) {
        a = fn_8003C8C4(*(f32 *) (arg0 + 0xc));
        ent = *(u8 **) (arg0 + 4) + *(s16 *) (arg0 + 8) * 4;
        src = *(u8 **) (arg0 + 0) + *(u16 *) (ent + 0) * 0xc + (s32) fn_8003C890(*(f32 *) (arg0 + 0xc)) * 0xc;
        sp14[0] = *(f32 *) (src + 0);
        sp14[1] = *(f32 *) (src + 4);
        sp14[2] = *(f32 *) (src + 8);
        sp08[0] = *(f32 *) (src + 0xc);
        sp08[1] = *(f32 *) (src + 0x10);
        sp08[2] = *(f32 *) (src + 0x14);
        fn_8003B898(sp20, sp14, sp08, 0, a);
    } else {
        sp20[0] = *(f32 *) (arg0 + 0x10);
        sp20[1] = *(f32 *) (arg0 + 0x14);
        sp20[2] = *(f32 *) (arg0 + 0x18);
    }
    if (*(f32 *) (arg0 + 0x28) > lbl_80387CD0) {
        sp14[0] = *(f32 *) (arg0 + 0x1c);
        sp14[1] = *(f32 *) (arg0 + 0x20);
        sp14[2] = *(f32 *) (arg0 + 0x24);
        fn_8003B898(sp20, sp20, sp14, 0, *(f32 *) (arg0 + 0x28));
        *(f32 *) (arg0 + 0x28) = *(f32 *) (arg0 + 0x28) - lbl_80385B08 / *(f32 *) (arg0 + 0x2c);
        if (*(f32 *) (arg0 + 0x28) < lbl_80387CD0) {
            *(f32 *) (arg0 + 0x28) = lbl_80387CD0;
        }
    }
    *(f32 *) (arg0 + 0x10) = sp20[0];
    *(f32 *) (arg0 + 0x14) = sp20[1];
    *(f32 *) (arg0 + 0x18) = sp20[2];
    if (*(s16 *) (arg0 + 8) < 0) {
        return 0;
    }
    *(f32 *) (arg0 + 0xc) = *(f32 *) (arg0 + 0xc) + dt;
    f = *(f32 *) (arg0 + 0xc);
    if (f < (f32) (*(u16 *) (ent + 2) - 1)) {
        return 0;
    }
    *(f32 *) (arg0 + 0xc) = fn_8003C8C4(f);
    *(s16 *) (arg0 + 8) = *(s16 *) (arg0 + 0xa);
    return 1;
}


/* ---- main:auto_03_8005E318_text  124 B  matched ---- */
__declspec(section ".data") extern M2C_UNK lbl_80229100;
extern const f32 lbl_80387CD0;

void fn_8005E318(void *arg0, s32 arg1, s32 arg2) {
    s32 var_r0;
    f32 temp_f0;

    if (arg0 != NULL) {
        if ((arg1 >= 0) && (arg1 < 8)) {
            var_r0 = ((s32 *) &lbl_80229100)[arg1];
        } else {
            var_r0 = 0;
        }
        M2C_FIELD(arg0, s32 *, 0) = var_r0;
        M2C_FIELD(arg0, s32 *, 4) = arg2;
        if (arg0 != NULL) {
            M2C_FIELD(arg0, s16 *, 8) = -1;
            temp_f0 = lbl_80387CD0;
            M2C_FIELD(arg0, f32 *, 0xC) = temp_f0;
            M2C_FIELD(arg0, f32 *, 0x28) = temp_f0;
        }
        if (arg0 != NULL) {
            M2C_FIELD(arg0, s16 *, 0xA) = -1;
        }
        temp_f0 = lbl_80387CD0;
        M2C_FIELD(arg0, f32 *, 0x28) = temp_f0;
        M2C_FIELD(arg0, f32 *, 0x10) = temp_f0;
        M2C_FIELD(arg0, f32 *, 0x14) = temp_f0;
        M2C_FIELD(arg0, f32 *, 0x18) = temp_f0;
    }
}

/* ---- main:auto_fn_8005E394_text  156 B  matched ---- */
extern const f32 lbl_80385B08;
extern const f32 lbl_80387CD0;
extern const f32 lbl_80387CE0;
extern void *memcpy(void *, const void *, u32);

void fn_8005E394(u8 *a, s16 v, f32 f) {
    if (a == 0) {
        return;
    }
    if (lbl_80385B08 < f) {
        memcpy(a + 0x1C, a + 0x10, 0xC);
        *(s16 *)(a + 8) = v;
        *(f32 *)(a + 0xC) = lbl_80387CD0;
        *(f32 *)(a + 0x28) = lbl_80387CE0;
        *(f32 *)(a + 0x2C) = f;
        return;
    }
    if (a == 0) {
        return;
    }
    *(s16 *)(a + 8) = v;
    *(f32 *)(a + 0xC) = lbl_80387CD0;
    *(f32 *)(a + 0x28) = lbl_80387CD0;
}

/* ---- main:auto_03_8005E430_text  72 B  matched ---- */
__declspec(section ".data") extern M2C_UNK lbl_80229100;

extern const f32 lbl_80387CD0;

void fn_8005E430(void * arg0, s16 arg1) {
    if (arg0 != NULL) {
        M2C_FIELD(arg0, s16 *, 8) = arg1;
        M2C_FIELD(arg0, f32 *, 0xC) = (f32) lbl_80387CD0;
        M2C_FIELD(arg0, f32 *, 0x28) = (f32) lbl_80387CD0;
    }
}

s32 fn_8005E44C(s32 arg0) {
    if ((arg0 >= 0) && (arg0 < 8)) {
        return ((u32 *)&lbl_80229100)[arg0];
    }
    return 0;
}
