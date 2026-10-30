#include "types.h"

extern void fn_80160030(void *);

void fn_5_204(u8 *self) {
    if (*(u32 *)(self + 0x38) != 0) {
        fn_80160030(*(void **)(self + 0x38));
    }
}
