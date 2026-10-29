#include "types.h"

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad[0x64 - 8];
    s32 f64;
} Obj;

typedef struct {
    u8 pad[0x24];
    s32 f24;
} Other;

__declspec(section ".data") extern char lbl_8021BE5C;
__declspec(section ".data") extern s32 lbl_8037F0B4;
void fn_801E0538(char *, ...);
Other *fn_801E420C(void);
s32 fn_801E541C(Obj *);

s32 fn_801E54D4(Obj *arg0) {
    if (lbl_8037F0B4 != 1) {
        return 0;
    }
    if (arg0 == 0) {
        fn_801E0538(&lbl_8021BE5C);
        return 0;
    }
    if (arg0->f4 != 1) {
        return 0;
    }
    if (arg0->f64 == 1) {
        return 0;
    }
    if (fn_801E420C()->f24 == 1) {
        return 0;
    }
    return fn_801E541C(arg0);
}
