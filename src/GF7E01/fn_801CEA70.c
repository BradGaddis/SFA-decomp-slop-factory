#include "types.h"

typedef struct {
    u8 pad[0x19C];
    void (*cb)(u32, u32);
    u32 arg;
    s32 cmd;
} Handler;

typedef struct {
    u8 pad[0x9F0];
    u32 f9F0;
    u32 f9F4;
} Obj;

__declspec(section ".data") extern Handler lbl_8036C3E8;
__declspec(section ".data") extern u32 *lbl_8036C3E0;

s32 fn_801CEA70(u8 *p, u32 a, u32 b) {
    s32 st;

    if (p == NULL) {
        lbl_8036C3E8.cb = (void (*)(u32, u32))a;
        lbl_8036C3E8.arg = b;
    } else {
        lbl_8036C3E0 = (u32 *)p;
        if (p == NULL) {
            st = -1;
        } else if (*(s32 *)(p + 0x48) == 0) {
            st = -1;
        } else {
            st = 0;
        }
        if (st != 0) {
            if (lbl_8036C3E8.cmd == 0) {
                lbl_8036C3E8.cmd = 0xFF000101;
            }
            if (lbl_8036C3E8.cb != NULL) {
                lbl_8036C3E8.cb(lbl_8036C3E8.arg, 0xFF000101);
            }
            return 0xFF000101;
        }
        ((Obj *)p)->f9F0 = a;
        ((Obj *)p)->f9F4 = b;
    }
    return 0;
}
