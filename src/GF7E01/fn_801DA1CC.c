typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

extern u8 lbl_8021A6F4[];
extern u32 lbl_8021A6D0[];
extern u32 fn_801CEB3C(s32 a, s32 b);
u32 fn_801DA1CC(u32 arg0, u32 arg1, u32 arg2)
{
    s32 idx;
    s32 sub;
    u32 (*cb)(u32, u32, u32, u32);
    u32 val;

    idx = *(s32 *)arg0;
    sub = *(s32 *)(arg0 + 4);
    val = lbl_8021A6D0[idx];
    cb = *(u32 (**)(u32, u32, u32, u32))(lbl_8021A6F4 + idx * 8 + sub * 4);
    if (cb == 0) {
        fn_801CEB3C(0, 0xFF000221);
        *(u32 *)arg1 = 0;
        *(u32 *)arg2 = 1;
        return 0;
    }
    return cb(val, arg0, arg1, arg2);
}
