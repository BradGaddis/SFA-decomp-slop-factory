#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8022C364;
extern const f32 lbl_803882D0;
extern const f32 lbl_803882D4;
extern u32 fn_80091A44(s32, s32, s32, s32, s32, f32, f32);

typedef struct { u8 pad[0x1FA]; s8 a; s8 b; } S;
u32 fn_800809E4(S *arg0, u32 arg1) {
    return fn_80091A44(arg0->a, arg1, 0, (s32) ((s16 *) &lbl_8022C364)[arg0->b], (u32) arg0, lbl_803882D0, lbl_803882D4);
}
