typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

extern f32 lbl_80387E48;
extern u32 fn_80160E14(u32, u32, void *, f32);
extern void fn_80013454(void *, void *, u32);
extern f32 fn_80070C78(void *, f32, f32);

f32 fn_80070908(u32 a0, u32 a1, f32 v)
{
    u8 src[0x10] __attribute__((aligned(16)));
    u8 dst[0x10] __attribute__((aligned(16)));
    if (fn_80160E14(a0, (u32)-1, src, v) != 0) {
        fn_80013454(dst, src, a1);
        return fn_80070C78(dst, *(f32 *)(src + 0xc), v);
    }
    return lbl_80387E48;
}
