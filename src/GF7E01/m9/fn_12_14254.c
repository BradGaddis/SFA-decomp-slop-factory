#include "types.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

extern Vec lbl_12_rodata_830;
extern const f32 lbl_12_rodata_870[];
extern s32 fn_80015AFC(s32);
extern void fn_12_142EC(u8 *, void *, void *, Vec *, s8, s32, s16, f32);

void fn_12_14254(u8 *arg0, u8 *arg1) {
    Vec v = lbl_12_rodata_830;

    fn_12_142EC(arg0, arg1 + 0x10, arg1 + 0x20, &v,
                (s8) (fn_80015AFC(2) % 2 + 4), 0, *(s16 *) (arg1 + 0x2C),
                lbl_12_rodata_870[0]);
}
