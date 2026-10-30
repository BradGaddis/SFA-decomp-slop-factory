typedef unsigned char u8;
typedef int BOOL;

extern BOOL OSDisableInterrupts(void);
extern void OSRestoreInterrupts(BOOL);
extern void fn_80149B48(u8 *);

BOOL fn_80149CDC(u8 *obj) {
    BOOL level = OSDisableInterrupts();
    fn_80149B48(obj);
    OSRestoreInterrupts(level);
    return 1;
}
