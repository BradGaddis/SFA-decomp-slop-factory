#include "types.h"

typedef struct {
    u8 pad_00[0x04];
    u32 i04;
    u8 pad_08[0x08];
    f32 f10;
    f32 f14;
    u8 pad_18[0x08];
    f32 f20;
    s32 i24;
    s32 i28;
    void *p2c;
    void *p30;
    void *p34;
    u8 elems[9 * 0xC];
    u8 pad_a4[0x18];
    void *rows[9];
} Obj;

extern void fn_800D6DF4();
__declspec(section ".data") extern M2C_UNK lbl_802156B8;
extern const f32 lbl_80389ACC;
extern f32 lbl_80389AE4;
extern void fn_800D2E78(s32 *out, void *arg);
extern void fn_800D335C(u32 *out, void *a1, u32 a2, u32 a3, u32 a4, u32 a5,
                        u32 a6, u32 a7, f32 f);

void fn_800F4DE0(Obj * __restrict o) {
    Obj *self = o;
    u32 sp10;
    s32 buf[2];
    int n, d, s, k, h;

    fn_800D6DF4();
    h = 0;
    self->f10 = lbl_80389ACC;
    k = 0;
    self->f14 = lbl_80389ACC;
    d = 0;
    s = 0;
    self->f20 = lbl_80389ACC;
    self->p2c = &lbl_802156B8;
    self->p30 = (u8 *)&lbl_802156B8 + 0xC;
    self->p34 = (u8 *)&lbl_802156B8 + 0x18;
    for (n = 3; n != 0; n--) {
        *(void **)((u8 *)self + 0xBC + d) = (u8 *)self + 0x38 + s;
        *(void **)((u8 *)self + 0xBC + 4 * (k + 1)) =
            (u8 *)self + 0x38 + 0xC * (h + 1);
        *(void **)((u8 *)self + 0xBC + 4 * (k + 2)) =
            (u8 *)self + 0x38 + 0xC * (h + 2);
        d += 0xC;
        s += 0x18;
        k += 3;
        h += 2;
    }
    fn_800D335C(&sp10, &self->i24, self->i04, 0x251U, 0U, 0U, 0U, 1U, lbl_80389AE4);
    buf[0] = self->i24;
    buf[1] = self->i28;
    fn_800D2E78(buf, (u8 *)self + 0x8C);
}
