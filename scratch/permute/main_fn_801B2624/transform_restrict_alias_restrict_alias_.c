#include "types.h"

typedef struct {
    s32 f0;
    u8 pad[0xFC];
} Entry;

typedef struct {
    void (*cb)(u32, u32);
    u32 arg;
    u32 cmd;
    s32 count;
    Entry entry[1];
} Handler;

extern void fn_801DF584(u32 *p, u32 v, u32 n);
extern void fn_801B1F04(void);
extern void fn_801B21B4(void);

__declspec(section ".data") extern Handler *lbl_8036A4E8;
__declspec(section ".data") extern u8 **lbl_8036A4E4;
extern u8 *lbl_8021A038[];
extern u8 lbl_8021A08C[];

s32 fn_801B2624(s32 n, Handler * __restrict mem) {
    Handler *self = mem;
    u16 s0;
    s32 i;
    Entry *p;

    lbl_8036A4E4 = lbl_8021A038;
    if (lbl_8021A08C[0] != 1) {
        for (;;) {
            ((void (*)(void))-1)();
        }
    }
    lbl_8036A4E8 = self;
    fn_801DF584((u32 *)self, 0, (sizeof(Handler) + (n - 1) * sizeof(Entry)) / sizeof(u32));
    lbl_8036A4E8->cb = 0;
    lbl_8036A4E8->arg = 0;
    if (lbl_8036A4E8->arg) lbl_8036A4E8->cmd = 0;
    lbl_8036A4E8->count = n;
    p = lbl_8036A4E8->entry;
    for (i = 0; i < n; i++) {
        p->f0 = 1;
        p++;
    }
    fn_801B1F04();
    fn_801B21B4();
    return 0;
}
