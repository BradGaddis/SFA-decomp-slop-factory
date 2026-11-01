/* db.c: shipped SDK source, reproduced as the retail object fn_8018CE8C.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#include <dolphin.h>

#define DBPrintf fn_8018CE8C
#include <dolphin/base/PPCArch.h>
#include <dolphin/db.h>
#include <dolphin/os.h>

void DBPrintf(char* str, ...) {}
