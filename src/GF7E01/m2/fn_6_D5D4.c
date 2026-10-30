#include "types.h"
typedef struct { u8 pad[0xB0]; u32 f; } Obj;
extern void* lbl_6_bss_260;
extern void* fn_800A0984(void);
void* fn_6_D5D4(void) {
    void* v = fn_800A0984();
    if (v != 0) {
        ((Obj*)lbl_6_bss_260)->f = 0;
    }
    return v;
}
