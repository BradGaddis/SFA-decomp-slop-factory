#include "types.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} IVec;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u8 pad_00C[0x24];
    s16 s_030;
    s16 s_032;
    s16 s_034;
    u8 pad_036[0x0C];
    s16 s_042;
    u8 pad_044[0x0C];
} Entry;

typedef struct {
    u8 pad_000[0x80];
    f32 f_080;
    f32 f_084;
    f32 f_088;
    u8 pad_08C[0x04];
    s32 i_090;
    s32 i_094;
    s32 i_098;
    u8 pad_09C[0x48];
    u8 *p_0E4;
    u8 pad_0E8[0x48];
    s32 i_130;
    s32 i_134;
    u8 pad_138[0x08];
    f32 f_140;
    f32 f_144;
    f32 f_148;
    u8 pad_14C[0x04];
    f32 f_150;
    f32 f_154;
    f32 f_158;
    u8 pad_15C[0x04];
    Vec v_160;
    f32 f_16C;
    s32 i_170;
    s32 i_174;
    s32 i_178;
    u8 pad_17C[0x05];
    s8 s_181;
    u8 pad_182[0x2A];
    s32 i_1AC;
    u8 pad_1B0[0x18];
    s32 i_1C8;
    s32 i_1CC;
} Obj;

extern void fn_8015E8A8(Vec *dst, Vec *a, Vec *b);
extern f32 fn_8015ECE4(Vec *v);
extern s32 fn_8015F1BC(void);
extern const Vec lbl_802158B4;
extern const IVec lbl_802158A8;
extern const f32 lbl_80389B70;
extern const f32 lbl_80389B78;
extern const f32 lbl_80389B7C;
extern const f32 lbl_80389B88;
extern const f32 lbl_80389B8C;
extern const f32 lbl_80389B90;
extern const f64 lbl_80389B98;
extern f32 lbl_80385AF8;

void fn_800F675C(Obj *self) {
    u32 tmp[8] __attribute__((aligned(16)));
#define A ((Vec *)tmp)
#define B ((IVec *)(tmp + 4))

    f32 temp_f31;
    f32 var_f0;
    f32 var_f1;
    s32 temp_r0_2;
    s32 temp_r4;
    s32 temp_r6;
    s8 mode;

    temp_f31 = lbl_80389B70;
    *A = lbl_802158B4;
    *B = lbl_802158A8;

    self->i_134 = self->i_134 + 1;
    if (self->i_134 >= self->i_130) {
        self->i_134 = 0;
    }
    self->f_140 = self->f_150;
    self->f_144 = self->f_154;
    self->f_148 = self->f_158;
    self->f_080 = self->f_140;
    self->f_084 = self->f_144;
    self->f_088 = self->f_148;
#define ENTRY (((Entry *)self->p_0E4)[self->i_134])
    self->f_150 = *(f32 *)((u8 *)self->p_0E4 + self->i_134 * 0x50);
    self->f_154 = *(f32 *)(&((u8 *)self->p_0E4)[self->i_134 * 0x50 + 0x04]);
    self->f_158 = *(f32 *)(&((u8 *)self->p_0E4)[self->i_134 * 0x50 + 0x08]);
    self->i_1AC = *(s16 *)(&((u8 *)self->p_0E4)[self->i_134 * 0x50 + 0x42]);
    mode = self->s_181;
    switch (mode) {
    case 0:
    default:
        self->i_170 = *(s16 *)(&((u8 *)self->p_0E4)[self->i_134 * 0x50 + 0x30]);
        self->i_174 = *(s16 *)(&((u8 *)self->p_0E4)[self->i_134 * 0x50 + 0x32]);
        self->i_178 = *(s16 *)(&((u8 *)self->p_0E4)[self->i_134 * 0x50 + 0x34]);
        if (self->i_134 == 0) {
            self->i_090 = B->x;
            self->i_094 = B->y;
            self->i_098 = B->z;
        }
        break;
    case 1:
        temp_r6 = self->i_170 + self->i_090;
        temp_r4 = self->i_174 + self->i_094;
        temp_r0_2 = self->i_178 + self->i_098;
        B->x = temp_r6;
        self->i_090 = temp_r6;
        self->i_094 = temp_r4;
        B->y = temp_r4;
        B->z = temp_r0_2;
        self->i_098 = temp_r0_2;
        break;
    case 2:
        fn_8015E8A8(A, (Vec *)&self->f_150, (Vec *)&self->f_140);
        var_f1 = A->x;
        if (lbl_80389B70 == var_f1) {
            if (A->z < lbl_80389B70) {
                var_f0 = lbl_80389B88;
            } else {
                var_f0 = lbl_80389B70;
            }
        } else if (lbl_80389B70 == A->z) {
            if (var_f1 < lbl_80389B70) {
                var_f0 = lbl_80389B8C;
            } else {
                var_f0 = lbl_80389B90;
            }
        } else {
            var_f0 = (f32)fn_8015F1BC();
        }
        self->i_094 = (s32)var_f0;
        break;
    }

    fn_8015E8A8(&self->v_160, (Vec *)&self->f_150, (Vec *)&self->f_140);
    var_f0 = temp_f31 + fn_8015ECE4(&self->v_160);
    var_f0 = var_f0 / ((lbl_80389B78 * self->f_16C) / lbl_80389B7C / lbl_80385AF8);
    self->i_1C8 = (s32)var_f0;
    if (self->i_1C8 <= 1) {
        self->i_1C8 = 1;
    }
    self->i_1CC = 0;
}
