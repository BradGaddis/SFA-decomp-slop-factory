#include "types.h"

extern M2C_UNK (*lbl_80386BFC)(M2C_UNK, void *);

#define AT_ADDRESS(addr) : (addr)
volatile u32 __PIRegs[12] AT_ADDRESS(0xCC003000);

void fn_8020049C(s16 arg0, void *arg1) {
    M2C_UNK (*fn)(M2C_UNK, void *) = lbl_80386BFC;
    __PIRegs[0] = 0x1000;
    if (fn != NULL) {
        fn(arg0, arg1);
    }
}
