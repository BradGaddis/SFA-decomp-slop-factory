#include <dolphin/si.h>
#include <dolphin/vi.h>
#include "__os.h"

extern SIControl Si_80263FBC;

BOOL fn_801393F4(void) {
    return (Si_80263FBC.chan != -1) ? TRUE : FALSE;
}
