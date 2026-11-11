#include "types.h"

typedef struct {
    u8 pad0[6];
    u16 f6;
    u8 pad1[0xE - 8];
    s16 fE;
    u8 pad2[0x1C - 0x10];
    void *f1C;
    void *f20;
    u8 pad3[0x2C - 0x24];
    void *f2C;
    u8 pad4[0x38 - 0x30];
    s32 f38;
    u8 pad5[0x40 - 0x3C];
    s32 f40;
    f32 f44;
    s16 f48;
    s16 f4A;
    s16 f4C;
} Obj;

typedef struct {
    u8 pad[4];
    s32 f4;
    s32 f8;
} Ent;

extern void *fn_8003D1D4(void *, s32, s32, u32);
extern void fn_8001A8AC(void);
extern void fn_80018960(void);
extern void fn_80067F84(void);
extern void fn_80016FA8(void);
extern void fn_8005760C(void);
extern void fn_80044770(void);
extern void fn_80095750(u32, u32);
extern void fn_800714F8(void);
extern void fn_80071E58(void);
extern void fn_800A984C(void);
extern void fn_800B1578(void);
extern void fn_801F7320(void *, void *, ...);
extern void fn_800C4AF0(void *);
extern void fn_8005F040(void);
extern void fn_8005EFCC(void);

extern u8 lbl_802B2900[];
extern u8 lbl_8020A764[];
extern Ent lbl_80229748[];
extern u8 lbl_80223560[];
extern void *lbl_8020A774[];
extern s8 lbl_80386148;
extern const f32 lbl_80387D08;

s32 fn_8005F470(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    Obj *obj;
    Ent *e;
    u8 sp8[0x14];

    if (arg1 < 0 || arg1 >= 0x3B) {
        return 0;
    }
    obj = (Obj *)fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400);
    if (obj != 0) {
        obj->fE = 0x50;
        obj->f1C = lbl_8020A764;
        e = &lbl_80229748[arg1];
        if (e->f8 != 0) {
            fn_8001A8AC();
            fn_80018960();
            fn_80067F84();
            fn_80016FA8();
            fn_8005760C();
            fn_80044770();
            fn_80095750(0x7D000, 0x10000);
            fn_800714F8();
            fn_80071E58();
            fn_800A984C();
            fn_800B1578();
        } else if (arg3 == 0) {
            fn_8005F470((s32)obj, arg1 - 1, arg2, 0);
        }
        if (lbl_80386148 != 0) {
            fn_801F7320(sp8, lbl_8020A774, lbl_80223560[arg1 * 20] + 1, e->f4);
            fn_800C4AF0(sp8);
        }
        obj->f48 = (s16)arg1;
        obj->f4A = (s16)arg2;
        obj->f4C = 1;
        obj->f38 = 0;
        obj->f44 = lbl_80387D08;
        obj->f40 = 0;
        obj->f20 = (void *)fn_8005F040;
        if (arg2 != 0) {
            obj->f2C = (void *)fn_8005EFCC;
            obj->f6 = obj->f6 | 1;
        }
    }
    return (s32)obj;
}
