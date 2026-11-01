#include "types.h"

typedef struct {
    u8 pad[0x38];
    s32 f38;
    s32 f3c;
} Obj;

extern void fn_800C6924(f32);
extern s32 fn_8001A128(void);
extern M2C_UNK fn_8001A24C(void);
extern M2C_UNK fn_8003CE84(M2C_UNK*, void*);
extern M2C_UNK fn_8003CFD0(M2C_UNK*, void*);
extern s32 fn_800C5564(void);
extern M2C_UNK fn_800C6808(void*, M2C_UNK);
extern M2C_UNK fn_8017BC00(void);
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern M2C_UNK lbl_80385B2C;
extern u8 lbl_80386148;
extern const f32 lbl_80388E88;
extern const f32 lbl_80388E8C;

void fn_800A92F4(Obj* o) {
    f32 d = (f32)(o->f38 - o->f3c);
    f32 n = (f32)o->f38;

    fn_800C6924(d / n);
}

/* extern */

/* extern */

/* extern */

/* extern */

/* extern */

/* extern */

/* extern */

void fn_800A9354(void *arg0) {
    s32 temp_r0;
    s32 temp_r3;

    if (M2C_FIELD(arg0, s16 *, 0x4C) != 0) {
        M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) & 0xFFFE);
        if (((u16) M2C_FIELD(arg0, u16 *, 8) == 0) && (((s8) lbl_80386148 == 0) || (fn_800C5564() != 0))) {
            temp_r3 = fn_8001A128();
            M2C_FIELD(arg0, s32 *, 0x3C) = temp_r3;
            M2C_FIELD(arg0, s32 *, 0x38) = temp_r3;
            M2C_FIELD(arg0, f32 *, 0x44) = (f32) lbl_80388E88;
            M2C_FIELD(arg0, s32 *, 0x40) = 0x1E;
            if (M2C_FIELD(arg0, s16 *, 0x4A) != 0) {
                M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) | 1);
                fn_800C6808(arg0, 1);
            }
            M2C_FIELD(arg0, s16 *, 0x4C) = 0;
        }
    } else {
        M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) | 1);
        fn_8001A24C();
        M2C_FIELD(arg0, s32 *, 0x3C) = fn_8001A128();
        temp_r0 = M2C_FIELD(arg0, s32 *, 0x38);
        if (temp_r0 > 0) {
            M2C_FIELD(arg0, f32 *, 0x44) = (f32) (lbl_80388E8C - ((f32) M2C_FIELD(arg0, s32 *, 0x3C) / (f32) temp_r0));
        } else {
            M2C_FIELD(arg0, f32 *, 0x44) = (f32) lbl_80388E8C;
        }
        if ((s32) M2C_FIELD(arg0, s32 *, 0x3C) <= 0) {
            M2C_FIELD(arg0, s32 *, 0x40) = (s32) (M2C_FIELD(arg0, s32 *, 0x40) - 1);
        }
        if ((s32) M2C_FIELD(arg0, s32 *, 0x40) <= 0) {
            fn_8017BC00();
            fn_8003CE84(&lbl_802B2900, arg0);
            fn_8003CFD0(&lbl_802B2900, arg0);
            M2C_FIELD(&lbl_80385B2C, u8 *, 1) = (u8) (M2C_FIELD(&lbl_80385B2C, u8 *, 1) & 0xFFFFFFFB);
        }
    }
}
