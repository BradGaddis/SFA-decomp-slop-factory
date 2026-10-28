#include "types.h"

extern void *__DBInterface;

u32 __DBIsExceptionMarked(u32 arg0) {
    return M2C_FIELD(__DBInterface, s32 *, 4) & (1 << (u8) arg0);
}
