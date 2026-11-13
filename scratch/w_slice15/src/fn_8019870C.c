#include "types.h"

typedef struct Vtbl8018 {
    void* unk[6];
    int (*f18)(void*, int, int, void*);
    int (*f1c)(void*, int, void*);
    int (*f20)(void*, int, void*);
    int (*f24)(void*, int);
} Vtbl8018;

typedef struct Obj8018 {
    Vtbl8018* vt;
} Obj8018;

extern int fn_8019C280(void*);
extern void fn_8019C298(void*, u32, u32);
extern int fn_8019C4B0(void*);
extern int fn_8019C404(void*);
extern int fn_8019C40C(void*);
extern int fn_8019DC9C(void*, u32, void*);
extern void fn_801AA83C(void*, u32, void*, void*);

void fn_8019870C(void* arg0) {
    u8* p = arg0;
    void* f4;
    void* f8;
    s16 sp8;
    u32 spC;
    int n;
    int i;
    int m;
    int j;

    f4 = *(void**)(p + 4);
    f8 = *(void**)(p + 8);

    if (*(s32*)(p + 0x3C) >= 0) {
        if (*(s32*)(p + 0x40) >= *(s32*)(p + 0x3C)) {
            if (*(void (**)(u32))(p + 0x48) != 0) {
                (*(void (**)(u32))(p + 0x48))(*(u32*)(p + 0x4C));
            }
        }
    }

    if (*(s8*)(p + 3) == 1) {
        if (((Obj8018*)f8)->vt->f24(f8, 1) == 0) {
            *(s8*)(p + 1) = 3;
            return;
        }
    }

    ((Obj8018*)f8)->vt->f18(f8, 1, 0x7FFFFFFF, p + 0x14);

    if (fn_8019C4B0(f4) == 0) {
        if (*(s32*)(p + 0x18) >= 4) {
            if ((u16) * (s16*)(*(u32*)(p + 0x14)) == 0x8001) {
                *(s8*)(p + 1) = 3;
                if (fn_8019DC9C(*(void**)(p + 0x14), *(u32*)(p + 0x18), &sp8) == 0) {
                    if (sp8 > *(s32*)(p + 0x18)) {
                        ((Obj8018*)f8)->vt->f1c(f8, 1, p + 0x14);
                        return;
                    }
                    fn_801AA83C(p + 0x14, (u32)sp8, p + 0x14, &spC);
                    ((Obj8018*)f8)->vt->f20(f8, 0, p + 0x14);
                    ((Obj8018*)f8)->vt->f1c(f8, 1, &spC);
                }

                if (*(s32*)(p + 0x9C) != 0) {
                    do {
                        ((Obj8018*)f8)->vt->f18(f8, 1, 0x7FFFFFFF, p + 0x14);
                        m = *(s32*)(p + 0x18);
                        if (m == 0) {
                            break;
                        }
                        for (j = 0; j < m; j++) {
                            if (*(s8*)(*(u8**)(p + 0x14) + j) != 0) {
                                break;
                            }
                        }
                        fn_801AA83C(p + 0x14, (u32)j, p + 0x14, &spC);
                        ((Obj8018*)f8)->vt->f20(f8, 0, p + 0x14);
                        ((Obj8018*)f8)->vt->f1c(f8, 1, &spC);
                    } while (j >= m);
                }
                return;
            }
        }
    }


    if (*(s32*)(p + 0x34) >= fn_8019C404(*(void**)(p + 4))) {
        *(s8*)(p + 1) = 3;
        ((Obj8018*)f8)->vt->f1c(f8, 1, p + 0x14);
        return;
    }

    n = fn_8019C40C(*(void**)(p + 4));
    if (((Obj8018*)*(void**)(p + 0xC))->vt->f24(*(void**)(p + 0xC), 0) / 2 < n) {
        ((Obj8018*)f8)->vt->f1c(f8, 1, p + 0x14);
        return;
    }

    if (fn_8019C4B0(f4) == 0xA) {
        ((Obj8018*)f8)->vt->f1c(f8, 1, p + 0x14);
    }

    fn_8019C298(f4, *(u32*)(p + 0x14), *(u32*)(p + 0x18));
    fn_8019C280(f4);
}
