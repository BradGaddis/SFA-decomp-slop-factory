typedef unsigned int u32;
typedef signed int s32;
typedef unsigned char u8;
typedef signed short s16;
typedef float f32;

typedef struct Obj Obj;
struct Obj {
    u8 pad0[0x34];
    u32 w34;
    u8 pad1[0xE6 - 0x38];
    u8 bE6;
    u8 pad2[0x10D - 0xE7];
    u8 b10D_hi : 7;
    u8 b10D_f : 1;
    u8 pad3[0x154 - 0x10E];
    u8 b154;
    u8 pad4[0x156 - 0x155];
    u8 b156;
    u8 pad5[0x19C - 0x157];
    f32 f19C;
    u8 pad6[0x268 - 0x1A0];
    s16 h268;
    u8 pad7[0x270 - 0x26A];
    f32 f270;
    u8 pad8[0x2C0 - 0x274];
    void *p2C0;
    u8 pad9[0x330 - 0x2C4];
    f32 f330;
    u8 padA[0x3C4 - 0x334];
    s16 h3C4;
};

typedef struct {
    u8 pad[0x20];
    f32 f20;
    u8 rest[0x24];
} Rec;

extern u32 lbl_80385B14;
extern u32 lbl_80385AE8;
extern const f32 lbl_8038780C;
extern const f32 lbl_80387818;
extern const f32 lbl_80387828;
extern const f32 lbl_80387808;
extern Rec lbl_802A2B60[];

extern "C" void fn_8003285C(void);
extern "C" void fn_80046740(void *);
extern "C" void fn_8005DF68(u32, u32, u32, u32, u32);
extern "C" void fn_80070C78(u32, f32, f32);
extern "C" f32 fn_80070B80(void);
extern "C" void fn_8008C260(u32, u32, u32, s32);
extern "C" void fn_80047394(void *);
extern "C" void fn_8004980C(void *);
extern "C" void fn_800493AC(void *, f32, f32);
extern "C" void fn_8008C238(void);

extern "C" void fn_8004AC68(Obj *self) {
    f32 t;

    if (lbl_80385B14 == self->bE6) {
        fn_8003285C();
        fn_80046740(self);
        lbl_802A2B60[self->bE6].f20 = self->f330 / lbl_80387818;
    } else {
        if (self->b156 != 0) {
            if ((s32)self->w34 >= 2) {
                fn_8005DF68(self->bE6, (u32)((u8 *)self + 0x80),
                            (u32)((u8 *)self->p2C0 + 0x38), (u32)self,
                            self->b154);
            }
        }
    }
    if (self->b156 != 0) {
        if (self->f270 <= lbl_8038780C || (lbl_80385AE8 & 1) != 0 ||
            self->h268 <= 0) {
            fn_80070C78((u32)((u8 *)self + 0x80), lbl_80387828, self->f19C);
            t = fn_80070B80();
            if (t > lbl_8038780C) {
                void *p = self->p2C0;
                if (*(f32 *)((u8 *)p + 0x90) < lbl_80387808) {
                    t = *(f32 *)((u8 *)p + 0x90);
                }
                fn_8008C260((u32)((u8 *)self + 0x370),
                            (u32)((u8 *)self + 0x3A0),
                            (u32)((u8 *)self + 0x360), self->h3C4);
                fn_80047394(self);
                fn_8004980C(self);
                fn_800493AC(self, t, *(f32 *)((u8 *)self->p2C0 + 0x94));
                fn_8008C238();
            }
            self->b10D_f = 1;
        }
    }
}
