typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern void fn_801803D0(s32, f32, f32, f32);
extern void fn_8_4E5C(u32);
extern void fn_8017B3E8(s32);
extern void fn_80160030(u32);
extern const f32 lbl_7_rodata_2F0;
extern const f32 lbl_7_rodata_2F4;
extern const f32 lbl_7_rodata_2F8;

void fn_7_9258(u8 *self)
{
    fn_801803D0(0x1555, lbl_7_rodata_2F0, lbl_7_rodata_2F4, lbl_7_rodata_2F8);
    if (*(u32 *)(self + 0x3c) != 0) {
        fn_8_4E5C(*(u32 *)(self + 0x3c));
        *(u32 *)(self + 0x3c) = 0;
    }
    fn_8017B3E8(0xfa);
    fn_80160030(*(u32 *)(self + 0x40));
    fn_80160030(*(u32 *)(self + 0x38));
}
