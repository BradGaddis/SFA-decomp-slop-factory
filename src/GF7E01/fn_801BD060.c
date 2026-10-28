#include "types.h"

typedef struct {
    void *f[8];
} Table;

extern Table lbl_8036C188;
extern Table lbl_8036C168;

extern void fn_801B867C(void);
extern void fn_801BDC48(void);
extern void fn_801B7F60(void);
extern void fn_801B834C(void);
extern void fn_801B7E30(void);
extern void fn_801BD318(void);
extern void fn_801BD788(void);
extern void fn_801BD0EC(void);

void fn_801BD060(void) {
    lbl_8036C188.f[0] = (void *)fn_801B867C;
    lbl_8036C188.f[1] = (void *)fn_801B7F60;
    lbl_8036C188.f[2] = (void *)fn_801B834C;
    lbl_8036C188.f[3] = (void *)fn_801B7E30;
    lbl_8036C188.f[4] = (void *)fn_801B867C;
    lbl_8036C188.f[5] = (void *)fn_801B7F60;
    lbl_8036C188.f[6] = (void *)fn_801B834C;
    lbl_8036C188.f[7] = (void *)fn_801B834C;

    lbl_8036C168.f[0] = (void *)fn_801BDC48;
    lbl_8036C168.f[1] = (void *)fn_801BD318;
    lbl_8036C168.f[2] = (void *)fn_801BD788;
    lbl_8036C168.f[3] = (void *)fn_801BD0EC;
    lbl_8036C168.f[4] = (void *)fn_801BDC48;
    lbl_8036C168.f[5] = (void *)fn_801BD318;
    lbl_8036C168.f[6] = (void *)fn_801BD788;
    lbl_8036C168.f[7] = (void *)fn_801BD788;
}
