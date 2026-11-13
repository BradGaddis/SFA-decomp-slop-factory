#include "types.h"

typedef struct { u8 pad[0xC4]; f32 fC4; u8 pad2[0x10]; } S;
extern const f32 lbl_14_rodata_A8;
extern const f32 lbl_14_rodata_B8;
extern const f32 lbl_14_rodata_E8;
extern const f32 lbl_14_rodata_1B4;
extern f32 lbl_80385B08;
u32 fn_8003BF68(u32,u32,u32,f32);
#define MAX(a,b) ((a)>(b)?(a):(b))
#define MIN(a,b) ((a)>(b)?(b):(a))
void fn_14_3670(S *self) {
    u8 *p = *(u8 **)(*(u8 **)((u8*)self + 0x10) + 0x10);
    if ((*(s16 *)(p + 0xC4) == 4 || *(s16 *)(p + 0xC4) == 5) && *(f32 *)(p + 0xCC) < lbl_14_rodata_1B4)
        self->fC4 = self->fC4 + lbl_80385B08 / lbl_14_rodata_E8;
    else
        self->fC4 = self->fC4 - lbl_80385B08 / lbl_14_rodata_E8;
    self->fC4 = MIN(MAX(lbl_14_rodata_A8, self->fC4), lbl_14_rodata_B8);
    *(s32 *)((u8*)self + 0x90) = fn_8003BF68(0x31C7, 0xE38, 0, self->fC4);
}
