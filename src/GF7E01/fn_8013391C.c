/* OSLink.c: shipped SDK source, reproduced as the retail object fn_8013391C.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#include <dolphin/os.h>

#define Link fn_8013391C
void OSNotifyLink(OSModuleInfo* module);
BOOL Relocate(OSModuleHeader* newModule, OSModuleHeader* module);
extern OSModuleQueue __OSModuleInfoList AT_ADDRESS(OS_BASE_CACHED | 0x30C8);
extern const void* __OSStringTable AT_ADDRESS(OS_BASE_CACHED | 0x30D0);
#include <dolphin.h>
#include <dolphin/os.h>
#include "__os.h"
#define SHN_UNDEF 0
#define ENQUEUE_INFO(queue, info, link) \
  do {                                  \
    OSModuleInfo* __prev;               \
                                        \
    __prev = (queue)->tail;             \
    if (__prev == NULL)                 \
      (queue)->head = (info);           \
    else                                \
      __prev->link.next = (info);       \
    (info)->link.prev = __prev;         \
    (info)->link.next = NULL;           \
    (queue)->tail = (info);             \
  } while (0)

BOOL Link(OSModuleInfo* newModule, void* bss, BOOL fixed) {
    u32 i;
    OSSectionInfo* si;
    OSModuleHeader* moduleHeader;
    OSModuleInfo* moduleInfo;
    OSImportInfo* imp;

    ASSERTLINE(282, newModule->version <= OS_MODULE_VERSION);

    moduleHeader = (OSModuleHeader*)newModule;
    moduleHeader->bssSection = 0;

    ASSERTLINE(290, newModule->version < 2 || moduleHeader->align == 0 || (u32) newModule % moduleHeader->align == 0);
    ASSERTLINE(293, newModule->version < 2 || moduleHeader->bssAlign == 0 || (u32) bss % moduleHeader->bssAlign == 0);

    if (OS_MODULE_VERSION < newModule->version ||
        2 <= newModule->version &&
            (moduleHeader->align && (u32)newModule % moduleHeader->align != 0 ||
             moduleHeader->bssAlign && (u32)bss % moduleHeader->bssAlign != 0))
    {
        return FALSE;
    }

    ENQUEUE_INFO(&__OSModuleInfoList, newModule, link);
    newModule->sectionInfoOffset += (u32)moduleHeader;
    moduleHeader->relOffset += (u32)moduleHeader;
    moduleHeader->impOffset += (u32)moduleHeader;
    if (3 <= newModule->version) {
        moduleHeader->fixSize += (u32)moduleHeader;
    }

    for (i = 1; i < newModule->numSections; i++) {
        si = &OSGetSectionInfo(newModule)[i];
        if (si->offset != 0) {
            si->offset += (u32)moduleHeader;
        } else if (si->size != 0) {
            ASSERTLINE(326, moduleHeader->bssSection == 0);
            moduleHeader->bssSection = (u8)i;
            si->offset = (u32)bss;
        }
    }

    for (imp = (OSImportInfo*)moduleHeader->impOffset;
         imp < (OSImportInfo*)(moduleHeader->impOffset + moduleHeader->impSize); imp++)
    {
        imp->offset += (u32)moduleHeader;
    }

    if (moduleHeader->prologSection != SHN_UNDEF) {
        moduleHeader->prolog +=
            OS_SECTIONINFO_OFFSET(OSGetSectionInfo(newModule)[moduleHeader->prologSection].offset);
    }

    if (moduleHeader->epilogSection != SHN_UNDEF) {
        moduleHeader->epilog +=
            OS_SECTIONINFO_OFFSET(OSGetSectionInfo(newModule)[moduleHeader->epilogSection].offset);
    }

    if (moduleHeader->unresolvedSection != SHN_UNDEF) {
        moduleHeader->unresolved += OS_SECTIONINFO_OFFSET(
            OSGetSectionInfo(newModule)[moduleHeader->unresolvedSection].offset);
    }

    if (__OSStringTable) {
        newModule->nameOffset += (u32)__OSStringTable;
    }

    Relocate(0, moduleHeader);

    for (moduleInfo = __OSModuleInfoList.head; moduleInfo; moduleInfo = moduleInfo->link.next) {
        Relocate(moduleHeader, (OSModuleHeader*)moduleInfo);
        if (moduleInfo != newModule) {
            Relocate((OSModuleHeader*)moduleInfo, moduleHeader);
        }
    }

    if (fixed) {
        for (imp = (OSImportInfo*)moduleHeader->impOffset;
             imp < (OSImportInfo*)(moduleHeader->impOffset + moduleHeader->impSize); imp++)
        {
            if (imp->id == 0 || imp->id == newModule->id) {
                moduleHeader->impSize = (u32)((u8*)imp - (u8*)moduleHeader->impOffset);
                break;
            }
        }
    }

    memset(bss, 0, moduleHeader->bssSize);

    OSNotifyLink(newModule);
    return TRUE;
}
