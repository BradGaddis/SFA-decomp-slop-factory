#include "types.h"

typedef u32 OSModuleID;

typedef struct OSModuleLink {
    struct OSModuleInfo* next;
    struct OSModuleInfo* prev;
} OSModuleLink;

typedef struct OSModuleInfo {
    OSModuleID id;
    OSModuleLink link;
    u32 numSections;
    u32 sectionInfoOffset;
    u32 nameOffset;
    u32 nameSize;
    u32 version;
} OSModuleInfo;

typedef struct OSModuleHeader {
    OSModuleInfo info;
    u32 bssSize;
    u32 relOffset;
    u32 impOffset;
    u32 impSize;
    u8 prologSection;
    u8 epilogSection;
    u8 unresolvedSection;
    u8 bssSection;
    u32 prolog;
    u32 epilog;
    u32 unresolved;
    u32 align;
    u32 bssAlign;
    u32 fixSize;
} OSModuleHeader;

typedef struct OSSectionInfo {
    u32 offset;
    u32 size;
} OSSectionInfo;

typedef struct OSImportInfo {
    OSModuleID id;
    u32 offset;
} OSImportInfo;

typedef struct OSRel {
    u16 offset;
    u8 type;
    u8 section;
    u32 addend;
} OSRel;

#define OSGetSectionInfo(module) ((OSSectionInfo*)(((OSModuleInfo*)(module))->sectionInfoOffset))
#define OS_SECTIONINFO_EXEC 0x1
#define OS_SECTIONINFO_OFFSET(offset) ((offset) & ~0x1)

#define R_PPC_NONE 0
#define R_PPC_ADDR32 1
#define R_PPC_ADDR24 2
#define R_PPC_ADDR16 3
#define R_PPC_ADDR16_LO 4
#define R_PPC_ADDR16_HI 5
#define R_PPC_ADDR16_HA 6
#define R_PPC_ADDR14 7
#define R_PPC_ADDR14_BRTAKEN 8
#define R_PPC_ADDR14_BRNTAKEN 9
#define R_PPC_REL24 10
#define R_PPC_REL14 11
#define R_PPC_REL14_BRTAKEN 12
#define R_PPC_REL14_BRNTAKEN 13
#define R_DOLPHIN_NOP 201
#define R_DOLPHIN_SECTION 202
#define R_DOLPHIN_END 203

#define SHN_UNDEF 0

extern void DCFlushRange(void* addr, u32 nBytes);
extern void ICInvalidateRange(void* addr, u32 nBytes);
extern void OSReport(const char* msg, ...);
extern char lbl_80263D80[];


 BOOL fn_80133C20(OSModuleHeader* newModule, OSModuleHeader* module) {
    OSModuleID idNew;
    OSImportInfo* imp;
    OSRel* rel;
    OSSectionInfo* si;
    OSSectionInfo* siFlush;
    u32* p;
    u32 offset;
    u32 x;

    idNew = newModule->info.id;

    for (imp = (OSImportInfo*)module->impOffset;
         imp < (OSImportInfo*)(module->impOffset + module->impSize); imp++)
    {
        if (imp->id == idNew) {
            goto Found;
        }
    }
    return FALSE;

Found:
    siFlush = 0;
    for (rel = (OSRel*)imp->offset; rel->type != R_DOLPHIN_END; rel++) {
        (u8*)p += rel->offset;
        si = &OSGetSectionInfo(newModule)[rel->section];
        offset = OS_SECTIONINFO_OFFSET(si->offset);
        x = 0;
        switch (rel->type) {
        case R_PPC_NONE:
            break;
        case R_PPC_ADDR32:
            *p = x;
            break;
        case R_PPC_ADDR24:
            *p = (*p & ~0x03fffffc) | (x & 0x03fffffc);
            break;
        case R_PPC_ADDR16:
            *(u16*)p = (u16)(x & 0xffff);
            break;
        case R_PPC_ADDR16_LO:
            *(u16*)p = (u16)(x & 0xffff);
            break;
        case R_PPC_ADDR16_HI:
            *(u16*)p = (u16)(((x >> 16) & 0xffff));
            break;
        case R_PPC_ADDR16_HA:
            *(u16*)p = (u16)(((x >> 16) + ((x & 0x8000) ? 1 : 0)) & 0xffff);
            break;
        case R_PPC_ADDR14:
        case R_PPC_ADDR14_BRTAKEN:
        case R_PPC_ADDR14_BRNTAKEN:
            *p = (*p & ~0x0000fffc) | (x & 0x0000fffc);
            break;
        case R_PPC_REL24:
            if (module->unresolvedSection != SHN_UNDEF) {
                x = (u32)module->unresolved - (u32)p;
            }
            *p = (*p & ~0x03fffffc) | (x & 0x03fffffc);
            break;
        case R_PPC_REL14:
        case R_PPC_REL14_BRTAKEN:
        case R_PPC_REL14_BRNTAKEN:
            *p = (*p & ~0x0000fffc) | (x & 0x0000fffc);
            break;
        case R_DOLPHIN_NOP:
            break;
        case R_DOLPHIN_SECTION:
            si = &OSGetSectionInfo(module)[rel->section];
            p = (u32*)OS_SECTIONINFO_OFFSET(si->offset);
            if (siFlush) {
                offset = OS_SECTIONINFO_OFFSET(siFlush->offset);
                DCFlushRange((void*)offset, siFlush->size);
                ICInvalidateRange((void*)offset, siFlush->size);
            }
            siFlush = (si->offset & OS_SECTIONINFO_EXEC) ? si : 0;
            break;
        default:
            OSReport(lbl_80263D80, rel->type);
            break;
        }
    }

    if (siFlush) {
        offset = OS_SECTIONINFO_OFFSET(siFlush->offset);
        DCFlushRange((void*)offset, siFlush->size);
        ICInvalidateRange((void*)offset, siFlush->size);
    }

    return TRUE;
}
