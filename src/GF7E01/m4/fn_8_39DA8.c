#include "types.h"

extern char lbl_8_rodata_AB1[];

char* fn_8_39DA8(u8* self) {
    char* text;

    text = *(char**)(self + 8);
    if (text != 0) {
        return text;
    }
    return lbl_8_rodata_AB1;
}
