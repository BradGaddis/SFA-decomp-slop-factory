#include "types.h"

typedef struct {
    u32 data[0x1D];
} Elem;

u32 fn_801CCA08(u8 *arg0, u32 arg1) {
    Elem *e = (Elem *) (arg0 + 0x1310);
    return *(u32 *) &e[arg1];
}
