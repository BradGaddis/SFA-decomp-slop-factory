#include "types.h"

typedef struct {
    void *(*func)(s32, void *);
    s32 arg;
} Unk80363380;

__declspec(section ".data") extern M2C_UNK lbl_80363300;
__declspec(section ".data") extern Unk80363380 lbl_80363380;

extern void fn_801FA8A0(void *arg0, u32 arg1, u32 arg2);

void fn_801AB464(u32 arg0) {
    fn_801FA8A0(&lbl_80363300, arg0, 0x7FU);
    if (lbl_80363380.func != NULL) {
        lbl_80363380.func(lbl_80363380.arg, &lbl_80363300);
    }
}
