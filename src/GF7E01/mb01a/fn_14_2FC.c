#include "types.h"

extern u8 *fn_8001DB04(u8);
extern void fn_14_1060(void *);
extern void fn_14_3E4(void *);
extern const f32 lbl_14_rodata_A8;

void fn_14_2FC(u8 *self) {
    u8 *p;

    p = fn_8001DB04(*(u8 *)(self + 0xE4));
    if (p != 0) {
        *(u8 **)(self + 0xC4) = p;
        *(u32 *)(self + 0xC8) = *(u32 *)p;
        *(u8 *)(self + 0xE5) = 0;
        *(f32 *)(self + 0xF0) = lbl_14_rodata_A8;
        *(u32 *)(self + 0xF4) = 0;
        *(u8 *)(self + 0xF9) = 0;
        *(f32 *)(self + 0x100) = lbl_14_rodata_A8;
        *(f32 *)(self + 0x104) = lbl_14_rodata_A8;
        *(u16 *)(self + 0x10C) = 0;
        *(u16 *)(self + 0x10A) = 0;
        *(u16 *)(self + 0x108) = 0;
        *(u8 *)(self + 0x10E) = 0;
        *(u8 *)(self + 0x10F) = 0;
        *(u8 *)(self + 0x110) = 0;
        *(u8 *)(self + 0x111) = 0;
        *(u8 *)(self + 0x112) = 0;
        *(u32 *)(self + 0x114) = 0;
        *(f32 *)(self + 0x11C) = lbl_14_rodata_A8;
        *(f32 *)(self + 0x120) = lbl_14_rodata_A8;
        *(u8 *)(self + 0x124) = 0;
        *(u32 *)(self + 0x12C) = 0;
        *(u32 *)(self + 0x128) = 0;
        *(s32 *)(self + 0x138) = -1;
        *(void **)(self + 0x20) = (void *)fn_14_3E4;
        fn_14_1060(self);
        fn_14_3E4(self);
    }
}
