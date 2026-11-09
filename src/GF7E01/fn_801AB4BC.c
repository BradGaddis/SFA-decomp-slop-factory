#include "types.h"
#include "libc/stdarg.h"

extern u8 lbl_80363300[0x80];
extern u8 lbl_80363380[];

void *memset(void *, int, u32);
void fn_801F7400(void *, u32, va_list);

void fn_801AB4BC(u32 arg0, ...) {
    va_list ap;
    void (**fp)(s32, void *);

    memset(lbl_80363300, 0, 0x80);
    va_start(ap, arg0);
    fn_801F7400(lbl_80363300, arg0, ap);
    fp = (void (**)(s32, void *)) lbl_80363380;
    if (fp[0] != NULL) {
        fp[0](*(s32 *) &lbl_80363380[4], lbl_80363300);
    }
}
