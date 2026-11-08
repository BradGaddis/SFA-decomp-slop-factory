#include "types.h"

u32 fn_801AA628(void *, void *, void *, void *);
void *memcpy(void *, void *, u32);
void fn_801DBA18(u32, s32, s32, s32);
extern u8 lbl_8021AD80[];
extern u8 lbl_8021AD88[];

typedef struct Frame_ {
    u32 sp8;
    u32 pad;
    u32 sp10a;
    u32 sp10b;
    u32 sp18a;
    u32 sp18b;
} Frame;

void fn_801E0A08(void *arg0) {
    Frame fr;
    void *obj;
    u32 **vt;
    s32 ret;
    u32 a;
    s32 b;

    obj = M2C_FIELD(arg0, void **, 0x190);
    ret = ((s32 (*)(void *, s32))(*(u32 ***)obj)[9])(obj, 1);
    if (ret == 0) {
        M2C_FIELD(arg0, u32 *, 0x1AC) = 0;
        M2C_FIELD(arg0, u32 *, 0x1B0) = 0;
        M2C_FIELD(arg0, u32 *, 0x1A8) = 1;
        return;
    }
    a = M2C_FIELD(arg0, u32 *, 0x194);
    fr.sp18b = ret;
    fr.sp18a = a;
    if (fn_801AA628(&fr.sp18a, lbl_8021AD80, lbl_8021AD88, &fr.sp10a) == 0U) {
        M2C_FIELD(arg0, u32 *, 0x1AC) = 0;
        M2C_FIELD(arg0, u32 *, 0x1B0) = 0;
        M2C_FIELD(arg0, u32 *, 0x1A8) = 1;
        return;
    }
    if (M2C_FIELD(arg0, u32 *, 0x19C) != 0) {
        memcpy(M2C_FIELD(arg0, void **, 0x19C), (void *)fr.sp10a, fr.sp10b);
        M2C_FIELD(arg0, u32 *, 0x1AC) = M2C_FIELD(arg0, u32 *, 0x19C);
        M2C_FIELD(arg0, u32 *, 0x1B0) = fr.sp10b;
        M2C_FIELD(arg0, u32 *, 0x1A8) = 1;
        ((void (*)(void *, s32, u32, u32 *))(*(u32 ***)obj)[6])(obj, 1, 0x7FFFFFFF, &fr.sp8);
        ((void (*)(void *, s32, u32 *))(*(u32 ***)obj)[8])(obj, 0, &fr.sp8);
        ((void (*)(void *))(*(u32 ***)obj)[5])(obj);
        return;
    }
    M2C_FIELD(arg0, u32 *, 0x1AC) = fr.sp10a;
    M2C_FIELD(arg0, u32 *, 0x1B0) = fr.sp10b;
    M2C_FIELD(arg0, u32 *, 0x1A8) = 1;
    b = (M2C_FIELD(arg0, s32 *, 0xC) == 2) ? 1 : 0;
    if (b == 1) {
        return;
    }
    if (M2C_FIELD(arg0, u32 *, 0x190) == 0) {
        return;
    }
    fn_801DBA18(M2C_FIELD(arg0, u32 *, 0x40), 2, 0, 0);
}
