#include "types.h"

typedef struct {
    volatile u32 flags;
} Cfg;

void fn_8016F2BC(u32 mode, Cfg *cfg) {
    cfg->flags &= 0xFFFFFF00;
    if (mode & 0x10) {
        cfg->flags |= 0x90;
    }
    if (mode & 0x800) {
        cfg->flags |= 0x1;
    }
    if (mode & 0x1000) {
        cfg->flags |= 0x4;
    }
}
