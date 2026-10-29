/*
 * GF7E01 -- retail .text 0x80141CEC..0x80144028 (0x233C bytes, 41 functions)
 *
 * This is the tail of the Dolphin SDK PAD library, the whole of the AI library
 * and the first function of the AR library, exactly as the linker laid them
 * out in this build.  dtk's carve had split it into 30 units; joining them
 * restores the file-wide allocation context the compiler saw.
 *
 * Object boundaries inside the range (measured by the data each object owns):
 *
 *   0x80141CEC  pad.o   (UpdateOrigin .. __PADDisableRecalibration)
 *   0x80143700  ai.o    (AIRegisterDMACallback .. __AI_SRC_INIT)
 *   0x80143FE4  ar.o    (ARRegisterDMACallback)
 *
 * Retail order (address, split symbol, source name):
 *
 *   0x80141CEC  fn_80141CEC  UpdateOrigin
 *   0x80141E90  fn_80141E90  PADOriginCallback
 *   0x80141F54  fn_80141F54  PADOriginUpdateCallback
 *   0x80142020  fn_80142020  PADProbeCallback
 *   0x801420F8  fn_801420F8  PADTypeAndStatusCallback
 *   0x80142424  fn_80142424  PADReceiveCheckCallback
 *   0x80142564  fn_80142564  PADReset
 *   0x80142674  fn_80142674  PADRecalibrate
 *   0x80142788  fn_80142788  PADInit
 *   0x801428D8  fn_801428D8  PADRead
 *   0x80142BD8  fn_80142BD8  PADControlAllMotors
 *   0x80142CA4  fn_80142CA4  PADControlMotor
 *   0x80142D5C  fn_80142D5C  PADSetSpec
 *   0x80142DBC  fn_80142DBC  SPEC0_MakeStatus            (static)
 *   0x80142F30  fn_80142F30  SPEC1_MakeStatus            (static)
 *   0x801430A4  fn_801430A4  SPEC2_MakeStatus            (static)
 *   0x80143514  fn_80143514  OnReset                     (static)
 *   0x801435D0  fn_801435D0  SamplingHandler             (static)
 *   0x80143630  fn_80143630  PADSetSamplingCallback
 *   0x80143684  __PADDisableRecalibration
 *   0x80143700  fn_80143700  AIRegisterDMACallback
 *   0x80143744  fn_80143744  AIInitDMA
 *   0x801437CC  fn_801437CC  AIGetDMAEnableFlag
 *   0x801437DC  fn_801437DC  AIStartDMA
 *   0x801437F4  fn_801437F4  AICheckInit
 *   0x801437FC  fn_801437FC  AISetStreamPlayState
 *   0x801438D4  fn_801438D4  AIGetStreamPlayState
 *   0x801438E4  fn_801438E4  AISetDSPSampleRate
 *   0x801439C4  fn_801439C4  AIGetDSPSampleRate
 *   0x801439D8  fn_801439D8  __AI_set_stream_sample_rate  (static)
 *   0x80143AAC  fn_80143AAC  AIGetStreamSampleRate
 *   0x80143ABC  fn_80143ABC  AISetStreamVolLeft
 *   0x80143AD8  fn_80143AD8  AIGetStreamVolLeft
 *   0x80143AE8  fn_80143AE8  AISetStreamVolRight
 *   0x80143B04  fn_80143B04  AIGetStreamVolRight
 *   0x80143B14  fn_80143B14  AIInit
 *   0x80143C80  fn_80143C80  __AISHandler
 *   0x80143CFC  fn_80143CFC  __AIDHandler
 *   0x80143DA8  fn_80143DA8  __AICallbackStackSwitch
 *   0x80143E00  fn_80143E00  __AI_SRC_INIT
 *   0x80143FE4  fn_80143FE4  ARRegisterDMACallback
 *
 * Functions of these three files that the linker dropped as unreferenced have
 * no address in retail, so they are not defined here: PADEnable and PADDisable
 * (inlined at every call site), DoReset (expanded at every call site),
 * PADSetSamplingRate, PADGetSpec, ClampS8/ClampU8 (inlined into SPEC2),
 * PADGetType, PADSync, PADSetAnalogMode, __PADDisableXPatch, __PADDisableRumble,
 * PADIsBarrel; AIStopDMA, AIGetDMABytesLeft, AIGetDMAStartAddr, AIGetDMALength,
 * AIGetStreamSampleCount, AIResetStreamSampleCount, AISetStreamTrigger,
 * AIGetStreamTrigger, AISetStreamSampleRate, __AI_DEBUG_set_stream_sample_rate,
 * AIReset, __ai_src_get_time (all of ai.c after __AI_SRC_INIT).
 *
 * Measured facts that this file depends on (see the playbook):
 *   - PADEnable/PADDisable are `static inline`; the shipped build inlined them
 *     and dropped the out-of-line copies.
 *   - DoReset() must be a real `static inline` function, not a macro.  The
 *     inliner allocates slots for the locals of the callee it expands, and that
 *     is the only thing that puts PADEnable's `u32 data[2]` at r1+0x1C (a macro
 *     leaves it at r1+0x18, costing one word in PADOriginCallback,
 *     PADProbeCallback and PADTypeAndStatusCallback).
 *   - PADReset and PADRecalibrate, on the other hand, must keep the DoReset
 *     expansion written out at their call sites: if they contain a plain
 *     DoReset() call they are small enough for mwcc to inline them into
 *     PADInit, PADRead and OnReset, which grows those three by 50-60 words.
 *     Retail keeps `bl fn_80142564` / `bl fn_80142674`.
 *   - Type[4], Origin[4] and CmdProbeDevice[4] must be file-scope statics of
 *     this TU (pad.c owns that .bss run).  Only then does mwcc fold Origin into
 *     a live Type base in PADTypeAndStatusCallback -- which is why every
 *     DoReset() there clears dev+0x10 -- and only then do the memset bases and
 *     the SDA offsets match.  This is the unit's only data: .bss
 *     0x802DE8F0..0x802DE940.
 *   - The types are the shipped dolphin/types.h ones (s32/u32 are `signed
 *     long`/`unsigned long`); mwcc colours callee-saved registers differently
 *     for plain `int`, which breaks PADInit and PADRead.
 *   - __AICallbackStackSwitch is `asm void` in the shipped ai.c (it switches
 *     r1); the block below is the SDK text verbatim and is byte-exact.
 *
 * Measurement (GC/1.2.5n, -O4,p, against the retail .text assembled from the
 * dtk per-function .s files): .text 0x233C/0x233C, 40 of 41 functions
 * byte-exact, 2250/2255 words.  The single residual is PADControlAllMotors,
 * where the 0x80000000 loop constant and (fixed & 0x20) occupy r31/r30 here
 * and r30/r31 in retail (5 words, callee-saved colouring only).
 */

typedef signed char s8;
typedef unsigned char u8;
typedef signed short int s16;
typedef unsigned short int u16;
typedef signed long s32;
typedef unsigned long u32;
typedef signed long long int s64;
typedef unsigned long long int u64;
typedef float f32;
typedef double f64;
typedef int BOOL;
typedef s64 OSTime;

#define FALSE 0
#define TRUE 1
#define NULL ((void*)0)

#define AT_ADDRESS(addr) : (addr)
#define offsetof(type, member) ((u32) & ((type*)0)->member)

/* ---- dolphin/hw_regs.h, dolphin/os.h (subset) ---- */
volatile u16 __DSPRegs[]     AT_ADDRESS(0xCC005000);
volatile u32 __AIRegs[8]     AT_ADDRESS(0xCC006C00);
volatile u16 __OSWirelessPadFixMode AT_ADDRESS(0x800030E0);
volatile u8  __gUnknown800030E3     AT_ADDRESS(0x800030E3);
u32 __OSBusClock             AT_ADDRESS(0x800000F8);

#define OS_BUS_CLOCK   __OSBusClock
#define OS_TIMER_CLOCK (OS_BUS_CLOCK/4)
#define OSNanosecondsToTicks(nsec) (((nsec) * (OS_TIMER_CLOCK / 125000)) / 8000)

#define ASSERTLINE(line, cond)          (void)0
#define ASSERTMSGLINE(line, cond, msg)  (void)0
#define ASSERTMSGLINEV(line, cond, ...) (void)0

#define OLD_SET_REG_FIELD(line, reg, size, shift, val)                           \
    do {                                                                         \
        (reg) = ((u32)(reg) & ~(((1 << (size)) - 1) << (shift)))                 \
                | ((u32)(val) << (shift));                                       \
    } while (0)

#define GET_REG_FIELD(reg, size, shift) ((int)((reg) >> (shift)) & ((1 << (size)) - 1))

/* ---- dolphin/os.h, dolphin/os/OSContext.h ---- */
typedef struct OSThread OSThread;

typedef struct OSContext {
    /* 0x000 */ u32 gpr[32];
    /* 0x080 */ u32 cr;
    /* 0x084 */ u32 lr;
    /* 0x088 */ u32 ctr;
    /* 0x08C */ u32 xer;
    /* 0x090 */ f64 fpr[32];
    /* 0x190 */ u32 fpscr_pad;
    /* 0x194 */ u32 fpscr;
    /* 0x198 */ u32 srr0;
    /* 0x19C */ u32 srr1;
    /* 0x1A0 */ u16 mode;
    /* 0x1A2 */ u16 state;
    /* 0x1A4 */ u32 gqr[8];
    /* 0x1C4 */ u32 psf_pad;
    /* 0x1C8 */ f64 psf[32];
} OSContext;

typedef struct OSResetFunctionInfo {
    /* 0x00 */ BOOL (*func)(BOOL);
    /* 0x04 */ u32 priority;
    /* 0x08 */ struct OSResetFunctionInfo* next;
    /* 0x0C */ struct OSResetFunctionInfo* prev;
} OSResetFunctionInfo;

/* ---- dolphin/pad.h ---- */
#define PAD_SPEC_0 0
#define PAD_SPEC_1 1
#define PAD_SPEC_2 2
#define PAD_SPEC_3 3
#define PAD_SPEC_4 4
#define PAD_SPEC_5 5

#define PAD_MOTOR_STOP      0
#define PAD_MOTOR_RUMBLE    1
#define PAD_MOTOR_STOP_HARD 2

#define PAD_CHAN0_BIT 0x80000000
#define PAD_CHAN1_BIT 0x40000000
#define PAD_CHAN2_BIT 0x20000000
#define PAD_CHAN3_BIT 0x10000000

#define PAD_BUTTON_LEFT  (1 << 0)
#define PAD_BUTTON_RIGHT (1 << 1)
#define PAD_BUTTON_DOWN  (1 << 2)
#define PAD_BUTTON_UP    (1 << 3)
#define PAD_TRIGGER_Z    (1 << 4)
#define PAD_TRIGGER_R    (1 << 5)
#define PAD_TRIGGER_L    (1 << 6)
#define PAD_BUTTON_A     (1 << 8)
#define PAD_BUTTON_B     (1 << 9)
#define PAD_BUTTON_X     (1 << 10)
#define PAD_BUTTON_Y     (1 << 11)
#define PAD_BUTTON_MENU  (1 << 12)
#define PAD_BUTTON_START (1 << 12)

#define PAD_ERR_NONE           0
#define PAD_ERR_NO_CONTROLLER -1
#define PAD_ERR_NOT_READY     -2
#define PAD_ERR_TRANSFER      -3

typedef struct PADStatus {
    /* 0x00 */ u16 button;
    /* 0x02 */ s8 stickX;
    /* 0x03 */ s8 stickY;
    /* 0x04 */ s8 substickX;
    /* 0x05 */ s8 substickY;
    /* 0x06 */ u8 triggerLeft;
    /* 0x07 */ u8 triggerRight;
    /* 0x08 */ u8 analogA;
    /* 0x09 */ u8 analogB;
    /* 0x0A */ s8 err;
} PADStatus;

typedef void (*PADSamplingCallback)(void);
typedef void (*SPECCallback)(s32 chan, PADStatus* status, u32* data);

/* ---- dolphin/si.h ---- */
#define SI_MAX_CHAN 4

#define SI_ERROR_UNDER_RUN  0x0001
#define SI_ERROR_OVER_RUN   0x0002
#define SI_ERROR_COLLISION  0x0004
#define SI_ERROR_NO_RESPONSE 0x0008

#define SI_TYPE_MASK 0x18000000u
#define SI_TYPE_GC   0x08000000u

#define SI_GC_WIRELESS       0x80000000
#define SI_GC_NOMOTOR        0x20000000
#define SI_GC_STANDARD       0x01000000
#define SI_WIRELESS_RECEIVED 0x40000000
#define SI_WIRELESS_IR       0x04000000
#define SI_WIRELESS_FIX_ID   0x00100000
#define SI_WIRELESS_LITE     0x00040000
#define SI_WIRELESS_CONT_MASK 0x00080000
#define SI_WIRELESS_CONT     0x00000000
#define SI_GC_CONTROLLER     (SI_TYPE_GC | SI_GC_STANDARD)

typedef void (*SICallback)(s32 chan, u32 sr, OSContext* context);
typedef void (*SITypeCallback)(s32 chan, u32 type);
typedef s16 __OSInterrupt;
typedef void (*__OSInterruptHandler)(__OSInterrupt interrupt, OSContext* context);

/* ---- dolphin/ai.h / dolphin/ar.h ---- */
#define AI_STREAM_START 1
#define AI_STREAM_STOP  0
#define AI_SAMPLERATE_32KHZ 0
#define AI_SAMPLERATE_48KHZ 1

typedef void (*AISCallback)(u32 count);
typedef void (*AIDCallback)(void);
typedef void (*ARQCallback)(u32 pointerToARQRequest);

/* ------------------------------------------------------------------ */
/* data owned by neighbouring split units                              */
/* ------------------------------------------------------------------ */
extern const char* lbl_80385830;   /* __PADVersion   */
extern s32 lbl_80385834;           /* ResettingChan  */
extern u32 lbl_80385838;           /* XPatchBits     */
extern u32 lbl_8038583C;           /* AnalogMode     */
extern u32 lbl_80385840;           /* Spec           */
extern SPECCallback lbl_80385844;  /* MakeStatus     */
extern u32 lbl_80385848;           /* CmdReadOrigin  */
extern u32 lbl_8038584C;           /* CmdCalibrate   */
extern const char* lbl_80385850;   /* __AIVersion    */
extern u32 lbl_80386578;           /* __PADFixBits   */

extern BOOL lbl_803866C8;          /* Initialized    */
extern u32 lbl_803866CC;           /* EnabledBits    */
extern u32 lbl_803866D0;           /* ResettingBits  */
extern u32 lbl_803866D4;           /* RecalibrateBits*/
extern u32 lbl_803866D8;           /* WaitingBits    */
extern u32 lbl_803866DC;           /* CheckingBits   */
extern u32 lbl_803866E0;           /* PendingBits    */
extern u32 lbl_803866E4;           /* BarrelBits     */
extern PADSamplingCallback lbl_803866E8; /* SamplingCallback */
extern BOOL lbl_803866EC;          /* recalibrated   */
extern u32 __PADSpec;              /* __PADSpec      */

extern AISCallback lbl_803866F8;   /* __AIS_Callback  */
extern AIDCallback lbl_803866FC;   /* __AID_Callback  */
extern u8* lbl_80386700;           /* __CallbackStack */
extern u8* lbl_80386704;           /* __OldStack      */
extern BOOL lbl_80386708;          /* __AI_init_flag  */
extern BOOL lbl_8038670C;          /* __AID_Active    */
extern OSTime lbl_80386710;        /* bound_32KHz     */
extern OSTime lbl_80386718;        /* bound_48KHz     */
extern OSTime lbl_80386720;        /* min_wait        */
extern OSTime lbl_80386728;        /* max_wait        */
extern OSTime lbl_80386730;        /* buffer          */
extern ARQCallback lbl_80386738;   /* __AR_Callback   */

/*
 * pad.c keeps the device tables in one .bss run: Type[4] at 0x802DE8F0,
 * Origin[4] at 0x802DE900 and CmdProbeDevice[4] at 0x802DE930.  PADInit,
 * PADTypeAndStatusCallback and SPEC2_MakeStatus reach Origin/CmdProbeDevice
 * through that base; every other function uses the Origin symbol itself.
 */
typedef struct {
    u32 Ty[4];
    PADStatus Orig[4];
    u32 CmdProbe[4];
} PADDeviceTables;

/* pad.c's device tables: Type[4] at 0x802DE8F0, Origin[4] at 0x802DE900 and
 * CmdProbeDevice[4] at 0x802DE930 (the .bss run this object owns). */
static u32 lbl_802DE8F0[4];
static PADStatus lbl_802DE900[4];
static u32 lbl_802DE930[4];

#define Type           lbl_802DE8F0
#define Origin         lbl_802DE900
#define CmdProbeDevice lbl_802DE930
extern OSResetFunctionInfo lbl_80264CB8;

#define __PADVersion    lbl_80385830
#define ResettingChan   lbl_80385834
#define XPatchBits      lbl_80385838
#define AnalogMode      lbl_8038583C
#define Spec            lbl_80385840
#define MakeStatus      lbl_80385844
#define CmdReadOrigin   lbl_80385848
#define CmdCalibrate    lbl_8038584C
#define __AIVersion     lbl_80385850
#define __PADFixBits    lbl_80386578

#define Initialized     lbl_803866C8
#define EnabledBits     lbl_803866CC
#define ResettingBits   lbl_803866D0
#define RecalibrateBits lbl_803866D4
#define WaitingBits     lbl_803866D8
#define CheckingBits    lbl_803866DC
#define PendingBits     lbl_803866E0
#define BarrelBits      lbl_803866E4
#define SamplingCallback lbl_803866E8
#define recalibrated    lbl_803866EC

#define __AIS_Callback  lbl_803866F8
#define __AID_Callback  lbl_803866FC
#define __CallbackStack lbl_80386700
#define __OldStack      lbl_80386704
#define __AI_init_flag  lbl_80386708
#define __AID_Active    lbl_8038670C
#define bound_32KHz     lbl_80386710
#define bound_48KHz     lbl_80386718
#define min_wait        lbl_80386720
#define max_wait        lbl_80386728
#define buffer          lbl_80386730
#define __AR_Callback   lbl_80386738

#define ResetFunctionInfo lbl_80264CB8

/* ------------------------------------------------------------------ */
/* OS / SI / AR entry points owned by other split units                */
/* (the split's fn_ names for these are mapped below)                  */
/* ------------------------------------------------------------------ */
extern BOOL OSDisableInterrupts(void);
extern void OSRestoreInterrupts(BOOL level);
extern void OSRegisterVersion(const char* version);
extern OSTime OSGetTime(void);
extern void OSRegisterResetFunction(OSResetFunctionInfo* info);
extern void* memset(void* dst, int val, u32 n);
extern void OSClearContext(OSContext* context);
extern void OSSetCurrentContext(OSContext* context);
extern __OSInterruptHandler __OSSetInterruptHandler(s16 interrupt, __OSInterruptHandler handler);
extern void __OSUnmaskInterrupts(u32 mask);

extern u32 SIGetType(s32 chan);
extern BOOL SIGetResponse(s32 chan, void* data);
extern void SISetCommand(s32 chan, u32 command);
extern u32 SIEnablePolling(u32 poll);
extern u32 SIDisablePolling(u32 poll);
extern void SIGetTypeAsync(s32 chan, SITypeCallback callback);
extern BOOL SITransfer(s32 chan, void* output, u32 outputBytes, void* input, u32 inputBytes,
                       SICallback callback, OSTime delay);
extern void SITransferCommands(void);
extern u32 SIGetStatus(s32 chan);
extern BOOL SIIsChanBusy(s32 chan);
extern void SIRefreshSamplingRate(void);
extern void OSSetWirelessID(s32 chan, u16 id);

#define SIGetResponse             fn_8013A290
#define SISetCommand              fn_8013A024
#define SIEnablePolling           fn_8013A0B4
#define SIDisablePolling          fn_8013A150
#define SIGetTypeAsync            fn_8013A9A8
#define SITransferCommands        fn_8013A038
#define SIIsChanBusy              fn_80139414
#define SIGetStatus               fn_80139FA8
#define SIRefreshSamplingRate     fn_8013ABC8
#define OSSetWirelessID           fn_80135970
#define SIBusy                    fn_801393F4
#define SIRegisterPollingHandler  fn_80139B28
#define SIUnregisterPollingHandler fn_80139BF4
#define __shr2i                   fn_801F0104

/* ------------------------------------------------------------------ */
/* retail symbol names                                                 */
/* ------------------------------------------------------------------ */
#define UpdateOrigin fn_80141CEC
#define PADOriginCallback fn_80141E90
#define PADOriginUpdateCallback fn_80141F54
#define PADProbeCallback fn_80142020
#define PADTypeAndStatusCallback fn_801420F8
#define PADReceiveCheckCallback fn_80142424
#define PADReset fn_80142564
#define PADRecalibrate fn_80142674
#define PADInit fn_80142788
#define PADRead fn_801428D8
#define PADControlAllMotors fn_80142BD8
#define PADControlMotor fn_80142CA4
#define PADSetSpec fn_80142D5C
#define SPEC0_MakeStatus fn_80142DBC
#define SPEC1_MakeStatus fn_80142F30
#define SPEC2_MakeStatus fn_801430A4
#define OnReset fn_80143514
#define SamplingHandler fn_801435D0
#define PADSetSamplingCallback fn_80143630

#define AIRegisterDMACallback fn_80143700
#define AIInitDMA fn_80143744
#define AIGetDMAEnableFlag fn_801437CC
#define AIStartDMA fn_801437DC
#define AICheckInit fn_801437F4
#define AISetStreamPlayState fn_801437FC
#define AIGetStreamPlayState fn_801438D4
#define AISetDSPSampleRate fn_801438E4
#define AIGetDSPSampleRate fn_801439C4
#define __AI_set_stream_sample_rate fn_801439D8
#define AIGetStreamSampleRate fn_80143AAC
#define AISetStreamVolLeft fn_80143ABC
#define AIGetStreamVolLeft fn_80143AD8
#define AISetStreamVolRight fn_80143AE8
#define AIGetStreamVolRight fn_80143B04
#define AIInit fn_80143B14
#define __AISHandler fn_80143C80
#define __AIDHandler fn_80143CFC
#define __AICallbackStackSwitch fn_80143DA8
#define __AI_SRC_INIT fn_80143E00

#define ARRegisterDMACallback fn_80143FE4

/* ================================================================== */
/* prototypes (the shipped file declares every function up front, and   */
/* DoReset() is expanded before the callbacks it names are defined)     */
/* ================================================================== */
static void UpdateOrigin(s32 chan);
static inline void PADEnable(s32 chan);
static inline void PADDisable(s32 chan);
static void PADOriginCallback(s32 chan, u32 error, OSContext* context);
static void PADOriginUpdateCallback(s32 chan, u32 error, OSContext* context);
static void PADProbeCallback(s32 chan, u32 error, OSContext* context);
static void PADTypeAndStatusCallback(s32 chan, u32 type);
static void PADReceiveCheckCallback(s32 chan, u32 type);
int PADReset(u32 mask);
BOOL PADRecalibrate(u32 mask);
BOOL PADInit(void);
u32 PADRead(PADStatus* status);
void PADControlAllMotors(const u32* commandArray);
void PADControlMotor(s32 chan, u32 command);
void PADSetSpec(u32 spec);
static void SPEC0_MakeStatus(s32 chan, PADStatus* status, u32 data[2]);
static void SPEC1_MakeStatus(s32 chan, PADStatus* status, u32 data[2]);
static void SPEC2_MakeStatus(s32 chan, PADStatus* status, u32 data[2]);
static BOOL OnReset(BOOL final);
static void SamplingHandler(__OSInterrupt interrupt, OSContext* context);
PADSamplingCallback PADSetSamplingCallback(PADSamplingCallback callback);
BOOL __PADDisableRecalibration(BOOL disable);
BOOL SIRegisterPollingHandler(__OSInterruptHandler handler);
BOOL SIUnregisterPollingHandler(__OSInterruptHandler handler);

AIDCallback AIRegisterDMACallback(AIDCallback callback);
void AIInitDMA(u32 start_addr, u32 length);
BOOL AIGetDMAEnableFlag(void);
void AIStartDMA(void);
BOOL AICheckInit(void);
void AISetStreamPlayState(u32 state);
u32 AIGetStreamPlayState(void);
void AISetDSPSampleRate(u32 rate);
u32 AIGetDSPSampleRate(void);
static void __AI_set_stream_sample_rate(u32 rate);
u32 AIGetStreamSampleRate(void);
void AISetStreamVolLeft(u8 vol);
u8 AIGetStreamVolLeft(void);
void AISetStreamVolRight(u8 vol);
u8 AIGetStreamVolRight(void);
void AIInit(u8* stack);
static void __AISHandler(__OSInterrupt interrupt, OSContext* context);
static void __AIDHandler(__OSInterrupt interrupt, OSContext* context);
static asm void __AICallbackStackSwitch(register void* cb);
void __AI_SRC_INIT(void);

ARQCallback ARRegisterDMACallback(ARQCallback callback);

/* ================================================================== */
/* pad.c                                                              */
/* ================================================================== */

/*
 * The origin table DoReset() clears is reached from whichever base the
 * enclosing function already holds, so the array is named by the caller and
 * DoReset cannot be an out-of-line function.
 */
static inline void DoReset(void) {
    u32 chanBit;

    ResettingChan = __cntlzw(ResettingBits);
    if (ResettingChan != 32) {
        chanBit = (PAD_CHAN0_BIT >> ResettingChan);
        ResettingBits &= ~chanBit;
        memset(&Origin[ResettingChan], 0, sizeof(PADStatus));
        SIGetTypeAsync(ResettingChan, PADTypeAndStatusCallback);
    }
}

static void UpdateOrigin(s32 chan) {
    PADStatus* origin;
    u32 chanBit = PAD_CHAN0_BIT >> chan;

    origin = &Origin[chan];
    switch (AnalogMode & 0x00000700u) {
    case 0x00000000u:
    case 0x00000500u:
    case 0x00000600u:
    case 0x00000700u:
        origin->triggerLeft &= ~15;
        origin->triggerRight &= ~15;
        origin->analogA &= ~15;
        origin->analogB &= ~15;
        break;
    case 0x00000100u:
        origin->substickX &= ~15;
        origin->substickY &= ~15;
        origin->analogA &= ~15;
        origin->analogB &= ~15;
        break;
    case 0x00000200u:
        origin->substickX &= ~15;
        origin->substickY &= ~15;
        origin->triggerLeft &= ~15;
        origin->triggerRight &= ~15;
        break;
    case 0x00000300u:
        break;
    case 0x00000400u:
        break;
    }

    origin->stickX -= 128;
    origin->stickY -= 128;
    origin->substickX -= 128;
    origin->substickY -= 128;

    if (XPatchBits & chanBit) {
        if (64 < origin->stickX && (SIGetType(chan) & 0xFFFF0000) == SI_GC_CONTROLLER) {
            origin->stickX = 0;
        }
    }
}

static inline void PADEnable(s32 chan) {
    u32 cmd;
    u32 chanBit;
    u32 data[2];

    chanBit = PAD_CHAN0_BIT >> chan;
    EnabledBits |= chanBit;
    SIGetResponse(chan, &data);
    cmd = (AnalogMode | 0x400000);
    SISetCommand(chan, cmd);
    SIEnablePolling(EnabledBits);
}

static inline void PADDisable(s32 chan) {
    BOOL enabled;
    u32 chanBit;

    enabled = OSDisableInterrupts();
    chanBit = PAD_CHAN0_BIT >> chan;
    SIDisablePolling(chanBit);
    EnabledBits &= ~chanBit;
    WaitingBits &= ~chanBit;
    CheckingBits &= ~chanBit;
    PendingBits &= ~chanBit;
    BarrelBits &= ~chanBit;
    OSSetWirelessID(chan, 0);
    OSRestoreInterrupts(enabled);
}

static void PADOriginCallback(s32 chan, u32 error, OSContext* context) {
    if (!(error & (SI_ERROR_UNDER_RUN | SI_ERROR_OVER_RUN | SI_ERROR_NO_RESPONSE | SI_ERROR_COLLISION))) {
        UpdateOrigin(ResettingChan);
        PADEnable(ResettingChan);
    }

    DoReset();
}

static void PADOriginUpdateCallback(s32 chan, u32 error, OSContext* context) {
    if (!(EnabledBits & (PAD_CHAN0_BIT >> chan)))
        return;
    if (!(error & (SI_ERROR_UNDER_RUN | SI_ERROR_OVER_RUN | SI_ERROR_NO_RESPONSE | SI_ERROR_COLLISION)))
        UpdateOrigin(chan);
    if (error & SI_ERROR_NO_RESPONSE) {
        PADDisable(chan);
    }
}

static void PADProbeCallback(s32 chan, u32 error, OSContext* context) {
    if (!(error & (SI_ERROR_UNDER_RUN | SI_ERROR_OVER_RUN | SI_ERROR_NO_RESPONSE | SI_ERROR_COLLISION))) {
        PADEnable(ResettingChan);
        WaitingBits |= PAD_CHAN0_BIT >> ResettingChan;
    }

    DoReset();
}

static void PADTypeAndStatusCallback(s32 chan, u32 type) {
    u32 chanBit;
    u32 recalibrate;
    BOOL rc = TRUE;
    u32 error;

    chanBit = PAD_CHAN0_BIT >> ResettingChan;
    error = type & 0xFF;

    recalibrate = RecalibrateBits & chanBit;
    RecalibrateBits &= ~chanBit;

    if (error & (SI_ERROR_UNDER_RUN | SI_ERROR_OVER_RUN | SI_ERROR_NO_RESPONSE | SI_ERROR_COLLISION)) {
        DoReset();
        return;
    }

    type &= ~0xFF;
    Type[ResettingChan] = type;

    if ((type & SI_TYPE_MASK) != SI_TYPE_GC || !(type & SI_GC_STANDARD)) {
        DoReset();
        return;
    }

    if (Spec < PAD_SPEC_2) {
        PADEnable(ResettingChan);
        DoReset();
        return;
    }

    if (!(type & SI_GC_WIRELESS) || (type & SI_WIRELESS_IR)) {
        if (recalibrate) {
            rc = SITransfer(ResettingChan, &CmdCalibrate, 3, &Origin[ResettingChan], 10,
                            PADOriginCallback, 0);
        } else {
            rc = SITransfer(ResettingChan, &CmdReadOrigin, 1, &Origin[ResettingChan], 10,
                            PADOriginCallback, 0);
        }
    } else if ((type & SI_WIRELESS_FIX_ID) && (type & SI_WIRELESS_CONT_MASK) == SI_WIRELESS_CONT
               && !(type & SI_WIRELESS_LITE)) {
        if (type & SI_WIRELESS_RECEIVED) {
            rc = SITransfer(ResettingChan, &CmdReadOrigin, 1, &Origin[ResettingChan], 10,
                            PADOriginCallback, 0);
        } else {
            rc = SITransfer(ResettingChan, &CmdProbeDevice[ResettingChan], 3,
                            &Origin[ResettingChan], 8, PADProbeCallback, 0);
        }
    }

    if (!rc) {
        PendingBits |= chanBit;
        DoReset();
        return;
    }
}

static void PADReceiveCheckCallback(s32 chan, u32 type) {
    u32 error;
    u32 chanBit;

    chanBit = PAD_CHAN0_BIT >> chan;

    if (EnabledBits & chanBit) {
        error = type & 0xFF;
        type &= ~0xFF;

        WaitingBits &= ~chanBit;
        CheckingBits &= ~chanBit;

        if (!(error & (SI_ERROR_UNDER_RUN | SI_ERROR_OVER_RUN | SI_ERROR_NO_RESPONSE | SI_ERROR_COLLISION))
            && (type & SI_GC_WIRELESS) && (type & SI_WIRELESS_FIX_ID) && (type & SI_WIRELESS_RECEIVED)
            && !(type & SI_WIRELESS_IR) && (type & SI_WIRELESS_CONT_MASK) == SI_WIRELESS_CONT
            && !(type & SI_WIRELESS_LITE)) {
            SITransfer(chan, &CmdReadOrigin, 1, &Origin[chan], 10, PADOriginUpdateCallback, 0);
        } else {
            PADDisable(chan);
        }
    }
}

int PADReset(u32 mask) {
    BOOL enabled;
    u32 disableBits;

    enabled = OSDisableInterrupts();
    mask |= PendingBits;
    PendingBits = 0;
    mask &= ~(WaitingBits | CheckingBits);
    ResettingBits |= mask;
    disableBits = ResettingBits & EnabledBits;
    EnabledBits &= ~mask;
    BarrelBits &= ~mask;

    if (Spec == 4) {
        RecalibrateBits |= mask;
    }

    SIDisablePolling(disableBits);

    if (ResettingChan == 0x20) {
        u32 chanBit;

        ResettingChan = __cntlzw(ResettingBits);
        if (ResettingChan != 32) {
            chanBit = (PAD_CHAN0_BIT >> ResettingChan);
            ResettingBits &= ~chanBit;
            memset(&Origin[ResettingChan], 0, sizeof(PADStatus));
            SIGetTypeAsync(ResettingChan, PADTypeAndStatusCallback);
        }
    }

    OSRestoreInterrupts(enabled);
    return 1;
}

BOOL PADRecalibrate(u32 mask) {
    BOOL enabled;
    u32 disableBits;

    enabled = OSDisableInterrupts();

    mask |= PendingBits;
    PendingBits = 0;
    mask &= ~(WaitingBits | CheckingBits);
    ResettingBits |= mask;
    disableBits = ResettingBits & EnabledBits;
    EnabledBits &= ~mask;
    BarrelBits &= ~mask;

    if (!(__gUnknown800030E3 & 0x40)) {
        RecalibrateBits |= mask;
    }

    SIDisablePolling(disableBits);
    if (ResettingChan == 32) {
        u32 chanBit;

        ResettingChan = __cntlzw(ResettingBits);
        if (ResettingChan != 32) {
            chanBit = (PAD_CHAN0_BIT >> ResettingChan);
            ResettingBits &= ~chanBit;
            memset(&Origin[ResettingChan], 0, sizeof(PADStatus));
            SIGetTypeAsync(ResettingChan, PADTypeAndStatusCallback);
        }
    }

    OSRestoreInterrupts(enabled);
    return 1;
}

BOOL PADInit(void) {
    s32 chan;

    if (Initialized) {
        return 1;
    }

    OSRegisterVersion(__PADVersion);

    if (__PADSpec)
        PADSetSpec(__PADSpec);

    Initialized = TRUE;

    if (__PADFixBits != 0) {
        OSTime time = OSGetTime();
        __OSWirelessPadFixMode
            = (u16)((((time)&0xffff) + ((time >> 16) & 0xffff) + ((time >> 32) & 0xffff)
                     + ((time >> 48) & 0xffff))
                    & 0x3fffu);

        RecalibrateBits = PAD_CHAN0_BIT | PAD_CHAN1_BIT | PAD_CHAN2_BIT | PAD_CHAN3_BIT;
    }

    for (chan = 0; chan < SI_MAX_CHAN; ++chan) {
        CmdProbeDevice[chan]
            = (0x4D << 24) | (chan << 22) | ((__OSWirelessPadFixMode & 0x3fffu) << 8);
    }

    SIRefreshSamplingRate();
    OSRegisterResetFunction(&ResetFunctionInfo);

    return PADReset(PAD_CHAN0_BIT | PAD_CHAN1_BIT | PAD_CHAN2_BIT | PAD_CHAN3_BIT);
}

u32 PADRead(PADStatus* status) {
    BOOL enabled;
    s32 chan;
    u32 data[2];
    u32 chanBit;
    u32 sr;
    int chanShift;
    u32 motor;

    enabled = OSDisableInterrupts();
    motor = 0;

    for (chan = 0; chan < 4; chan++, status++) {
        chanBit = PAD_CHAN0_BIT >> chan;
        chanShift = 8 * (SI_MAX_CHAN - 1 - chan);

        if (PendingBits & chanBit) {
            PADReset(0);
            status->err = PAD_ERR_NOT_READY;
            memset(status, 0, offsetof(PADStatus, err));
        } else if ((ResettingBits & chanBit) || ResettingChan == chan) {
            status->err = PAD_ERR_NOT_READY;
            memset(status, 0, offsetof(PADStatus, err));
        } else if (!(EnabledBits & chanBit)) {
            status->err = PAD_ERR_NO_CONTROLLER;
            memset(status, 0, offsetof(PADStatus, err));
        } else if (SIIsChanBusy(chan)) {
            status->err = PAD_ERR_TRANSFER;
            memset(status, 0, offsetof(PADStatus, err));
        } else {
            sr = SIGetStatus(chan);
            if (sr & SI_ERROR_NO_RESPONSE) {
                SIGetResponse(chan, data);

                if (WaitingBits & chanBit) {
                    status->err = PAD_ERR_NONE;
                    memset(status, 0, offsetof(PADStatus, err));

                    if (!(CheckingBits & chanBit)) {
                        CheckingBits |= chanBit;
                        SIGetTypeAsync(chan, PADReceiveCheckCallback);
                    }
                } else {
                    PADDisable(chan);
                    status->err = PAD_ERR_NO_CONTROLLER;
                    memset(status, 0, offsetof(PADStatus, err));
                }
            } else {
                if (!(SIGetType(chan) & SI_GC_NOMOTOR)) {
                    motor |= chanBit;
                }

                if (!SIGetResponse(chan, &data)) {
                    status->err = PAD_ERR_TRANSFER;
                    memset(status, 0, offsetof(PADStatus, err));
                } else if (data[0] & 0x80000000) {
                    status->err = PAD_ERR_TRANSFER;
                    memset(status, 0, offsetof(PADStatus, err));
                } else {
                    MakeStatus(chan, status, data);

                    /* Check and clear PAD_ORIGIN bit */
                    if (status->button & 0x2000) {
                        status->err = PAD_ERR_TRANSFER;
                        memset(status, 0, offsetof(PADStatus, err));

                        /* Get origin. It is okay if the following transfer fails
                         * since the PAD_ORIGIN bit remains until the read origin
                         * command complete. */
                        SITransfer(chan, &CmdReadOrigin, 1, &Origin[chan], 10,
                                   PADOriginUpdateCallback, 0);
                    } else {
                        status->err = PAD_ERR_NONE;

                        /* Clear PAD_INTERFERE bit */
                        status->button &= ~0x0080;
                    }
                }
            }
        }
    }

    OSRestoreInterrupts(enabled);
    return motor;
}

void PADControlAllMotors(const u32* commandArray) {
    BOOL enabled;
    int chan;
    u32 command;
    BOOL commit;
    u32 chanBit;
    u8 fixed;

    enabled = OSDisableInterrupts();
    fixed = __gUnknown800030E3;
    commit = FALSE;

    for (chan = 0; chan < SI_MAX_CHAN; chan++, commandArray++) {
        chanBit = PAD_CHAN0_BIT >> chan;
        if ((EnabledBits & chanBit) && !(SIGetType(chan) & 0x20000000)) {
            command = *commandArray;
            if (Spec < PAD_SPEC_2 && command == PAD_MOTOR_STOP_HARD)
                command = PAD_MOTOR_STOP;
            if (fixed & 0x20)
                command = PAD_MOTOR_STOP;
            SISetCommand(chan, (0x40 << 16) | AnalogMode | (command & (0x00000001 | 0x00000002)));
            commit = TRUE;
        }
    }

    if (commit)
        SITransferCommands();

    OSRestoreInterrupts(enabled);
}

void PADControlMotor(s32 chan, u32 command) {
    BOOL enabled;
    u32 chanBit;

    enabled = OSDisableInterrupts();
    chanBit = PAD_CHAN0_BIT >> chan;
    if ((EnabledBits & chanBit) && !(SIGetType(chan) & SI_GC_NOMOTOR)) {
        if (Spec < PAD_SPEC_2 && command == PAD_MOTOR_STOP_HARD)
            command = PAD_MOTOR_STOP;
        if (__gUnknown800030E3 & 0x20)
            command = PAD_MOTOR_STOP;
        SISetCommand(chan, (0x40 << 16) | AnalogMode | (command & (0x00000001 | 0x00000002)));
        SITransferCommands();
    }

    OSRestoreInterrupts(enabled);
}

void PADSetSpec(u32 spec) {
    __PADSpec = 0;

    switch (spec) {
    case PAD_SPEC_0:
        MakeStatus = SPEC0_MakeStatus;
        break;
    case PAD_SPEC_1:
        MakeStatus = SPEC1_MakeStatus;
        break;
    case PAD_SPEC_2:
    case PAD_SPEC_3:
    case PAD_SPEC_4:
    case PAD_SPEC_5:
        MakeStatus = SPEC2_MakeStatus;
        break;
    }
    Spec = spec;
}

#define PAD_ALL                                                                  \
    (PAD_BUTTON_LEFT | PAD_BUTTON_RIGHT | PAD_BUTTON_DOWN | PAD_BUTTON_UP        \
     | PAD_TRIGGER_Z | PAD_TRIGGER_R | PAD_TRIGGER_L | PAD_BUTTON_A              \
     | PAD_BUTTON_B | PAD_BUTTON_X | PAD_BUTTON_Y | PAD_BUTTON_MENU | 0x2000     \
     | 0x0080)

static void SPEC0_MakeStatus(s32 chan, PADStatus* status, u32 data[2]) {
    status->button = 0;
    status->button |= ((data[0] >> 16) & 0x0008) ? PAD_BUTTON_A : 0;
    status->button |= ((data[0] >> 16) & 0x0020) ? PAD_BUTTON_B : 0;
    status->button |= ((data[0] >> 16) & 0x0100) ? PAD_BUTTON_X : 0;
    status->button |= ((data[0] >> 16) & 0x0001) ? PAD_BUTTON_Y : 0;
    status->button |= ((data[0] >> 16) & 0x0010) ? PAD_BUTTON_START : 0;
    status->stickX = (s8)(data[1] >> 16);
    status->stickY = (s8)(data[1] >> 24);
    status->substickX = (s8)(data[1]);
    status->substickY = (s8)(data[1] >> 8);
    status->triggerLeft = (u8)(data[0] >> 8);
    status->triggerRight = (u8)data[0];
    status->analogA = 0;
    status->analogB = 0;
    if (170 <= status->triggerLeft)
        status->button |= PAD_TRIGGER_L;
    if (170 <= status->triggerRight)
        status->button |= PAD_TRIGGER_R;
    status->stickX -= 128;
    status->stickY -= 128;
    status->substickX -= 128;
    status->substickY -= 128;
}

static void SPEC1_MakeStatus(s32 chan, PADStatus* status, u32 data[2]) {
    status->button = 0;
    status->button |= ((data[0] >> 16) & 0x0080) ? PAD_BUTTON_A : 0;
    status->button |= ((data[0] >> 16) & 0x0100) ? PAD_BUTTON_B : 0;
    status->button |= ((data[0] >> 16) & 0x0020) ? PAD_BUTTON_X : 0;
    status->button |= ((data[0] >> 16) & 0x0010) ? PAD_BUTTON_Y : 0;
    status->button |= ((data[0] >> 16) & 0x0200) ? PAD_BUTTON_START : 0;

    status->stickX = (s8)(data[1] >> 16);
    status->stickY = (s8)(data[1] >> 24);
    status->substickX = (s8)(data[1]);
    status->substickY = (s8)(data[1] >> 8);

    status->triggerLeft = (u8)(data[0] >> 8);
    status->triggerRight = (u8)data[0];

    status->analogA = 0;
    status->analogB = 0;

    if (170 <= status->triggerLeft)
        status->button |= PAD_TRIGGER_L;
    if (170 <= status->triggerRight)
        status->button |= PAD_TRIGGER_R;

    status->stickX -= 128;
    status->stickY -= 128;
    status->substickX -= 128;
    status->substickY -= 128;
}

static inline s8 ClampS8(s8 var, s8 org) {
    if (0 < org) {
        s8 min = (s8)(-128 + org);
        if (var < min)
            var = min;
    } else if (org < 0) {
        s8 max = (s8)(127 + org);
        if (max < var)
            var = max;
    }
    return var -= org;
}

static inline u8 ClampU8(u8 var, u8 org) {
    if (var < org)
        var = org;
    return var -= org;
}

static void SPEC2_MakeStatus(s32 chan, PADStatus* status, u32 data[2]) {
    PADStatus* origin;

    status->button = (u16)((data[0] >> 16) & PAD_ALL);
    status->stickX = (s8)(data[0] >> 8);
    status->stickY = (s8)(data[0]);

    switch (AnalogMode & 0x00000700) {
    case 0x00000000:
    case 0x00000500:
    case 0x00000600:
    case 0x00000700:
        status->substickX = (s8)(data[1] >> 24);
        status->substickY = (s8)(data[1] >> 16);
        status->triggerLeft = (u8)(((data[1] >> 12) & 0x0f) << 4);
        status->triggerRight = (u8)(((data[1] >> 8) & 0x0f) << 4);
        status->analogA = (u8)(((data[1] >> 4) & 0x0f) << 4);
        status->analogB = (u8)(((data[1] >> 0) & 0x0f) << 4);
        break;
    case 0x00000100:
        status->substickX = (s8)(((data[1] >> 28) & 0x0f) << 4);
        status->substickY = (s8)(((data[1] >> 24) & 0x0f) << 4);
        status->triggerLeft = (u8)(data[1] >> 16);
        status->triggerRight = (u8)(data[1] >> 8);
        status->analogA = (u8)(((data[1] >> 4) & 0x0f) << 4);
        status->analogB = (u8)(((data[1] >> 0) & 0x0f) << 4);
        break;
    case 0x00000200:
        status->substickX = (s8)(((data[1] >> 28) & 0x0f) << 4);
        status->substickY = (s8)(((data[1] >> 24) & 0x0f) << 4);
        status->triggerLeft = (u8)(((data[1] >> 20) & 0x0f) << 4);
        status->triggerRight = (u8)(((data[1] >> 16) & 0x0f) << 4);
        status->analogA = (u8)(data[1] >> 8);
        status->analogB = (u8)(data[1] >> 0);
        break;
    case 0x00000300:
        status->substickX = (s8)(data[1] >> 24);
        status->substickY = (s8)(data[1] >> 16);
        status->triggerLeft = (u8)(data[1] >> 8);
        status->triggerRight = (u8)(data[1] >> 0);
        status->analogA = 0;
        status->analogB = 0;
        break;
    case 0x00000400:
        status->substickX = (s8)(data[1] >> 24);
        status->substickY = (s8)(data[1] >> 16);
        status->triggerLeft = 0;
        status->triggerRight = 0;
        status->analogA = (u8)(data[1] >> 8);
        status->analogB = (u8)(data[1] >> 0);
        break;
    }

    status->stickX -= 128;
    status->stickY -= 128;
    status->substickX -= 128;
    status->substickY -= 128;

    if (((Type[chan] & (0xFFFF0000)) == SI_GC_CONTROLLER) && ((status->button & 0x80) ^ 0x80)) {
        BarrelBits |= (PAD_CHAN0_BIT >> chan);
        status->stickX = 0;
        status->stickY = 0;
        status->substickX = 0;
        status->substickY = 0;
        return;
    } else {
        BarrelBits &= ~(PAD_CHAN0_BIT >> chan);
    }

    origin = &Origin[chan];
    status->stickX = ClampS8(status->stickX, origin->stickX);
    status->stickY = ClampS8(status->stickY, origin->stickY);
    status->substickX = ClampS8(status->substickX, origin->substickX);
    status->substickY = ClampS8(status->substickY, origin->substickY);
    status->triggerLeft = ClampU8(status->triggerLeft, origin->triggerLeft);
    status->triggerRight = ClampU8(status->triggerRight, origin->triggerRight);
}

static inline BOOL PADSync(void) {
    return ResettingBits == 0 && (s32)ResettingChan == 32 && !SIBusy();
}

static BOOL OnReset(BOOL final) {
    BOOL sync;

    if (SamplingCallback)
        PADSetSamplingCallback(NULL);

    if (!final) {
        sync = PADSync();
        if (!recalibrated && sync) {
            recalibrated = PADRecalibrate(PAD_CHAN0_BIT | PAD_CHAN1_BIT | PAD_CHAN2_BIT | PAD_CHAN3_BIT);
            return FALSE;
        }
        return sync;
    } else
        recalibrated = FALSE;

    return TRUE;
}

static void SamplingHandler(__OSInterrupt interrupt, OSContext* context) {
    OSContext exceptionContext;

    if (SamplingCallback) {
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(&exceptionContext);
        SamplingCallback();
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(context);
    }
}

PADSamplingCallback PADSetSamplingCallback(PADSamplingCallback callback) {
    PADSamplingCallback prev;

    prev = SamplingCallback;
    SamplingCallback = callback;
    if (callback) {
        SIRegisterPollingHandler(SamplingHandler);
    } else {
        SIUnregisterPollingHandler(SamplingHandler);
    }

    return prev;
}

BOOL __PADDisableRecalibration(BOOL disable) {
    BOOL enabled;
    BOOL prev;

    enabled = OSDisableInterrupts();
    prev = (__gUnknown800030E3 & 0x40) ? TRUE : FALSE;
    __gUnknown800030E3 &= ~0x40;
    if (disable) {
        __gUnknown800030E3 |= 0x40;
    }

    OSRestoreInterrupts(enabled);
    return prev;
}

/* ================================================================== */
/* ai.c                                                               */
/* ================================================================== */

AIDCallback AIRegisterDMACallback(AIDCallback callback) {
    AIDCallback old_callback;
    BOOL old;

    old_callback = __AID_Callback;
    old = OSDisableInterrupts();
    __AID_Callback = callback;
    OSRestoreInterrupts(old);
    return old_callback;
}

void AIInitDMA(u32 start_addr, u32 length) {
    BOOL old;

    old = OSDisableInterrupts();
    __DSPRegs[24] = (__DSPRegs[24] & 0xFFFFFC00) | (start_addr >> 16);
    __DSPRegs[25] = (__DSPRegs[25] & 0xFFFF001F) | (start_addr & 0xFFFF);
    __DSPRegs[27] = (__DSPRegs[27] & 0xFFFF8000) | ((length >> 5) & 0xFFFF);
    OSRestoreInterrupts(old);
}

BOOL AIGetDMAEnableFlag(void) {
    return (__DSPRegs[27] & (1 << 15)) >> 15;
}

void AIStartDMA(void) {
    __DSPRegs[27] = __DSPRegs[27] | 0x8000;
}

BOOL AICheckInit(void) {
    return __AI_init_flag;
}

void AISetStreamPlayState(u32 state) {
    BOOL old;
    u8 vol_left;
    u8 vol_right;

    if (state != AIGetStreamPlayState()) {
        if (AIGetStreamSampleRate() == 0 && state == AI_STREAM_START) {
            vol_left = AIGetStreamVolRight();
            vol_right = AIGetStreamVolLeft();
            AISetStreamVolRight(0);
            AISetStreamVolLeft(0);
            old = OSDisableInterrupts();
            __AI_SRC_INIT();
            OLD_SET_REG_FIELD(0, __AIRegs[0], 1, 5, 1);
            OLD_SET_REG_FIELD(0, __AIRegs[0], 1, 0, AI_STREAM_START);
            OSRestoreInterrupts(old);
            AISetStreamVolLeft(vol_left);
            AISetStreamVolRight(vol_right);
            return;
        }
        OLD_SET_REG_FIELD(653, __AIRegs[0], 1, 0, state);
    }
}

u32 AIGetStreamPlayState(void) {
    return __AIRegs[0] & 1;
}

void AISetDSPSampleRate(u32 rate) {
    BOOL old;
    u32 play_state;
    u32 afr_state;
    u8 vol_left;
    u8 vol_right;

    if (rate != AIGetDSPSampleRate()) {
        __AIRegs[0] = (__AIRegs[0] & 0xFFFFFFBF);
        if (rate == AI_SAMPLERATE_32KHZ) {
            vol_left = AIGetStreamVolLeft();
            vol_right = AIGetStreamVolRight();
            play_state = AIGetStreamPlayState();
            afr_state = AIGetStreamSampleRate();
            AISetStreamVolLeft(0U);
            AISetStreamVolRight(0U);
            old = OSDisableInterrupts();
            __AI_SRC_INIT();
            OLD_SET_REG_FIELD(0, __AIRegs[0], 1, 5, 1);
            OLD_SET_REG_FIELD(743, __AIRegs[0], 1, 1, afr_state);
            OLD_SET_REG_FIELD(744, __AIRegs[0], 1, 0, play_state);
            __AIRegs[0] |= 0x40;
            OSRestoreInterrupts(old);
            AISetStreamVolLeft(vol_left);
            AISetStreamVolRight(vol_right);
        }
    }
}

u32 AIGetDSPSampleRate(void) {
    return GET_REG_FIELD(__AIRegs[0], 1, 6) ^ 1;
}

static void __AI_set_stream_sample_rate(u32 rate) {
    BOOL old;
    u32 play_state;
    u8 vol_left;
    u8 vol_right;
    u32 dsp_src_state;

    if (rate != AIGetStreamSampleRate()) {
        play_state = AIGetStreamPlayState();
        vol_left = AIGetStreamVolLeft();
        vol_right = AIGetStreamVolRight();
        AISetStreamVolRight(0);
        AISetStreamVolLeft(0);
        dsp_src_state = __AIRegs[0] & 0x40;
        OLD_SET_REG_FIELD(0, __AIRegs[0], 1, 6, 0);
        old = OSDisableInterrupts();
        __AI_SRC_INIT();
        __AIRegs[0] |= dsp_src_state;
        OLD_SET_REG_FIELD(0, __AIRegs[0], 1, 5, 1);
        OLD_SET_REG_FIELD(887, __AIRegs[0], 1, 1, rate);
        OSRestoreInterrupts(old);
        AISetStreamPlayState(play_state);
        AISetStreamVolLeft(vol_left);
        AISetStreamVolRight(vol_right);
    }
}

u32 AIGetStreamSampleRate(void) {
    return GET_REG_FIELD(__AIRegs[0], 1, 1);
}

void AISetStreamVolLeft(u8 vol) {
    OLD_SET_REG_FIELD(945, __AIRegs[1], 8, 0, vol);
}

u8 AIGetStreamVolLeft(void) {
    return GET_REG_FIELD(__AIRegs[1], 8, 0);
}

void AISetStreamVolRight(u8 vol) {
    OLD_SET_REG_FIELD(986, __AIRegs[1], 8, 8, vol);
}

u8 AIGetStreamVolRight(void) {
    return (__AIRegs[1] & (0xFF << 8)) >> 8;
}

void AIInit(u8* stack) {
    if (__AI_init_flag != TRUE) {
        OSRegisterVersion(__AIVersion);

        bound_32KHz = OSNanosecondsToTicks(31524);
        bound_48KHz = OSNanosecondsToTicks(42024);
        min_wait = OSNanosecondsToTicks(42000);
        max_wait = OSNanosecondsToTicks(63000);
        buffer = OSNanosecondsToTicks(3000);
        AISetStreamVolRight(0);
        AISetStreamVolLeft(0);
        __AIRegs[3] = 0;
        __AIRegs[0] = (__AIRegs[0] & ~0x20) | 0x20;
        __AI_set_stream_sample_rate(AI_SAMPLERATE_48KHZ);
        AISetDSPSampleRate(AI_SAMPLERATE_32KHZ);
        __AIS_Callback = NULL;
        __AID_Callback = NULL;
        __CallbackStack = stack;
        __OSSetInterruptHandler(5, __AIDHandler);
        __OSUnmaskInterrupts(0x04000000);
        __OSSetInterruptHandler(8, __AISHandler);
        __OSUnmaskInterrupts(0x800000);
        __AI_init_flag = TRUE;
    }
}

static void __AISHandler(__OSInterrupt interrupt, OSContext* context) {
    OSContext exceptionContext;

    __AIRegs[0] |= 8;
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(&exceptionContext);
    if (__AIS_Callback) {
        __AIS_Callback(__AIRegs[2]);
    }
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(context);
}

static void __AIDHandler(__OSInterrupt interrupt, OSContext* context) {
    OSContext exceptionContext;
    u16 tmp;

    tmp = __DSPRegs[5];
    tmp = (tmp & ~0xA0) | 8;
    __DSPRegs[5] = tmp;
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(&exceptionContext);
    if (__AID_Callback && !__AID_Active) {
        __AID_Active = TRUE;
        if (__CallbackStack) {
            __AICallbackStackSwitch(__AID_Callback);
        } else {
            __AID_Callback();
        }
        __AID_Active = FALSE;
    }
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(context);
}

static asm void __AICallbackStackSwitch(register void* cb) {
    nofralloc
    mflr r0
    stw r0, 0x4(r1)
    stwu r1, -0x18(r1)
    stw r31, 0x14(r1)
    mr r31, r3
    lis r5, __OldStack@ha
    addi r5, r5, __OldStack@l
    stw r1, 0x0(r5)
    lis r5, __CallbackStack@ha
    addi r5, r5, __CallbackStack@l
    lwz r1, 0x0(r5)
    subi r1, r1, 0x8
    mtlr r31
    blrl
    lis r5, __OldStack@ha
    addi r5, r5, __OldStack@l
    lwz r1, 0x0(r5)
    lwz r0, 0x1c(r1)
    lwz r31, 0x14(r1)
    addi r1, r1, 0x18
    mtlr r0
    blr
}

void __AI_SRC_INIT(void) {
    OSTime rising_32khz = 0;
    OSTime rising_48khz = 0;
    OSTime diff = 0;
    OSTime t1 = 0;
    OSTime temp;
    u32 temp0;
    u32 temp1;
    u32 done = 0;
    u32 volume = 0;
    u32 Init_Cnt = 0;
    u32 walking = 0;

    walking = 0;
    Init_Cnt = 0;
    temp = 0;

    while (!done) {
        OLD_SET_REG_FIELD(0, __AIRegs[0], 1, 5, 1);
        OLD_SET_REG_FIELD(0, __AIRegs[0], 1, 1, 0);
        OLD_SET_REG_FIELD(0, __AIRegs[0], 1, 0, AI_STREAM_START);
        temp0 = __AIRegs[2];
        while (temp0 == __AIRegs[2]) {
        }
        rising_32khz = OSGetTime();
        OLD_SET_REG_FIELD(0, __AIRegs[0], 1, 1, 1);
        OLD_SET_REG_FIELD(0, __AIRegs[0], 1, 0, AI_STREAM_START);
        temp1 = __AIRegs[2];
        while (temp1 == __AIRegs[2]) {
        }
        rising_48khz = OSGetTime();
        diff = rising_48khz - rising_32khz;
        OLD_SET_REG_FIELD(0, __AIRegs[0], 1, 1, 0);
        OLD_SET_REG_FIELD(0, __AIRegs[0], 1, 0, AI_STREAM_STOP);
        if (diff < bound_32KHz - buffer) {
            temp = min_wait;
            done = 1;
            Init_Cnt++;
        } else if (diff >= bound_32KHz + buffer && diff < bound_48KHz - buffer) {
            temp = max_wait;
            done = 1;
            Init_Cnt++;
        } else {
            done = 0;
            walking = 1;
            Init_Cnt++;
        }
    }
    while (rising_48khz + temp > OSGetTime()) {
    }
}

/* ================================================================== */
/* ar.c                                                               */
/* ================================================================== */

ARQCallback ARRegisterDMACallback(ARQCallback callback) {
    ARQCallback old_callback;
    BOOL old;

    old_callback = __AR_Callback;
    old = OSDisableInterrupts();
    __AR_Callback = callback;
    OSRestoreInterrupts(old);
    return old_callback;
}
