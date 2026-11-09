#include "types.h"
typedef struct { f32 a[4]; } Arr4;
typedef struct { u8 pad[0x260]; Arr4 a260; Arr4 a270; Arr4 a280; Arr4 a290; Arr4 a2a0; Arr4 a2b0; Arr4 a2c0; } Blk;
extern Blk lbl_802D7B98;
extern const f32 lbl_80389C30;
extern const f32 lbl_80389C34;
extern s32 lbl_80385B14;
void fn_80176FD8(f32 *, f32 *, f32 *, f32 *, f32 *, f32 *);

void fn_800FAF9C(void) {
    f32 a,b,c,d,e,f;
    s32 i;
    Blk *bb;
    f32 *p260,*p270,*p280,*p290,*p2a0,*p2b0,*p2c0;

    bb=&lbl_802D7B98; i = lbl_80385B14;
    fn_80176FD8(&a,&b,&c,&d,&e,&f);
    p260=bb->a260.a; p270=bb->a270.a; p280=bb->a280.a; p290=bb->a290.a; p2a0=bb->a2a0.a; p2b0=bb->a2b0.a; p2c0=bb->a2c0.a;
    p290[i]=a; p2a0[i]=b; p2b0[i]=c; p2c0[i]=d;
    p280[i]=d/lbl_80389C34; p270[i]=c/lbl_80389C30;
    p260[i]=*(volatile f32*)&p270[i] / *(volatile f32*)&p280[i];
}
