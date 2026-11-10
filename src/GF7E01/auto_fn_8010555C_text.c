#include "types.h"

typedef struct {
    s32 a;
    s32 b;
    s32 c;
} Hdr3;

extern f32 fn_800FB058(void *p, f32 v);
extern s32 fn_8015D214(void *p);
extern void fn_80019BE0(s32 v);
extern void fn_80019A1C(s32 v);
extern void fn_80019C50(void *p);
extern void fn_80019808(s32 v, void *a, void *b);
extern f32 fn_80070990(s32 obj, void *p, f32 v);
extern void fn_800A22B4(s32 obj);
extern void fn_800198B8(void);
extern void fn_80019B90(void);

extern __declspec(section ".sdata2") const f32 lbl_80389F54;
extern __declspec(section ".sdata2") f32 lbl_80389F58;

void fn_8010555C(u8 *arg0) {
    Hdr3 hdr;
    f32 t;
    s32 idx;
    s32 *arr;

    hdr = *(Hdr3 *)(arg0 + 0x80);

    t = fn_800FB058(&hdr, *(f32 *)(arg0 + 0x198));
    if (t >= *(f32 *)(arg0 + 0x19C)) {
        idx = 0;
    } else if (t >= *(f32 *)(arg0 + 0x1A0)) {
        idx = 1;
    } else {
        idx = 2;
    }

    fn_80019BE0(fn_8015D214(arg0 + 0x40));
    fn_80019A1C(0);
    fn_80019C50(arg0 + 0x1C0);
    fn_80019808(0, arg0 + 0x1E8, arg0 + 0x1D0);

    arr = (s32 *)(arg0 + idx * 4);
    t = fn_80070990(arr[0x1A4 / 4], arg0 + 0x40, lbl_80389F54);
    if (t > lbl_80389F58) {
        fn_800A22B4(arr[0x1A4 / 4]);
    }

    fn_800198B8();
    fn_80019B90();
}
