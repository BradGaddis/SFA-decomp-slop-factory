#include "types.h"

void fn_8009F618();
void fn_8015F4C0();
typedef struct {
    s32 kind;
    u8 _04[0x20];
    s8 a;
    s8 b;
    s8 c;
    u8 _27;
} Obj;

__declspec(section ".data") extern Obj lbl_802B2980;


void fn_8003B208(s8 arg0, s8 arg1, s8 arg2) {
    lbl_802B2980.a = arg0;
    lbl_802B2980.b = arg1;
    lbl_802B2980.c = arg2;
    switch (lbl_802B2980.kind) {
    case 0:
        fn_8009F618();
        break;
    case 1:
        fn_8015F4C0();
        break;
    }
}
