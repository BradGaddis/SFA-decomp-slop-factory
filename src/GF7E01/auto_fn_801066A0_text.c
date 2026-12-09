#include "types.h"

f32 fn_80106868(void* a, void* b, void* c, void* d, void* e);
void fn_80106A28(void* a);
void fn_800FA944(void* a, void* b, void* c, void* d, void* e, f32 f);
void fn_8015E8A8(void* a, void* b, void* c);
void fn_8015E904(void* a, void* b);
void fn_8015E8DC(void* a, void* b, f32 f);

extern const f32 lbl_80389F64;
extern const f32 lbl_80389F70;
extern const f32 lbl_80385AF8;

void fn_801066A0(u8* arg0) {
    f32 f31;
    s32 r4;
    s32 r5;

    *(f32*)(arg0 + 0x1A0) = *(f32*)(arg0 + 0x80);
    *(f32*)(arg0 + 0x1A4) = *(f32*)(arg0 + 0x84);
    *(f32*)(arg0 + 0x1A8) = *(f32*)(arg0 + 0x88);
    if (lbl_80389F70 == *(f32*)(arg0 + 0x1C4)) {
        return;
    }
    f31 = *(f32*)(arg0 + 0x1CC) + *(f32*)(arg0 + 0x1C4);
    if (f31 > *(f32*)(arg0 + 0x1C8)) {
        r4 = *(s32*)(arg0 + 0x1C0);
        r5 = *(s32*)(arg0 + 0xEC);
        if (r4 == r5 - 1) {
            *(s32*)(arg0 + 0x1C0) = r5;
            return;
        }
        f31 = f31 - *(f32*)(arg0 + 0x1C8);
        *(s32*)(arg0 + 0x1C0) = r4 + 1;
        fn_80106A28(arg0);
        *(f32*)(arg0 + 0x1D0) = lbl_80389F70;
        if (f31 < lbl_80389F70) {
            *(f32*)(arg0 + 0x1D0) = lbl_80389F70;
            f31 = lbl_80389F70;
        }
        *(f32*)(arg0 + 0x1CC) = f31 - *(f32*)(arg0 + 0x1C4);
        *(f32*)(arg0 + 0x1D0) = fn_80106868(arg0 + 0x100, arg0 + 0x120, arg0 + 0x130, arg0 + 0x110, arg0);
        if (*(f32*)(arg0 + 0x1D0) >= lbl_80389F64) {
            *(f32*)(arg0 + 0x1CC) = *(f32*)(arg0 + 0x1C8);
        }
    } else if (f31 == *(f32*)(arg0 + 0x1C8)) {
        r5 = *(s32*)(arg0 + 0xEC);
        r4 = *(s32*)(arg0 + 0x1C0);
        if (r4 == r5 - 1) {
            *(s32*)(arg0 + 0x1C0) = r5;
            return;
        }
        *(s32*)(arg0 + 0x1C0) = r4 + 1;
        fn_80106A28(arg0);
        *(f32*)(arg0 + 0x1D0) = lbl_80389F70;
        *(f32*)(arg0 + 0x1CC) = lbl_80389F70;
    } else {
        *(f32*)(arg0 + 0x1D0) = fn_80106868(arg0 + 0x100, arg0 + 0x120, arg0 + 0x130, arg0 + 0x110, arg0);
        if (*(f32*)(arg0 + 0x1D0) >= lbl_80389F64) {
            *(f32*)(arg0 + 0x1CC) = *(f32*)(arg0 + 0x1C8);
        }
    }
    fn_800FA944(arg0 + 0x80, arg0 + 0x100, arg0 + 0x120, arg0 + 0x130, arg0 + 0x110, *(f32*)(arg0 + 0x1D0));
    fn_8015E8A8(arg0 + 0x220, arg0 + 0x80, arg0 + 0x1A0);
    fn_8015E904(arg0 + 0x220, arg0 + 0x220);
    fn_8015E8DC(arg0 + 0x220, arg0 + 0x220, *(f32*)(arg0 + 0x1C4) * lbl_80385AF8);
}
