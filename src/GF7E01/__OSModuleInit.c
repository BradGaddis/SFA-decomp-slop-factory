/* OSLink.c: shipped SDK source, reproduced as the retail object __OSModuleInit.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#include <dolphin/os.h>

#define __OSModuleInit __OSModuleInit
extern OSModuleQueue __OSModuleInfoList AT_ADDRESS(OS_BASE_CACHED | 0x30C8);
extern const void* __OSStringTable AT_ADDRESS(OS_BASE_CACHED | 0x30D0);
#include <dolphin.h>
#include <dolphin/os.h>
#include "__os.h"

void __OSModuleInit(void) {
    __OSModuleInfoList.head = __OSModuleInfoList.tail = 0;
    __OSStringTable = 0;
}
