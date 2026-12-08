#include "types.h"

extern s32 fn_801D946C();
extern s32 fn_801CDC9C();
extern s32 fn_801DF5FC();
extern void fn_801DA1CC();
extern void fn_801CDE00();
extern void fn_801DAD58();
extern void fn_801CCAD8();
extern s32 fn_801B48A8();
__declspec(section ".data") extern u8 lbl_8021A328[];
__declspec(section ".data") extern s32 lbl_8021A4D0[];

typedef struct {
    s32 a;
    s32 b;
} Pair;

typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 f;
    s32 g;
    s16 h;
} Unk;

u32 fn_801D4078(u32 arg0, u32 arg1) {
    Unk s;
    Pair sp18;
    Pair sp10;
    Pair sp8;
    s32 t3;
    s32 t0;
    s32 t5;
    s32 t5b;
    s32 t26;
    s32 t7;
    s32 t8;
    s32 t8b;
    s32 t9;
    s32 dd;
    s16 par;
    u32 t10;
    u32 t12;
    s32 var_r3;
    s32 var_r4;
    s32 var_r7;
    s32* p;
    u8* q;
    u32* temp_r31;

    temp_r31 = *(u32**)(arg0 + 0x1FB8);
    if (fn_801D946C(arg0, 6) == 0) {
        p = (s32*)(arg0 + 0xD90);
        q = (u8*)(arg0 + 0xD64);
        if (p[0] == 0) {
            var_r4 = 0;
        } else {
            t3 = p[1];
            t10 = *(s16*)((u8*)p + 0x20) + *(s16*)((u8*)p + 0x22);
            t12 = t10 >> 0x1FU;
            t0 = lbl_8021A4D0[t3];
            t7 = p[6] + p[7] + 1;
            t5 = (s32)(t12 + t10) >> 1;
            t26 = (t7 + t5) / t0;
            t8 = p[5];
            t9 = p[4];
            t8b = t8 + t26;
            t5b = t8b / 60;
            t8b = t8b % 60;
            t9 = t9 + t5b;
            dd = t9 % 60;
            t5b = t9 / 60;
            var_r7 = (t7 + t5) % t0;
            if (p[2] != 0) {
                if (t8b == 0) {
                    if ((dd % 10) != 0) {
                        if (var_r7 != 0) {
                            if (var_r7 == 1) {
                                goto block_8;
                            }
                        } else {
block_8:
                            var_r7 = 2;
                        }
                    }
                }
            }
            s.a = t3;
            s.b = p[2];
            s.c = p[3] + t5b;
            s.d = dd;
            s.e = t8b;
            s.f = var_r7;
            s.h = (s16)(((t10 & 1) ^ t12) - t12);
            s.g = 0;
            fn_801DA1CC(&s, &sp10, &sp10.b);
            var_r4 = sp10.a - *(s32*)(q + 0x24);
        }
        goto block_18;
    }
    if (*(u32*)(*(u32*)arg0 + 0xC) != (u32)lbl_8021A328) {
        sp8.a = 0;
        sp8.b = 0xAC44;
        goto block_14;
    }
    if (fn_801CDC9C(arg0, &sp8, &sp8.b) == 0) {
        var_r4 = -1;
    } else {
block_14:
        *(s32*)(arg0 + 0xF18) = *(s32*)(arg0 + 0xF18) + sp8.a;
        var_r4 = fn_801DF5FC(*(s32*)(arg0 + 0xF18), *(s32*)(arg0 + 0xD8C), sp8.b) - *(s32*)(arg0 + 0xE8C);
        if (var_r4 < 0) {
            var_r4 = 0;
        }
    }
    if (var_r4 < 0) {
        var_r3 = -1;
    } else {
block_18:
        if (var_r4 > 0) {
            fn_801CDE00(arg0, var_r4);
            *(s32*)((u8*)temp_r31 + 0x88) = *(s32*)((u8*)temp_r31 + 0x88) + 1;
        }
        fn_801DAD58((u32)q, 0x7FFFFFFF);
        fn_801DAD58((u32)p, -1);
        var_r3 = 0;
        *(s32*)((u8*)temp_r31 + 0x78) = 0xC0;
    }
    if (var_r3 == -1) {
        return 0xFFFFFFFF;
    }
loop_23:
    (*(void(**)(u32, u32, u32, Pair*))(*(u32*)arg1 + 0x18))(arg1, 1, 4, &sp18);
    if (sp18.b == 4) {
        if (fn_801B48A8(sp18.a) == 0x80) {
            (*(void(**)(u32, u32, Pair*))(*(u32*)arg1 + 0x20))(arg1, 0, &sp18);
            fn_801CCAD8(arg0, *(s32*)(arg0 + 0x1FC0), 4);
            *(u64*)(arg0 + 0x9A0) = *(u64*)(arg0 + 0x9A0) + 4;
            goto loop_23;
        }
    }
    (*(void(**)(u32, u32, Pair*))(*(u32*)arg1 + 0x1C))(arg1, 1, &sp18);
    return 0;
}
