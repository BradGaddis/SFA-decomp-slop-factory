typedef unsigned char u8;
typedef unsigned short u16;
typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;
typedef unsigned long long u64;
typedef signed long long s64;
typedef u8 M2C_UNK;
#define M2C_FIELD(base, type, off) (*(type)((u8 *)(base) + (off)))
#ifndef NULL
#define NULL 0
#endif
extern const f32 lbl_803876A8;
extern f32 lbl_80385B08;

u32 fn_800464D8(u32 arg0) {
    u16 temp_r0;
    u16 temp_r0_2;
    u32 temp_r3;

    M2C_FIELD(arg0, s8 *, 0x260) = 0;
    M2C_FIELD(arg0, s8 *, 0x261) = 0;
    fn_800324AC(arg0, 0x2BCU);
    temp_r0 = M2C_FIELD(arg0, u16 *, 0xEA);
    M2C_FIELD(arg0, u16 *, 0x266) = temp_r0;
    M2C_FIELD(arg0, u16 *, 0x264) = temp_r0;
    temp_r0_2 = M2C_FIELD(arg0, u16 *, 0xEC);
    M2C_FIELD(arg0, u16 *, 0x26C) = temp_r0_2;
    M2C_FIELD(arg0, u16 *, 0x26A) = temp_r0_2;
    temp_r3 = fn_800324AC(arg0, 0x4B0U);
    M2C_FIELD(arg0, u16 *, 0x268) = (u16) M2C_FIELD(arg0, u16 *, 0xEA);
    M2C_FIELD(arg0, u16 *, 0x26E) = (u16) M2C_FIELD(arg0, u16 *, 0xEC);
    M2C_FIELD(arg0, f32 *, 0x288) = (f32) lbl_803876A8;
    M2C_FIELD(arg0, f32 *, 0x284) = (f32) lbl_803876A8;
    M2C_FIELD(arg0, f32 *, 0x280) = (f32) lbl_803876A8;
    M2C_FIELD(arg0, f32 *, 0x27C) = (f32) lbl_803876A8;
    M2C_FIELD(arg0, f32 *, 0x278) = (f32) lbl_803876A8;
    M2C_FIELD(arg0, f32 *, 0x274) = (f32) lbl_803876A8;
    M2C_FIELD(arg0, f32 *, 0x270) = (f32) lbl_803876A8;
    return temp_r3;
}

u32 fn_80046568(u32 arg0) {
    u8 *p;
    f32 lim;
    f32 temp_f2;
    f32 temp_f2_2;
    s32 v3;
    u8 v31;
    u8 v30;
    u32 v4;
    u32 b156;

    p = (u8 *)arg0;
    lim = lbl_803876A8;
    temp_f2 = *(f32 *)(p + 0x284);
    if (temp_f2 > lim) {
        *(f32 *)(p + 0x284) = temp_f2 - lbl_80385B08;
        if (*(f32 *)(p + 0x284) < lim) {
            *(f32 *)(p + 0x284) = lim;
        }
    }
    temp_f2_2 = *(f32 *)(p + 0x288);
    if (temp_f2_2 > lim) {
        *(f32 *)(p + 0x288) = temp_f2_2 - lbl_80385B08;
        if (*(f32 *)(p + 0x288) < lim) {
            *(f32 *)(p + 0x288) = lim;
        }
    }
    v31 = *(u8 *)(p + 0x250);
    b156 = *(u8 *)(p + 0x156);
    if (b156 == 0 || *(s16 *)(p + 0x268) <= 0) {
        v31 = 0;
    }
    v3 = *(s16 *)(p + 0xDC);
    v30 = *(u8 *)(p + 0x253);
    if ((s16)v3 < 0) {
        v30 = 0;
    }
    v4 = *(u8 *)(p + 0x24A);
    if (v4 != v31 || (v4 = *(u8 *)(p + 0x24D), v4 != v30)) {
        if (v31 != 0) {
            if (v30 != 0) {
                v3 = fn_800679D4(v3, v4);
                *(u16 *)(p + 0xC8) = *(u16 *)(p + 0xC8) | 0x2000;
            } else {
                v3 = fn_80067A14(v3, v4);
                *(u16 *)(p + 0xC8) = *(u16 *)(p + 0xC8) & 0xFFFFDFFF;
            }
            *(u16 *)(p + 6) = *(u16 *)(p + 6) | 2;
        } else {
            v3 = fn_80067A14(v3, v4);
            *(u16 *)(p + 6) = *(u16 *)(p + 6) & 0xFFFFFFFD;
        }
        *(u8 *)(p + 0x24A) = v31;
        *(u8 *)(p + 0x24D) = v30;
    }
    return v3;
}
