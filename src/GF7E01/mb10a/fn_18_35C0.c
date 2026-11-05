#include "types.h"

extern const f32 lbl_18_rodata_128;
extern const f32 lbl_18_rodata_12C;
extern const f32 lbl_18_rodata_7C;
extern const f32 lbl_18_rodata_90;
extern void fn_8001FDE0(void *);
extern void fn_8003C754(void *, void *);
extern void fn_800D335C(void *, u32, u32, u32, void *, void *, u32, u32, f32);

void fn_18_35C0(u8 *self) {
    u8 o4[0x0C];
    u8 o3[0x0C];
    u8 o2[0x08];
    u8 o1[0x08];

    fn_8001FDE0(self);
    *(s32 *)(*(u8 **)(self + 0x100) + 0x124) = *(s16 *)(self + 0xDE);
    if (*(s16 *)(self + 0xDE) <= 0) {
        *(s32 *)(o4 + 0) = (s32)(lbl_18_rodata_90 * *(f32 *)(*(u8 **)(self + 0x104) + 0x100));
        *(s32 *)(o4 + 4) = 0;
        *(f32 *)(o4 + 8) = lbl_18_rodata_128;
        fn_8003C754(o3, o4);
        *(f32 *)(o3 + 4) = lbl_18_rodata_12C;
        *(s16 *)(o2 + 0) = 0;
        *(s16 *)(o2 + 2) = *(s32 *)(o4 + 0);
        *(s16 *)(o2 + 4) = 0;
        fn_800D335C(o1, 0, 0, 0x26B, o3, o2, 0, 1, lbl_18_rodata_7C);
        *(s32 *)(self + 0x20) = 0;
    }
}
