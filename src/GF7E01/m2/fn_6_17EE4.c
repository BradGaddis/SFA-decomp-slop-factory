typedef unsigned char u8;
typedef signed int s32;

extern void fn_8001A598();
extern u8 lbl_6_bss_438;

s32 fn_6_17EE4(s32 a)
{
    u8 buf[0x48];
    fn_8001A598(a, buf);
    lbl_6_bss_438 = 1;
    return 0;
}
