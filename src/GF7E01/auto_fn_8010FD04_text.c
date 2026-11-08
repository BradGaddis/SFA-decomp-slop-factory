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
    u8 pad_09C[0x2C];
    u8 *p_0C8;
    u8 pad_0CC[0xC4];
    s32 i_190;
    s32 i_194;
    u8 pad_198[0x08];
    f32 f_1A0;
    f32 f_1A4;
    f32 f_1A8;
    u8 pad_1AC[0x04];
    f32 f_1B0;
    f32 f_1B4;
    f32 f_1B8;
    u8 pad_1BC[0x04];
    Vec v_1C0;
    f32 f_1CC;
    s32 i_1D0;
    s32 i_1D4;
    s32 i_1D8;
    u8 pad_1DC[0x05];
    s8 s_1E1;
    u8 pad_1E2[0x2A];
    s32 i_20C;
    u8 pad_210[0x18];
    s32 i_228;
    s32 i_22C;
} Obj;

extern void fn_8015E8A8(Vec *dst, Vec *a, Vec *b);
extern f32 fn_8015ECE4(Vec *v);
extern s32 fn_8015F1BC(void);
extern const Vec lbl_802159EC;
extern const IVec lbl_802159E0;
extern const f32 lbl_8038A2E0;
extern const f32 lbl_8038A2E8;
extern const f32 lbl_8038A2EC;
extern const f32 lbl_8038A308;
extern const f32 lbl_8038A30C;
extern const f32 lbl_8038A310;
extern const f64 lbl_8038A300;
extern f32 lbl_80385AF8;

void fn_8010FD04(Obj *self) {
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

    temp_f31 = lbl_8038A2E0;
    *A = lbl_802159EC;
    *B = lbl_802159E0;

    self->i_194 = self->i_194 + 1;
    if (self->i_194 >= self->i_190) {
        self->i_194 = 0;
    }
    self->f_1A0 = self->f_1B0;
    self->f_1A4 = self->f_1B4;
    self->f_1A8 = self->f_1B8;
    self->f_080 = self->f_1A0;
    self->f_084 = self->f_1A4;
    self->f_088 = self->f_1A8;
#define ENTRY (((Entry *)self->p_0C8)[self->i_194])
    self->f_1B0 = *(f32 *)((u8 *)self->p_0C8 + self->i_194 * 0x50);
    self->f_1B4 = *(f32 *)(&((u8 *)self->p_0C8)[self->i_194 * 0x50 + 0x04]);
    self->f_1B8 = *(f32 *)(&((u8 *)self->p_0C8)[self->i_194 * 0x50 + 0x08]);
    self->i_20C = *(s16 *)(&((u8 *)self->p_0C8)[self->i_194 * 0x50 + 0x42]);
    mode = self->s_1E1;
    switch (mode) {
    case 0:
    default:
        self->i_1D0 = *(s16 *)(&((u8 *)self->p_0C8)[self->i_194 * 0x50 + 0x30]);
        self->i_1D4 = *(s16 *)(&((u8 *)self->p_0C8)[self->i_194 * 0x50 + 0x32]);
        self->i_1D8 = *(s16 *)(&((u8 *)self->p_0C8)[self->i_194 * 0x50 + 0x34]);
        if (self->i_194 == 0) {
            self->i_090 = B->x;
            self->i_094 = B->y;
            self->i_098 = B->z;
        }
        break;
    case 1:
        temp_r6 = self->i_1D0 + self->i_090;
        temp_r4 = self->i_1D4 + self->i_094;
        temp_r0_2 = self->i_1D8 + self->i_098;
        B->x = temp_r6;
        self->i_090 = temp_r6;
        self->i_094 = temp_r4;
        B->y = temp_r4;
        B->z = temp_r0_2;
        self->i_098 = temp_r0_2;
        break;
    case 2:
        fn_8015E8A8(A, (Vec *)&self->f_1B0, (Vec *)&self->f_1A0);
        var_f1 = A->x;
        if (lbl_8038A2E0 == var_f1) {
            if (A->z < lbl_8038A2E0) {
                var_f0 = lbl_8038A308;
            } else {
                var_f0 = lbl_8038A2E0;
            }
        } else if (lbl_8038A2E0 == A->z) {
            if (var_f1 < lbl_8038A2E0) {
                var_f0 = lbl_8038A30C;
            } else {
                var_f0 = lbl_8038A310;
            }
        } else {
            var_f0 = (f32)fn_8015F1BC();
        }
        self->i_094 = (s32)var_f0;
        break;
    }

    fn_8015E8A8(&self->v_1C0, (Vec *)&self->f_1B0, (Vec *)&self->f_1A0);
    var_f0 = temp_f31 + fn_8015ECE4(&self->v_1C0);
    var_f0 = var_f0 / ((lbl_8038A2E8 * self->f_1CC) / lbl_8038A2EC / lbl_80385AF8);
    self->i_228 = (s32)var_f0;
    if (self->i_228 <= 1) {
        self->i_228 = 1;
    }
    self->i_22C = 0;
}
