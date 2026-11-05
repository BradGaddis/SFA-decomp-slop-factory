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

typedef struct Obj {
    u8 pad[0x920];
    s32 unk920;
    u8 pad924[0xFD0 - 0x924];
    s32 unkFD0;
    u8 padFD4[0xFF4 - 0xFD4];
    s32 unkFF4;
    u8 padFF8[0x1004 - 0xFF8];
    s32 unk1004;
    s32 unk1008;
} Obj;

extern u32 lbl_8021A6D0[];
extern s32 fn_801CEA44(Obj* o);
extern u32 fn_801CEB3C(s32 a, s32 b);
extern u8 lbl_8036C3E8[];
extern s32 fn_801DF5FC();
extern void fn_801CEA24();
extern void fn_801CEA04();

u32 fn_801D9CFC(Obj* o, u32* out)
{
    s32 idx;

    *out = -1;
    if (fn_801CEA44(o) != 0) {
        return fn_801CEB3C(0, -0xFFFEE5);
    }
    idx = o->unk920;
    if (idx == 0) {
        return 0;
    }
    *out = lbl_8021A6D0[idx];
    return 0;
}

void fn_801D9D84(Obj *p, s32 *__restrict a, s32 *__restrict b) {
    s32 i = p->unk920;
    if (i == 0) { *a = 0; *b = 0x7512; return; }
    *a = 1000; *b = lbl_8021A6D0[i];
}

void fn_801D9DC4(Obj *o, s32 arg1) {
    s32 v;
    s32 idx;
    s32 r;
    u8 c1[4];
    u8 c2[4];

    switch (arg1) {
    case 1:
        break;
    case 2:
        if (o->unk920 == 0) {
            v = 0;
            idx = 0x7512;
        } else {
            v = 1000;
            idx = lbl_8021A6D0[o->unk920];
        }
        r = fn_801DF5FC(*(u32 *)((u8 *)lbl_8036C3E8 + 0x1B8), v, idx);
        fn_801CEA24(c1);
        o->unkFD0 += r;
        o->unkFF4 += r;
        fn_801CEA04(c1);
        r = fn_801DF5FC(o->unk1008, v, idx);
        fn_801CEA24(c2);
        o->unk1004 += r;
        fn_801CEA04(c2);
        break;
    }
}
