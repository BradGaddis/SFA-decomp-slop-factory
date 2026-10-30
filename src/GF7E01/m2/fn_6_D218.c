typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

extern s32 fn_8009F818(s32, s32);
extern void fn_800A9104(u8, s32);
extern void fn_800A8D5C(s32);
extern u8 lbl_802A2D0C[];

void fn_6_D218(u8 *self)
{
    s32 v = fn_8009F818(fn_8009F818(*(s32 *)(self + 0x48), 0), 3);
    *(s32 *)(self + 0x4c) = v;
    if ((u32)v > 1) {
        fn_800A9104(lbl_802A2D0C[6], 0);
        fn_800A8D5C(0);
    }
}
