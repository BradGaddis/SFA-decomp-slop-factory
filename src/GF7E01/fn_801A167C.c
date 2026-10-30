#include "types.h"

typedef struct {
    u8 field_0;
    s8 field_1;
    s8 field_2;
    u8 pad3[5];
    u32 field_8;
    u8 padC[0x18];
    u32 field_24;
    u8 pad28[0x1E];
    s8 field_46;
    s8 field_47;
    u8 field_48;
} Obj;

extern void fn_801A73C0(u32 arg);
extern void fn_801AB624(void);
extern void fn_801AB594(void);
extern void fn_8019EAFC(void);

void fn_801A167C(Obj *arg0) {
    if (arg0->field_8 != 0 && arg0->field_46 == 0) {
        fn_801A73C0(arg0->field_8);
    }
    fn_801AB624();
    arg0->field_1 = 1;
    arg0->field_2 = 0;
    arg0->field_24 = 0;
    fn_801AB594();
    fn_801AB624();
    if (arg0->field_1 == 2 && arg0->field_2 == 1) {
        arg0->field_48 = 1;
        if (arg0->field_47 == 1) {
            arg0->field_47 = 0;
        }
    } else {
        arg0->field_1 = 1;
    }
    fn_801AB594();
    do {
        fn_8019EAFC();
    } while (arg0->field_1 != 1 || arg0->field_24 != 0);
}
