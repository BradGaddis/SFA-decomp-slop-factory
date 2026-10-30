typedef unsigned short u16; typedef signed int s32; typedef unsigned int u32;
void fn_8018D5FC(s32 x, u16 *hi, u16 *lo) {
    u32 v = x * 2;
    u32 h = hi[0];
    v = (h << 16) + lo[0] + v;
    hi[0] = v >> 16;
    lo[0] = v;
}
