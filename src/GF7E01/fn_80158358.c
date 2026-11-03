#include <stddef.h>
#include <dolphin/gx.h>
#include <dolphin/os.h>
#include "__gx.h"

void fn_80158654(void);

void fn_80158358(void) {
    u32 dState = __GXData->dirtyState;

    if (dState & 1) {
        fn_8015A408();
    }
    if (dState & 2) {
        fn_8015AD58();
    }
    if (dState & 4) {
        fn_80158654();
    }
    if (dState & 8) {
        fn_80156FE0();
    }
    if (dState & 0x10) {
        fn_801576D4();
    }
    if (dState & 0x18) {
        fn_8015709C();
    }

    __GXData->dirtyState = 0;
}
