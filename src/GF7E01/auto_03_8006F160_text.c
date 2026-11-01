typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef signed short s16;
typedef float f32;

extern u32 lbl_80385DD0;
extern s32 lbl_80385DCC;
extern const f32 lbl_80387F8C;
extern const f32 lbl_80387F88;
extern const f32 lbl_80387F94;
extern const f32 lbl_80387F90;
extern const f32 lbl_80387F98;
extern const f32 lbl_80387F9C;
extern const f32 lbl_80387FA0;
extern const f32 lbl_80387E74;

s32 fn_8006F160(s32 idx)
{
    u32 p = lbl_80385DD0;
    if (!p) {
        return -1;
    }
    if (idx < 0 || idx >= *(s16 *)(p + 0x28)) {
        return -1;
    }
    return *(s16 *)(*(u32 *)(p + 8) + idx * 0x30 + 0x12) - 1;
}

s32 fn_8006F1A8(f32 *a)
{
    if (lbl_80385DCC) {
        return 0;
    }
    {
        f32 h1;
        f32 l1;
        if (a[0] < (l1 = lbl_80387F88) || a[0] > (h1 = lbl_80387F8C) || a[2] < l1 || a[2] > h1) {
            return 1;
        }
        if (a[1] < lbl_80387E74) {
            f32 h2;
            f32 l2;
            if (a[0] < (l2 = lbl_80387F90) || a[0] > (h2 = lbl_80387F94) || a[2] < l2 || a[2] > h2) {
                return 1;
            }
            if (a[0] < lbl_80387F98 && a[2] < lbl_80387F9C) {
                return 1;
            }
            if (a[0] > lbl_80387FA0) {
                if (a[2] > lbl_80387FA0) {
                    return 1;
                }
            }
            return 0;
        }
    }
    return 0;
}
