#include "types.h"
extern const f32 lbl_8_rodata_70[];
extern const f64 lbl_8_rodata_78[];
typedef struct Inner { u8 pad[4]; f32 f4; u8 pad8[0xEC]; s32 fF4; } Inner;
typedef struct Self { Inner *p0; u8 pad4[8]; u8 *pC; } Self;
void fn_8_102C(Self *s) {
    Inner *a = s->p0;
    u8 *c = s->pC;
    s32 arg = (s32)((lbl_8_rodata_70[0] * a->f4) / (f32)a->fF4);
    (*(void (**)(u8 *, s32))(*(u8 **)c + 0x58))(c, arg);
}
