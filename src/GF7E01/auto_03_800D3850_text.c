typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef unsigned long long u64;
typedef signed long long s64;
typedef float f32;
typedef double f64;
#define NULL 0

s32 fn_800D3850(void) {
    return 0;
}

s32 fn_800D3858(void) {
    return 0;
}

typedef struct {
    u8 _pad00[0x8];
    u8 unk8;
    u8 unk9;
    u8 unkA;
    u8 unkB;
} _fn_800D3860_arg0;
typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} _fn_800D3860_arg1;

void fn_800D3860(_fn_800D3860_arg0 *arg0, _fn_800D3860_arg1 *arg1) {
    s8 t0, t1;
    t0 = arg1->unk0;
    t1 = arg1->unk1;
    arg0->unk8 = t0;
    t0 = arg1->unk2;
    arg0->unk9 = t1;
    t1 = arg1->unk3;
    arg0->unkA = t0;
    arg0->unkB = t1;
}

void fn_800D3884(void) {

}

void fn_800D3888(void) {

}

void fn_800D388C(void) {

}

void fn_800D3890(void) {

}

void fn_800D3894(void) {

}

typedef struct {
    u8 _pad00[0x50];
    f32 unk50;
    u8 _pad54[0x1AB - 0x54];
    u8 unk1AB;
    u8 _pad1AC[0x1B8 - 0x1AC];
    f32 unk1B8;
    u8 _pad1BC[0x1C0 - 0x1BC];
    f32 unk1C0;
} _fn_800D3898_arg0;

s32 fn_800D3898(_fn_800D3898_arg0 *arg0) {
    u8 temp_r4;

    temp_r4 = arg0->unk1AB;
    if ((temp_r4 & 2) && (arg0->unk50 >= arg0->unk1B8)) {
        goto hit;
    }
    if ((temp_r4 & 0x20) && (arg0->unk50 >= arg0->unk1C0)) {
        goto hit;
    }
    goto miss;
hit:
    return 1;
miss:
    return 0;
}

typedef struct {
    u8 _pad00[0x44];
    u16 unk44;
    u8 _pad46[0x50 - 0x46];
    f32 unk50;
    u8 _pad54[0x1AB - 0x54];
    u8 unk1AB;
    u8 _pad1AC[0x1B4 - 0x1AC];
    f32 unk1B4;
    u8 _pad1B8[0x1BC - 0x1B8];
    f32 unk1BC;
} _fn_800D38E4_arg0;

s32 fn_800D38E4(_fn_800D38E4_arg0 *arg0) {
    u8 temp_r4;

    if (!(arg0->unk44 & 0x100)) {
        return 0;
    }
    {
        temp_r4 = arg0->unk1AB;
        if ((temp_r4 & 2) && (arg0->unk50 >= arg0->unk1B4)) {
            goto hit;
        }
        if ((temp_r4 & 0x20) && (arg0->unk50 >= arg0->unk1BC)) {
            goto hit;
        }
    }
    goto miss;
hit:
    return 1;
miss:
    return 0;
}
