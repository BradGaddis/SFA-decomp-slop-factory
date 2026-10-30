typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;

extern int OSDisableInterrupts(void);
extern void OSRestoreInterrupts(int);

void fn_80148934(u8 *obj, u16 v) {
    int level = OSDisableInterrupts();
    *(u16 *)(obj + 0x148) = v;
    *(u32 *)(obj + 0x1C) |= 8;
    OSRestoreInterrupts(level);
}
