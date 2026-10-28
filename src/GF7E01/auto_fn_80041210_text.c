#include "types.h"

typedef struct {
    u8 pad0[0x20];
    void (*fn20)(void);
} Obj;

__declspec(section ".data") extern u8 lbl_80226BEC;
extern void fn_800404F8(Obj *, void *);
extern void fn_80041250(void);

void fn_80041210(Obj *arg0) {
    fn_800404F8(arg0, &lbl_80226BEC);
    arg0->fn20 = fn_80041250;
}
