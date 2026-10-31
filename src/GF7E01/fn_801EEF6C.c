#include "types.h"

extern BOOL OSDisableInterrupts(void);

void fn_801EEF6C(BOOL* p) {
    *p = OSDisableInterrupts();
}
