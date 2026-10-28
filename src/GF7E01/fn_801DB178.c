#include "types.h"

typedef struct {
    u32 data[0x11];
} Elem;

u32 fn_801DB178(u8 *arg0, u32 arg1) {
    Elem *e = (Elem *) (arg0 + 0x1F28);
    return *(u32 *) &e[arg1];
}
