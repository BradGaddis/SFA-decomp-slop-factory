#include "types.h"

void fn_8_1760(u8* self) {
    u8* child;

    child = *(u8**)(self + 0x18);
    if (child != 0) {
        *(u8*)(child + 0x99) = 1;
    }
}
