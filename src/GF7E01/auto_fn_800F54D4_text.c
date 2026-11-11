#include "types.h"

typedef struct Buf100 {
    u8 b[100];
} Buf100;

s32 fn_80194654(void *, s32, s32, s32, s32);
s32 fn_801952E4(void);
void fn_80195374(s32);
u32 fn_8015FFD4(s32);
void fn_80194930(s32);
s32 fn_801949DC(s32, s32, s32);
void fn_801F7320(void *, void *, ...);
void fn_8001A884(void *, void *, u32, void *);
void fn_800F55E8(void);
void fn_800F562C(s32);
void fn_80160030(s32);

__declspec(section ".data") extern u8 lbl_80215700[];

void fn_800F54D4(u32 arg0) {
    u8 *base;
    Buf100 bufA;
    Buf100 bufB;
    u32 obj;
    s32 a;
    s32 handle;

    base = lbl_80215700;
    if (arg0 != 0) {
        fn_8001A884((void *) arg0, base + 0x120, 0x80000, (void *) fn_800F55E8);
        return;
    }
    handle = fn_80194654(base + 0x120, 1, 0, 3, 0);
    if (handle < 0) {
        fn_801F7320(&bufB, base + 0xfc, base + 0x120);
        obj = 0;
    } else {
        a = fn_801952E4();
        fn_80195374(handle);
        obj = fn_8015FFD4(a);
        if (obj == 0) {
            fn_801F7320(&bufA, base + 0x138, base + 0x120);
            fn_80194930(handle);
            obj = 0;
        } else {
            fn_801949DC(handle, obj, a);
            fn_80194930(handle);
        }
    }
    if (obj != 0) {
        fn_800F562C(obj);
        fn_80160030(obj);
    }
}
