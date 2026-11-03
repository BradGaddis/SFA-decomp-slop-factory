typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef int BOOL;

#define AT_ADDRESS(addr) : (addr)
volatile u32 __SIRegs[] AT_ADDRESS(0xCC006400);

typedef struct {
    u32 unk0;
    volatile u32 poll;
} SIControl;

__declspec(section ".data") extern SIControl Si_80263FBC;

extern BOOL OSDisableInterrupts(void);
extern void OSRestoreInterrupts(BOOL level);

u32 SISetXY(u32 x, u32 y) {
    u32 poll;
    BOOL enabled;

    poll = x << 0x10;
    poll |= y << 8;
    enabled = OSDisableInterrupts();
    Si_80263FBC.poll &= 0xFC0000FF;
    Si_80263FBC.poll |= poll;
    poll = Si_80263FBC.poll;
    __SIRegs[0x30 / 4] = poll;
    OSRestoreInterrupts(enabled);
    return poll;
}
