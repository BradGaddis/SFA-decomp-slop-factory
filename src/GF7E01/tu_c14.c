/* OS exec / reboot / font cluster: .text 0x801306B0-0x80132BA8 (0x24F8 bytes).

   Three shipped SDK sources, in retail link order:
     sdk/os/OSExec.c  __OSGetExecParams, GetApploaderPosition, __OSBootDolSimple,
                      fn_80130C38
     sdk/os/fn_801312AC.c ScreenReport, ConfigureVideo, fn_801312AC, Halt
     sdk/os/OSFont.c  GetFontCode, Decode, fn_80131D4C, ReadFont, OSLoadFont,
                      fn_80132214, OSGetFontTexel, ExpandFontSheet, fn_8013299C

   Built with GC/1.2.5n -O4,p. The OSExec half was compiled with the peephole
   pass off (retail keeps the redundant branch chains it would otherwise fuse)
   and read-only bytes as u8; the fn_801312AC half with -fp_contract off. Both are
   reproduced with the #pragma directives below, which is the only way one
   translation unit can carry both halves.

   ReadDisc, StartDol, LoadDol, LoadApploader, IsNewApploader, IsStreamEnabled,
   GetFontSize, ReadROM, ScreenClear and RGB2YUV are inlined at every call site
   in retail; the out-of-line copy of ReadDisc is the fn_80130638 split unit
   just before this one, so the two call sites that keep it call that symbol.

   The Dolphin declarations these functions use are spelled out here instead of
   being pulled from the shipped headers, because the game-side compile of this
   unit does not get the SDK include directories. Everything below is copied
   from include/dolphin/ and src/sdk/os/__os.h. */
#include "types.h"

#define AT_ADDRESS(addr) : (addr)

#define OS_BASE_CACHED 0x80000000
#define OSPhysicalToCached(paddr) ((void*)((u32)(paddr) + OS_BASE_CACHED))

#define OSRoundUp32B(x)   (((u32)(x) + 32 - 1) & ~(32 - 1))
#define DOLPHIN_ALIGNMENT 32

extern u32 __OSBusClock AT_ADDRESS(0x800000F8);
#define OS_TIMER_CLOCK (__OSBusClock / 4)
#define OSMillisecondsToTicks(msec) ((msec) * (OS_TIMER_CLOCK / 1000))

extern volatile u32 __PIRegs[] AT_ADDRESS(0xCC003000);
extern volatile u16 __VIRegs[] AT_ADDRESS(0xCC002000);
extern volatile u32 __EXIRegs[] AT_ADDRESS(0xCC006800);

#define VI_DTV_STAT  55
#define VI_NTSC      0
#define VI_PAL       1
#define VI_MPAL      2
#define VI_DEBUG     3
#define VI_DEBUG_PAL 4
#define VI_EURGB60   5

typedef u8 uchar;

typedef struct _GXColor {
    u8 r, g, b, a;
} GXColor;

typedef enum {
    VI_XFBMODE_SF = 0,
    VI_XFBMODE_DF
} VIXFBMode;

typedef enum {
    VI_TVMODE_NTSC_INT = 0, VI_TVMODE_NTSC_DS, VI_TVMODE_NTSC_PROG,
    VI_TVMODE_PAL_INT, VI_TVMODE_PAL_DS, VI_TVMODE_EURGB60_INT,
    VI_TVMODE_EURGB60_DS, VI_TVMODE_MPAL_INT, VI_TVMODE_MPAL_DS,
    VI_TVMODE_DEBUG_INT, VI_TVMODE_DEBUG_PAL_INT, VI_TVMODE_DEBUG_PAL_DS
} VITVMode;

typedef struct _GXRenderModeObj {
    VITVMode viTVmode;
    u16 fbWidth;
    u16 efbHeight;
    u16 xfbHeight;
    u16 viXOrigin;
    u16 viYOrigin;
    u16 viWidth;
    u16 viHeight;
    VIXFBMode xFBmode;
    u8 field_rendering;
    u8 aa;
    u8 sample_pattern[12][2];
    u8 vfilter[7];
} GXRenderModeObj;

typedef struct DVDDiskID {
    char gameName[4];
    char company[2];
    u8 diskNumber;
    u8 gameVersion;
    u8 streaming;
    u8 streamingBufSize;
    u8 padding[22];
} DVDDiskID;

typedef struct DVDCommandBlock DVDCommandBlock;
typedef void (*DVDCBCallback)(s32 result, DVDCommandBlock* block);

struct DVDCommandBlock {
    DVDCommandBlock* next;
    DVDCommandBlock* prev;
    u32 command;
    s32 state;
    u32 offset;
    u32 length;
    void* addr;
    u32 currTransferSize;
    u32 transferredSize;
    DVDDiskID* id;
    DVDCBCallback callback;
    void* userData;
};

typedef struct OSBootInfo_s {
    DVDDiskID DVDDiskID;
    u32 magic;
    u32 version;
    u32 memorySize;
    u32 consoleType;
    void* arenaLo;
    void* arenaHi;
    void* FSTLocation;
    u32 FSTMaxLength;
} OSBootInfo;

typedef s64 OSTime;
typedef struct OSContext OSContext;

typedef struct OSFontHeader {
    u16 fontType;
    u16 firstChar;
    u16 lastChar;
    u16 invalChar;
    u16 ascent;
    u16 descent;
    u16 width;
    u16 leading;
    u16 cellWidth;
    u16 cellHeight;
    u32 sheetSize;
    u16 sheetFormat;
    u16 sheetColumn;
    u16 sheetRow;
    u16 sheetWidth;
    u16 sheetHeight;
    u16 widthTable;
    u32 sheetImage;
    u32 sheetFullSize;
    u8 c0;
    u8 c1;
    u8 c2;
    u8 c3;
} OSFontHeader;

#define OS_FONT_ENCODE_ANSI 0u
#define OS_FONT_ENCODE_SJIS 1u
#define OS_FONT_ROM_SIZE_ANSI 0x03000
#define OS_FONT_ROM_SIZE_SJIS 0x4D000

#define GX_TF_I4  0x0
#define GX_TF_IA4 0x2

typedef struct {
    BOOL valid;
    u32 restartCode;
    u32 bootDol;
    void* regionStart;
    void* regionEnd;
    int argsUseDefault;
    void* argsAddr;
} OSExecParams;

typedef int (*appGetNextCallback)(void*, u32*, u32*);
typedef void (*appInitCallback)(void (*)(char*));
typedef void* (*appGetEntryCallback)();
typedef void (*AppLoaderCallback)(appInitCallback*, appGetNextCallback*, appGetEntryCallback*);
typedef char* (*ParseStringCallback)(u16, char*, OSFontHeader**, int*);

extern OSExecParams* __OSExecParams AT_ADDRESS(0x800030F0);
extern s32 __OSAppLoaderOffset AT_ADDRESS(0x800030F4);
extern int __OSIsGcam;

/* ---- libc ---- */
extern void* memcpy(void* dest, const void* src, u32 n);
extern void* memmove(void* dest, const void* src, u32 n);
extern u32 strlen(const char* s);

/* ---- OS ---- */
extern void OSReport(const char* msg, ...);
extern BOOL OSDisableInterrupts(void);
extern BOOL OSEnableInterrupts(void);
extern void OSDisableScheduler(void);
extern void OSEnableScheduler(void);
extern void* OSGetArenaLo(void);
extern void* OSGetArenaHi(void);
extern void OSSetArenaLo(void* newLo);
extern void OSSetArenaHi(void* newHi);
extern void OSClearContext(OSContext* context);
extern OSContext* OSSetCurrentContext(OSContext* context);
extern OSTime OSGetTime(void);
extern u32 __OSMaskInterrupts(u32 interrupts);
extern u32 __OSUnmaskInterrupts(u32 interrupts);
extern int fn_8012F944(u32 pc, u32 newsp);
extern void PPCHalt(void);
extern void DCFlushRange(void* start, u32 length);
extern void ICInvalidateRange(void* start, u32 length);
extern void ICFlashInvalidate(void);
extern void* __OSSetExceptionHandler(s32 exception, void* handler);
extern void OSDefaultExceptionHandler(s32 exception, OSContext* context);
extern int __OSCallResetFunctions(BOOL final);
extern void __OSStopAudioSystem(void);

/* ---- symbols owned by neighbouring split units ---- */
void fn_80130474(void* addr, s32 argc, char** argv);           /* PackArgs */
void fn_801305FC(void* entryPoint);                            /* Run */
void fn_801306A4(s32, DVDCommandBlock*);                       /* Callback */
s32 fn_801306F0(void);                                         /* GetApploaderPosition */
void fn_80134600(void** start, void** end);                    /* OSGetSaveRegion */
char* fn_801F7320(char* buf, const char* fmt, ...);            /* sprintf */
int strncmp(const char* s1, const char* s2, u32 n);        /* strncmp */
void* fn_8012EE04(u32 size, u32 align);                        /* OSAllocFromArenaLo */
BOOL DVDGetCommandBlockStatus(DVDCommandBlock* block);                      /* DVDGetCommandBlockStatus */
BOOL DVDCheckDisk(void);                                        /* DVDCheckDisk */
void fn_80134818(u32 resetCode);                               /* __OSDoHotReset */
void fn_8013ED24(BOOL autoInvalidation);                       /* DVDSetAutoInvalidation */
void DVDResume(void);                                        /* DVDResume */
void fn_8013F1D0(DVDCBCallback callback);                      /* __DVDPrepareResetAsync */
DVDDiskID* DVDGetCurrentDiskID(void);                                  /* DVDGetCurrentDiskID */
void fn_80143ABC(u8 vol);                                      /* AISetStreamVolLeft */
void fn_80143AE8(u8 vol);                                      /* AISetStreamVolRight */
void fn_8013EA5C(DVDCommandBlock* block, DVDCBCallback callback); /* DVDCancelStreamAsync */
void fn_801437FC(u32 state);                                   /* AISetStreamPlayState */
void fn_80140A38(GXRenderModeObj* rmode);                      /* VIConfigure */
void fn_80141240(u16 x, u16 y, u16 w, u16 h);                  /* VIConfigurePan */
void fn_801400C0(void);                                        /* VIInit */
void fn_80141770(BOOL black);                                  /* VISetBlack */
void fn_801415D4(void);                                        /* VIFlush */
void fn_80141704(void* fb);                                    /* VISetNextFrameBuffer */
void fn_8013FD8C(void* cb);                                    /* VISetPreRetraceCallback */
void fn_8013FDD0(void* cb);                                    /* VISetPostRetraceCallback */
u32 fn_801417EC(void);                                         /* VIGetRetraceCount */
BOOL fn_80137BD0(s32 chan, void* cb);                          /* EXISetExiCallback */
void fn_80157CC8(void);                                        /* GXAbortFrame */
void fn_8012F134(void* addr, u32 nBytes);                      /* DCStoreRange */
BOOL fn_80135524(void* buf, int length, int offset);           /* __OSReadROM */

/* ---- data owned by neighbouring split units ---- */
extern s32 lbl_803864DC;                                       /* apploaderPosition */
extern int lbl_803864D8;                                       /* Prepared */
extern char lbl_80263208[];                                    /* "2004/02/01" */
extern char lbl_803857A8;                                      /* "%d" */
extern char lbl_803857B0;                                      /* "%s\n" */

extern u16 lbl_80263218[];                                     /* HankakuToCode */
extern u16 lbl_80263398[];                                     /* Zenkaku2Code */
extern u16 lbl_803857B8;                                       /* FontEncode */
extern OSFontHeader* lbl_803864E0;                             /* FontDataAnsi */
extern OSFontHeader* lbl_803864E4;                             /* FontDataSjis */
extern ParseStringCallback lbl_803864E8;                       /* ParseString */

struct OSFatalParam {
    GXColor fg;
    GXColor bg;
    const char* msg;
};

/* FatalParam and FatalContext are one .bss block in retail (the FatalContext
   label sits 0x10 bytes past FatalParam), so both are reached through the
   single symbol the data unit exports. */
typedef struct {
    struct OSFatalParam param;
    u64 context[0x5C];
} OSFatalState;

extern OSFatalState lbl_802DD5B8;
#define FatalParam lbl_802DD5B8.param
#define FatalContext ((OSContext*)&lbl_802DD5B8.context)

/* ---- functions of this unit ---- */
void __OSGetExecParams(OSExecParams* params);
void __OSBootDolSimple(u32 doloffset, u32 restartCode, void* regionStart, void* regionEnd,
                       BOOL argsUseDefault, s32 argc, char** argv);
void fn_80130C38(u32 doloffset, u32 restartCode, const char** argv);
void fn_801312AC(GXColor fg, GXColor bg, const char* msg);
u16 fn_80131D4C(void);
u32 OSLoadFont(OSFontHeader* fontData, void* tmp);
char* OSGetFontTexel(const char* string, void* image, s32 pos, s32 stride, s32* width);
int fn_8013299C(OSFontHeader* fontData);

/* The OSExec half of this unit was built with the peephole pass off (retail
   keeps the redundant branch chains the pass would fuse); the fn_801312AC/OSFont
   half was not. */
#pragma peephole off

/* ---------------------------------------------------------------- OSExec */

/* .text:0x0 | 0x801306B0 */
void __OSGetExecParams(OSExecParams* params) {
    if (0x80000000 <= (u32)__OSExecParams) {
        memcpy(params, __OSExecParams, sizeof(OSExecParams));
    } else {
        params->valid = FALSE;
    }
}

/* ReadDisc() as the compiler inlined it at three of its five call sites; the
   remaining two call the out-of-line copy, which is the fn_80130638 split unit
   just before this one. Written as a macro so this unit owns no copy. */
static inline void ReadDisc(void* addr, s32 length, s32 offset) {
    DVDCommandBlock block;

    fn_8013E710(&block, addr, length, offset, NULL, 0);
    while (DVDGetCommandBlockStatus(&block)) {
        if (!DVDCheckDisk()) {
            fn_80134818(0);
        }
    }
}

/* .text:0x40 | 0x801306F0 */
s32 fn_801306F0(void) {
    u32* tgcHeader;
    s32 apploaderOffsetInTGC;

    if (lbl_803864DC != 0) {
        return lbl_803864DC;
    }

    if (__OSAppLoaderOffset != 0) {
        tgcHeader = fn_8012EE04(0x40, DOLPHIN_ALIGNMENT);
        ReadDisc(tgcHeader, 0x40, __OSAppLoaderOffset);
        apploaderOffsetInTGC = tgcHeader[14];
        lbl_803864DC = __OSAppLoaderOffset + apploaderOffsetInTGC;
    } else {
        lbl_803864DC = 0x2440;
    }
    return lbl_803864DC;
}

typedef struct {
    char date[16];
    u32 entry;
    u32 size;
    u32 rebootSize;
    u32 reserved2;
} AppLoaderStruct;

static inline BOOL IsStreamEnabled(void) {
    if (DVDGetCurrentDiskID()->streaming) {
        return TRUE;
    }

    return FALSE;
}

static inline void StopStreaming(void) {
    DVDCommandBlock block;

    if (!__OSIsGcam && IsStreamEnabled()) {
        fn_80143ABC(0);
        fn_80143AE8(0);
        fn_8013EA5C(&block, NULL);

        while (DVDGetCommandBlockStatus(&block)) {
            if (!DVDCheckDisk()) {
                fn_80134818(0);
            }
        }

        fn_801437FC(0);
    }
}

static inline AppLoaderStruct* LoadApploader(void) {
    AppLoaderStruct* header;

    header = fn_8012EE04(sizeof(AppLoaderStruct), DOLPHIN_ALIGNMENT);
    fn_80130638(header, sizeof(AppLoaderStruct), fn_801306F0());
    fn_80130638((void*)0x81200000, OSRoundUp32B(header->size), fn_801306F0() + 0x20);
    ICInvalidateRange((void*)0x81200000, OSRoundUp32B(header->size));
    return header;
}

static inline void* LoadDol(const OSExecParams* params, AppLoaderCallback getInterface) {
    appInitCallback appInit;
    appGetNextCallback appGetNext;
    appGetEntryCallback appGetEntry;
    void* addr;
    u32 length;
    u32 offset;
    OSExecParams* paramsWork;

    getInterface(&appInit, &appGetNext, &appGetEntry);
    paramsWork = fn_8012EE04(sizeof(OSExecParams), 1);
    memcpy(paramsWork, params, sizeof(OSExecParams));
    __OSExecParams = paramsWork;
    appInit((void (*)(char*))OSReport);
    OSSetArenaLo(paramsWork);

    while (appGetNext(&addr, &length, &offset) != 0) {
        ReadDisc(addr, length, offset);
    }

    return appGetEntry();
}

static inline BOOL IsNewApploader(AppLoaderStruct* header) {
    return strncmp(header->date, lbl_80263208, 10) > 0 ? TRUE : FALSE;
}

static inline void StartDol(const OSExecParams* params, void* entry) {
    OSExecParams* paramsWork = fn_8012EE04(sizeof(OSExecParams), 1);

    memcpy(paramsWork, params, sizeof(OSExecParams));
    __OSExecParams = paramsWork;
    __PIRegs[9] = 7;

    OSDisableInterrupts();
    fn_801305FC(entry);
}

/* .text:0x104 | 0x801307B4 */
void __OSBootDolSimple(u32 doloffset, u32 restartCode, void* regionStart, void* regionEnd,
                       BOOL argsUseDefault, s32 argc, char** argv) {
    OSExecParams* params;
    void* dolEntry;
    AppLoaderStruct* header;

    OSDisableInterrupts();
    params = fn_8012EE04(sizeof(OSExecParams), 1);
    params->valid = TRUE;
    params->restartCode = restartCode;
    params->regionStart = regionStart;
    params->regionEnd = regionEnd;
    params->argsUseDefault = argsUseDefault;

    if (!argsUseDefault) {
        params->argsAddr = fn_8012EE04(0x2000, 1);
        fn_80130474(params->argsAddr, argc, argv);
    }

    DVDInit();
    fn_8013ED24(TRUE);
    DVDResume();

    lbl_803864D8 = FALSE;

    fn_8013F1D0(fn_801306A4);
    __OSMaskInterrupts(0xFFFFFFE0);
    __OSUnmaskInterrupts(0x400);
    OSEnableInterrupts();

    while (lbl_803864D8 != TRUE) {
        if (!DVDCheckDisk()) {
            fn_80134818(0);
        }
    }

    StopStreaming();

    header = LoadApploader();
    if (IsNewApploader(header)) {
        if (doloffset == 0xFFFFFFFF) {
            doloffset = (fn_801306F0() + 0x20) + header->size;
        }

        params->bootDol = doloffset;
        dolEntry = LoadDol(params, (AppLoaderCallback)header->entry);
        StartDol(params, dolEntry);
    } else {
        *(volatile u32*)0x812FDFF0 = (u32)regionStart;
        *(volatile u32*)0x812FDFEC = (u32)regionEnd;
        *(volatile u8*)0x800030E2 = 1;

        ReadDisc((void*)0x81300000, OSRoundUp32B(header->rebootSize),
                    (fn_801306F0() + 0x20) + header->size);
        ICInvalidateRange((void*)0x81300000, OSRoundUp32B(header->rebootSize));
        OSDisableInterrupts();
        ICFlashInvalidate();
        fn_801305FC((void*)0x81300000);
    }
}

/* .text:0x588 | 0x80130C38 */
void fn_80130C38(u32 doloffset, u32 restartCode, const char** argv) {
    char doloffInString[20];
    s32 argvlen;
    char** argvToPass;
    s32 i;
    void* saveStart;
    void* saveEnd;

    fn_80134600(&saveStart, &saveEnd);
    fn_801F7320(doloffInString, &lbl_803857A8, doloffset);
    argvlen = 0;

    if (argv != 0) {
        while (argv[argvlen] != 0) {
            argvlen++;
        }
    }

    argvlen++;
    argvToPass = fn_8012EE04((argvlen + 1) * 4, 1);
    *argvToPass = doloffInString;

    for (i = 1; i < argvlen; i++) {
        argvToPass[i] = (char*)argv[i - 1];
    }

    __OSBootDolSimple(-1, restartCode, saveStart, saveEnd, FALSE, argvlen, argvToPass);
}

#pragma peephole on
#pragma fp_contract off

/* ---------------------------------------------------------------- fn_801312AC */

static void Halt();

/* .text:0x724 | 0x80130DD4 */
static void ScreenReport(void* xfb, u16 xfbW, u16 xfbH, GXColor yuv, s32 x, s32 y, s32 leading,
                         const char* string) {
    u8* ptr;
    s32 width;
    u32 i;
    u32 j;
    u32 image[72];
    u32 k;
    u32 l;
    u8 Y;
    u32 pixel;
    s32 col;

loop_1:
    if (xfbH - 24 >= y) {
        ptr = (u8*)xfb + ((x + (y * xfbW)) * 2);
        col = x;

        while ((s8)*string != 0) {
            if ((s8)*string == '\n') {
                string++;
                y += leading;
                goto loop_1;
            }

            if (xfbW - 48 < col) {
                y += leading;
                goto loop_1;
            }

            for (i = 0; i < 24; i++) {
                j = (i & 7) + ((i >> 3) * 24);
                image[j + 0] = 0;
                image[j + 8] = 0;
                image[j + 16] = 0;
            }

            string = OSGetFontTexel((char*)string, image, 0, 6, &width);

            for (i = 0; i < 24; i++) {
                j = (i & 7) + ((i >> 3) * 24);

                for (k = 0; k < 24; k++) {
                    l = j + (k & 0xFFFFFFF8);

                    Y = (image[l] >> ((7 - (k & 7)) * 4)) & 0xF;
                    if (Y != 0) {
                        Y = (((yuv.r * (Y * 0xEF)) / 255) / 15) + 0x10;
                        pixel = k + (i * xfbW);
                        ptr[pixel * 2] = Y;

                        if ((col + k) & 1) {
                            ptr[(pixel * 2) - 1] = yuv.g;
                            ptr[(pixel * 2) + 1] = yuv.b;
                        } else {
                            ptr[(pixel * 2) - 1] = yuv.b;
                            ptr[(pixel * 2) + 1] = yuv.g;
                        }
                    }
                }
            }

            ptr += width * 2;
            col += width;
        }
    }
}

/* .text:0xB00 | 0x801311B0 */
static void ConfigureVideo(u16 xfbW, u16 xfbH) {
    GXRenderModeObj mode;
    mode.fbWidth = xfbW;
    mode.efbHeight = 480;
    mode.xfbHeight = xfbH;
    mode.viXOrigin = 40;
    mode.viWidth = 640;
    mode.viHeight = xfbH;

    switch (VIGetTvFormat()) {
    case 2:
    case 0:
        if (__VIRegs[54] & 1) {
            mode.viTVmode = 2;
            mode.viYOrigin = 0;
            mode.xFBmode = 0;
        } else {
            mode.viTVmode = 0;
            mode.viYOrigin = 0;
            mode.xFBmode = 1;
        }
        break;
    case 5:
        mode.viTVmode = 20;
        mode.viYOrigin = 0;
        mode.xFBmode = 1;
        break;
    case 1:
        mode.viTVmode = 4;
        mode.viYOrigin = 47;
        mode.xFBmode = 1;
        break;
    }

    fn_80140A38(&mode);
    fn_80141240(0, 0, 640, 480);
}

/* .text:0xBFC | 0x801312AC */
void fn_801312AC(GXColor fg, GXColor bg, const char* msg) {
    OSFatalState* fp = &lbl_802DD5B8;
    OSBootInfo* bootInfo;
    u32 count;
    OSTime t;

    bootInfo = (OSBootInfo*)OSPhysicalToCached(0);
    OSDisableInterrupts();
    OSDisableScheduler();
    OSClearContext((OSContext*)&fp->context);
    OSSetCurrentContext((OSContext*)&fp->context);
    __OSStopAudioSystem();
    fn_80143ABC(0);
    fn_80143AE8(0);
    fn_801400C0();
    __OSUnmaskInterrupts(0x80);
    fn_80141770(TRUE);
    fn_801415D4();
    fn_8013FD8C(NULL);
    fn_8013FDD0(NULL);
    OSEnableInterrupts();

    count = fn_801417EC();
    do {
    } while ((s32)(fn_801417EC() - count) < 1);

    t = OSGetTime();
    while (!__OSCallResetFunctions(FALSE) && OSGetTime() - t < OSMillisecondsToTicks(1000)) {
    }

    OSDisableInterrupts();
    __OSCallResetFunctions(TRUE);
    fn_80137BD0(0, NULL);
    fn_80137BD0(2, NULL);

    while (!EXILock(0, 1, NULL)) {
        EXISync(0);
        EXIDeselect(0);
        EXIUnlock(0);
    }
    EXIUnlock(0);

    do {
    } while ((__EXIRegs[3] & 1) == 1);

    __OSSetExceptionHandler(8, &OSDefaultExceptionHandler);
    fn_80157CC8();
    OSSetArenaLo((void*)0x81400000);
    OSSetArenaHi(bootInfo->FSTLocation);

    fp->param.fg = fg;
    fp->param.bg = bg;
    fp->param.msg = msg;
    fn_8012F944((u32)&Halt, (u32)OSGetArenaHi());
}

/* .text:0xDD4 | 0x80131484 */
static inline void ScreenClear(void* xfb, u16 xfbW, u16 xfbH, GXColor yuv) {
    int i;
    int j;
    u8* ptr;

    ptr = xfb;
    for (i = 0; i < xfbH; i++) {
        for (j = 0; j < xfbW; j += 2) {
            *ptr++ = yuv.r;
            *ptr++ = yuv.g;
            *ptr++ = yuv.r;
            *ptr++ = yuv.b;
        }
    }
}

static inline GXColor RGB2YUV(GXColor rgb) {
    f32 Y;
    f32 Cb;
    f32 Cr;
    GXColor yuv;

    Y = 0.5f + (16.0f + ((0.098f * (f32)rgb.b) + ((0.257f * (f32)rgb.r) + (0.504f * (f32)rgb.g))));
    Cb = 0.5f + (128.0f + ((0.439f * (f32)rgb.b) + ((-0.148f * (f32)rgb.r) - (0.291f * (f32)rgb.g))));
    Cr = 0.5f + (128.0f + (((0.439f * (f32)rgb.r) - (0.368f * (f32)rgb.g)) - (0.071f * (f32)rgb.b)));

    yuv.r = (Y > 235.0f) ? 235.0f : (Y < 16.0f) ? 16.0f : Y;
    yuv.g = (Cb > 240.0f) ? 240.0f : (Cb < 16.0f) ? 16.0f : Cb;
    yuv.b = (Cr > 240.0f) ? 240.0f : (Cr < 16.0f) ? 16.0f : Cr;
    yuv.a = 0;

    return yuv;
}

static void Halt() {
    u32 count;
    OSFontHeader* fontData;
    void* xfb;
    u32 len;
    struct OSFatalParam* fp = &FatalParam;

    OSEnableInterrupts();
    len = strlen(fp->msg) + 1;
    fp->msg = memmove(fn_8012EE04(len, DOLPHIN_ALIGNMENT), fp->msg, len);

    fontData = fn_8012EE04(0xA1004, DOLPHIN_ALIGNMENT);
    OSLoadFont(fontData, OSGetArenaLo());

    xfb = fn_8012EE04(0x96000, DOLPHIN_ALIGNMENT);
    ScreenClear(xfb, 640, 480, RGB2YUV(fp->bg));
    fn_80141704(xfb);
    ConfigureVideo(640, 480);
    fn_801415D4();

    count = fn_801417EC();
    do {
    } while ((s32)(fn_801417EC() - count) < 2);

    ScreenReport(xfb, 640, 480, RGB2YUV(fp->fg), 48, 100, fontData->leading, fp->msg);
    DCFlushRange(xfb, 0x96000);
    fn_80141770(FALSE);
    fn_801415D4();

    count = fn_801417EC();
    do {
    } while ((s32)(fn_801417EC() - count) < 1);

    OSDisableInterrupts();
    OSReport(&lbl_803857B0, fp->msg);
    PPCHalt();
}

/* ----------------------------------------------------------------- OSFont */

char* fn_80132214(u16 encode, const char* string, OSFontHeader** pfont, int* pfontCode);

/* .text:0x13B4 | 0x80131A64 */
static inline BOOL IsSjisLeadByte(u8 c) {
    return (0x81 <= c && c <= 0x9F) || (0xE0 <= c && c <= 0xFC);
}

static inline BOOL IsSjisTrailByte(u8 c) {
    return (0x40 <= c && c <= 0xFC) && (c != 0x7F);
}

static int GetFontCode(u16 encode, u16 code) {
    if (encode == OS_FONT_ENCODE_SJIS) {
        if (code >= 0x20 && code <= 0xDF) {
            return lbl_80263218[code - 0x20];
        }

        if (code > 0x889E && code <= 0x9872) {
            int i = ((code >> 8) - 0x88) * 188;
            int j = (code & 0xFF);

            if (!IsSjisTrailByte(j)) {
                return 0;
            }

            j -= 0x40;
            if (j >= 0x40) {
                j--;
            }

            return (i + j + 0x2BE);
        }

        if (code >= 0x8140 && code < 0x879E) {
            int i = ((code >> 8) - 0x81) * 188;
            int j = (code & 0xFF);

            if (!IsSjisTrailByte(j)) {
                return 0;
            }

            j -= 0x40;
            if (j >= 0x40) {
                j--;
            }

            return lbl_80263398[i + j];
        }
    } else if (code > 0x20 && code <= 0xFF) {
        return code - 0x20;
    }

    return 0;
}

/* .text:0x1528 | 0x80131BD8 */
static void Decode(u8* s, u8* d) {
    int i;
    int j;
    int k;
    int p;
    int q;
    int r7;
    int r25;
    int cnt;
    int os;
    unsigned int flag;
    unsigned int code;

    os = *(int*)(s + 0x4);
    r7 = *(int*)(s + 0x8);
    r25 = *(int*)(s + 0xC);

    q = 0;
    flag = 0;
    p = 16;

    do {
        if (flag == 0) {
            code = *(u32*)(s + p);
            p += sizeof(u32);
            flag = sizeof(u32) * 8;
        }

        if (code & 0x80000000) {
            d[q++] = s[r25++];
        } else {
            j = s[r7] << 8 | s[r7 + 1];
            r7 += sizeof(u16);

            k = q - (j & 0x0FFF);
            cnt = j >> 12;
            if (cnt == 0) {
                cnt = s[r25++] + 0x12;
            } else {
                cnt += 2;
            }

            for (i = 0; i < cnt; i++, q++, k++) {
                d[q] = d[k - 1];
            }
        }

        code <<= 1;
        flag--;
    } while (q < os);
}

/* .text:0x169C | 0x80131D4C */
u16 fn_80131D4C(void) {
    if (lbl_803857B8 != 0xFFFF) {
        return lbl_803857B8;
    }

    switch (*(int*)OSPhysicalToCached(0xCC)) {
    case VI_NTSC:
        lbl_803857B8 = (__VIRegs[VI_DTV_STAT] & 2) ? OS_FONT_ENCODE_SJIS : OS_FONT_ENCODE_ANSI;
        break;
    case VI_PAL:
    case VI_MPAL:
    case VI_DEBUG:
    case VI_DEBUG_PAL:
    case VI_EURGB60:
    default:
        lbl_803857B8 = OS_FONT_ENCODE_ANSI;
    }

    lbl_803864E8 = (ParseStringCallback)fn_80132214;
    return lbl_803857B8;
}

/* .text:0x1700 | 0x80131DB0 */
static inline u32 GetFontSize(u8* buf) {
    if (buf[0] == 'Y' && buf[1] == 'a' && buf[2] == 'y') {
        return *(u32*)(buf + 0x4);
    }

    return 0;
}

static inline void ReadROM(void* buf, int length, int offset) {
    int len;
    while (length > 0) {
        len = (length <= 0x100) ? length : 0x100;
        length -= len;

        while (!fn_80135524(buf, len, offset)) {
            ;
        }

        offset += len;
        (u8*)buf += len;
    }
}

static u32 ReadFont(void* img, u16 encode, void* fontData) {
    u32 size;
    u32 padding[1];

    if (encode == OS_FONT_ENCODE_SJIS) {
        ReadROM(img, OS_FONT_ROM_SIZE_SJIS, 0x1AFF00);
    } else {
        ReadROM(img, OS_FONT_ROM_SIZE_ANSI, 0x1FCF00);
    }

    size = GetFontSize(img);
    if (size == 0) {
        return 0;
    }

    Decode(img, fontData);
    if (encode == OS_FONT_ENCODE_SJIS) {
        OSFontHeader* font = (OSFontHeader*)fontData;
        int fontCode;
        u8* imageSrc;
        int sheet;
        int numChars;
        int row;
        int column;
        int x;
        int y;
        u8* src;
        u16 imageT[4] = {0x2ABE, 0x003D, 0x003D, 0x003D};

        fontCode = GetFontCode(encode, 0x54);
        sheet = fontCode / (font->sheetColumn * font->sheetRow);
        numChars = fontCode - (sheet * (font->sheetColumn * font->sheetRow));
        row = numChars / font->sheetColumn;
        column = numChars - (row * font->sheetColumn);
        row *= font->cellHeight;
        column *= font->cellWidth;

        imageSrc = (u8*)font + font->sheetImage;
        imageSrc += ((sheet * font->sheetSize) >> 1);

        for (y = 4; y < 8; y++) {
            x = 0;
            src = imageSrc + ((((font->sheetWidth / 8) << 5) / 2) * ((row + y) / 8));
            src += ((column + x) / 8) * 0x10;
            src += ((row + y) % 8) * 2;
            src += ((column + x) % 8) / 4;

            *(u16*)src = imageT[y - 4];
        }
    }

    return size;
}

/* .text:0x1A24 | 0x801320D4 */
u32 OSLoadFont(OSFontHeader* fontData, void* tmp) {
    u16 encode;
    u32 size;

    encode = fn_80131D4C();
    switch (encode) {
    case 0:
        lbl_803864E0 = fontData;
        size = ReadFont(tmp, 0, lbl_803864E0);
        break;
    case 1:
        lbl_803864E4 = fontData;
        size = ReadFont(tmp, 1, lbl_803864E4);
        break;
    case 3:
    case 4:
    case 5:
        lbl_803864E0 = fontData;
        size = ReadFont(tmp, 0, lbl_803864E0);
        if (size != 0) {
            lbl_803864E4 = (OSFontHeader*)((u8*)lbl_803864E0 + size);
            size += ReadFont(tmp, 1, lbl_803864E4);
        }
        break;
    case 2:
    default:
        size = 0;
        break;
    }

    return size;
}

/* .text:0x1B64 | 0x80132214 */
char* fn_80132214(u16 encode, const char* string, OSFontHeader** pfont, int* pfontCode) {
    OSFontHeader* font;
    u16 code = 0;

    switch (encode) {
    case OS_FONT_ENCODE_ANSI:
        font = lbl_803864E0;
        code = *(u8*)string;
        if (code != 0) {
            string++;
        }
        break;
    case OS_FONT_ENCODE_SJIS:
        font = lbl_803864E4;
        code = *(u8*)string;
        if (code == 0) {
            break;
        }
        string++;

        if (IsSjisLeadByte(code) && IsSjisTrailByte(*(u8*)string)) {
            code = (code << 8 | *(u8*)string++);
        }
        break;
    }

    *pfont = font;
    *pfontCode = GetFontCode(encode, code);

    return (char*)string;
}

/* .text:0x1CA0 | 0x80132350 */
char* OSGetFontTexel(const char* string, void* image, s32 pos, s32 stride, s32* width) {
    u16 encode;
    OSFontHeader* font;
    u8* src;
    u8* dst;
    int fontCode;
    int sheet;
    int numChars;
    int row;
    int column;
    int x;
    int y;
    int offsetSrc;
    int offsetDst;
    u8* colorIndex;
    u8* imageSrc;

    encode = fn_80131D4C();
    string = lbl_803864E8(encode, (char*)string, &font, &fontCode);
    colorIndex = &font->c0;

    sheet = fontCode / (font->sheetColumn * font->sheetRow);
    numChars = fontCode - (sheet * (font->sheetColumn * font->sheetRow));
    row = numChars / font->sheetColumn;
    column = numChars - (row * font->sheetColumn);
    row *= font->cellHeight;
    column *= font->cellWidth;

    imageSrc = (u8*)font + font->sheetImage;
    imageSrc += ((sheet * font->sheetSize) >> 1);

    for (y = 0; y < font->cellHeight; y++) {
        for (x = 0; x < font->cellWidth; x++) {
            src = imageSrc + (((font->sheetWidth / 8) * 32) / 2) * ((row + y) / 8);
            src += ((column + x) / 8) * 16;
            src += ((row + y) % 8) * 2;
            src += ((column + x) % 8) / 4;

            offsetSrc = (column + x) % 4;

            dst = (u8*)image + ((y / 8) * (((stride * 4) / 8) * 32));
            dst += (((pos + x) / 8) * 32);
            dst += ((y % 8) * 4);
            dst += ((pos + x) % 8) / 2;

            offsetDst = (pos + x) % 2;

            *dst |= colorIndex[*src >> (6 - (offsetSrc * 2)) & 3] & ((offsetDst != 0) ? 0x0F : 0xF0);
        }
    }

    if (width != 0) {
        *width = ((u8*)font + font->widthTable)[fontCode];
    }

    return (char*)string;
}

/* .text:0x1F40 | 0x801325F0 */
static void ExpandFontSheet(OSFontHeader* font, u8* src, u8* dst) {
    int i;
    u8* colorIndex = &font->c0;

    if (font->sheetFormat == GX_TF_I4) {
        for (i = (s32)(font->sheetFullSize) / 2 - 1; i >= 0; i--) {
            dst[i * 2 + 0] = colorIndex[src[i] >> 6 & 3] & 0xF0 | colorIndex[src[i] >> 4 & 3] & 0x0F;
            dst[i * 2 + 1] = colorIndex[src[i] >> 2 & 3] & 0xF0 | colorIndex[src[i] >> 0 & 3] & 0x0F;
        }
    } else if (font->sheetFormat == GX_TF_IA4) {
        for (i = (s32)(font->sheetFullSize) / 4 - 1; i >= 0; i--) {
            dst[i * 4 + 0] = colorIndex[src[i] >> 6 & 3];
            dst[i * 4 + 1] = colorIndex[src[i] >> 4 & 3];
            dst[i * 4 + 2] = colorIndex[src[i] >> 2 & 3];
            dst[i * 4 + 3] = colorIndex[src[i] >> 0 & 3];
        }
    }

    fn_8012F134(dst, font->sheetFullSize);
}

/* .text:0x22EC | 0x8013299C */
int fn_8013299C(OSFontHeader* fontData) {
    u16 encode;
    u32 size;
    void* tmp;
    u8* img;

    encode = fn_80131D4C();
    switch (encode) {
    case 0:
        tmp = (void*)((u8*)fontData + 0x1D120);
        lbl_803864E0 = fontData;
        size = ReadFont(tmp, 0, lbl_803864E0);
        if (size == 0) {
            return 0;
        }

        img = (u8*)lbl_803864E0 + lbl_803864E0->sheetImage;
        lbl_803864E0->sheetImage = OSRoundUp32B(lbl_803864E0->sheetImage);
        ExpandFontSheet(lbl_803864E0, img, (u8*)lbl_803864E0 + lbl_803864E0->sheetImage);
        break;
    case 1:
        tmp = (void*)((u8*)fontData + 0xD3F00);
        lbl_803864E4 = fontData;
        size = ReadFont(tmp, 1, lbl_803864E4);
        if (size == 0) {
            return 0;
        }

        img = (u8*)lbl_803864E4 + lbl_803864E4->sheetImage;
        lbl_803864E4->sheetImage = OSRoundUp32B(lbl_803864E4->sheetImage);
        ExpandFontSheet(lbl_803864E4, img, (u8*)lbl_803864E4 + lbl_803864E4->sheetImage);
        break;
    case 3:
    case 4:
    case 5:
        tmp = (void*)((u8*)fontData + 0xF4020);
        lbl_803864E0 = fontData;
        size = ReadFont(tmp, 0, lbl_803864E0);
        if (size == 0) {
            return 0;
        }

        img = (u8*)lbl_803864E0 + lbl_803864E0->sheetImage;
        lbl_803864E0->sheetImage = OSRoundUp32B(lbl_803864E0->sheetImage);
        ExpandFontSheet(lbl_803864E0, img, (u8*)lbl_803864E0 + lbl_803864E0->sheetImage);

        lbl_803864E4 = (OSFontHeader*)((u8*)lbl_803864E0 + 0x20120);
        size = ReadFont(tmp, 1, lbl_803864E4);
        if (size == 0) {
            return 0;
        }

        img = (u8*)lbl_803864E4 + lbl_803864E4->sheetImage;
        lbl_803864E4->sheetImage = OSRoundUp32B(lbl_803864E4->sheetImage);
        ExpandFontSheet(lbl_803864E4, img, (u8*)lbl_803864E4 + lbl_803864E4->sheetImage);
        break;
    case 2:
    default:
        break;
    }

    return 1;
}
