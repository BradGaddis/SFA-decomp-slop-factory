#include <dolphin/exi.h>
#include <dolphin/os.h>
#include "__os.h"

extern u32 lbl_8038656C;
extern s32 lbl_80386560;
extern u32 lbl_80386564;
extern u32 lbl_80386568;

int fn_80139184(void) {
    if (lbl_8038656C == 0xA5FF005A) {
        return 0;
    }

    if ((fn_8012D674() & 0x10000000) == 0) {
        lbl_80386568 = 0;
        return 2;
    }

    lbl_80386560 = 0;
    lbl_80386564 = 1;
    lbl_80386568 = 0xA5FF005A;
    return 0;
}
