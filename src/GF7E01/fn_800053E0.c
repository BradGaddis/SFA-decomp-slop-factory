#include "types.h"

void OSResetSystem(int reset, u32 resetCode, BOOL forceMenu);

__declspec(section ".init") void fn_800053E0(void) {
    OSResetSystem(0, 0, 0);
}
