typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern u8 *lbl_6_bss_260;
extern const f32 lbl_6_rodata_514;
extern void fn_8_4E04(u32);

void fn_6_D4AC(u8 *self, s32 idx)
{
    *(u8 *)(self + 0x143) = idx;
    *(u32 *)(self + 0x1d4) = (u32)(lbl_6_bss_260 + idx * 0x14 + 0x1d8);
    *(f32 *)(self + 0x5c) = lbl_6_rodata_514;
    fn_8_4E04(*(u32 *)(*(u32 *)(self + 0x1d4)));
    *(u32 *)(self + 0x88) = 2;
}
