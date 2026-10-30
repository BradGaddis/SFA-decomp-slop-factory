#include "types.h"

__declspec(section ".data") extern const f32 lbl_4_rodata_170;
__declspec(section ".data") extern u8 lbl_4_data_28C[];

extern void fn_800406C8(void *, void *, f32, s32);
extern void fn_8004059C(void *, s32);
extern void fn_8003FFD0(void *);
extern void fn_4_43E4(void);

void fn_4_432C(u8 *self) {
    fn_800406C8(self + 0x17C, lbl_4_data_28C, lbl_4_rodata_170, 0);
    fn_8004059C(self + 0x17C, 1);
    fn_8003FFD0(self + 0x2B8);
    *(u32 *)(self + 0x2F4) = *(u32 *)(self + 0x80);
    *(u32 *)(self + 0x2F8) = *(u32 *)(*(u32 *)(self + 0x80));
    *(f32 *)(self + 0x304) = lbl_4_rodata_170;
    *(f32 *)(self + 0x300) = lbl_4_rodata_170;
    *(f32 *)(self + 0x2FC) = lbl_4_rodata_170;
    *(f32 *)(self + 0x310) = lbl_4_rodata_170;
    *(f32 *)(self + 0x30C) = lbl_4_rodata_170;
    *(f32 *)(self + 0x308) = lbl_4_rodata_170;
    *(u16 *)(self + 0x314) = 0;
    *(s16 *)(self + 0x316) = -1;
    *(u8 *)(self + 0x318) = 1;
    *(u32 *)(self + 0x20) = (u32)fn_4_43E4;
}
