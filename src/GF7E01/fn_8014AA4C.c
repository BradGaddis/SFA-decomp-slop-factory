typedef unsigned char u8;
typedef int BOOL;

extern BOOL OSDisableInterrupts(void);
extern void OSRestoreInterrupts(BOOL);
extern void fn_8014A8BC(u8 *);

BOOL fn_8014AA4C(u8 *obj) {
    BOOL level = OSDisableInterrupts();
    fn_8014A8BC(obj);
    OSRestoreInterrupts(level);
    return 1;
}
