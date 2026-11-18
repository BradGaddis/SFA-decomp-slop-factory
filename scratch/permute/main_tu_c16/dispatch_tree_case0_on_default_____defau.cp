
#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef float f32;

typedef struct Actor Actor;
typedef struct Link Link;

typedef struct Eff {
    u8  pad0[0x44];
    f32 unk44;
} Eff;

struct Link {
    u8    pad0[0x54];
    s8    unk54;
    u8    pad1[0x88 - 0x55];
    Link* unk88;
};

struct Actor {
    u8    pad0[0x08];
    u16   unk8;
    u8    pad1[0x10 - 0x0A];
    Link* unk10;
    u8    pad2[0x34 - 0x14];
    int   unk34;
    u8    pad3[0x40 - 0x38];
    int   unk40;
    u8    pad4[0x58 - 0x44];
    s8    unk58;
    u8    pad5[0x5A - 0x59];
    s8    unk5a;
    s8    unk5b;
    u8    pad6[0x78 - 0x5C];
    u32   unk78;
    u8    pad7[0x80 - 0x7C];
    Eff*  unk80;
    u8    pad8[0x94 - 0x84];
    int   unk94;
};

typedef struct Tbl {
    s8  unk0;
    s8  unk1;
    s8  unk2;
    s8  unk3;
    s8  unk4;
    s8  unk5;
    s8  unk6;
    s8  unk7;
    s8  unk8;
    s8  unk9;
    s8  unkA;
} Tbl;

typedef struct Game {
    u8  pad0[0x13C];
    u8  unk13c;
    u8  pad1[0x13F - 0x13D];
    u8  unk13f;
    u8  pad2[0x142 - 0x140];
    u8  unk142;
    u8  pad3[0x148 - 0x143];
    u16 unk148;
    u8  pad4[0x14C - 0x14A];
    u8  unk14c;
    u8  pad5[0x15C - 0x14D];
    u32 unk15c;
    u8  pad6[0x180 - 0x160];
    void* unk180;
    u8  pad7[0x1A8 - 0x184];
    s8  unk1a8;
    u8  unk1a9;
} Game;

typedef struct Sys {
    u8    pad0[0x1B];
    s8    unk1b;
    s8    unk1c;
    s8    unk1d;
    s8    unk1e;
    u8    pad1[0x24 - 0x1F];
    void* unk24;
} Sys;

typedef struct Obj98 {
    u8    pad0[0x06];
    u16   unk6;
    u8    pad1[0x20 - 0x08];
    void* unk20;
    u8    pad2[0x28 - 0x24];
    void* unk28;
    void* unk2c;
} Obj98;

extern "C" u8   lbl_80200B40[];
extern "C" u8   lbl_8021CF38[];
extern "C" Game lbl_802A2B60;
extern "C" Sys  lbl_802995E0;
extern "C" u8   lbl_802A2D0C[];
extern "C" u8   lbl_802A2D20[];
extern "C" u8   lbl_80223560[];
extern "C" u8   lbl_802B2900[];
extern "C" f32  lbl_802991A0[];
extern "C" f32  lbl_80386C48;
extern "C" f32  lbl_80386C4C;
extern "C" u8   lbl_80386148;
extern "C" Link* lbl_80385B9C;

extern "C" void  fn_800110F0(void);
extern "C" void  fn_80010F88(void);
extern "C" void  fn_80010F64(void);
extern "C" void  fn_80016FA8(void);
extern "C" void* fn_8001A938(void*, const void*, int, u32*);
extern "C" int   fn_8001AF34(void);
extern "C" int   fn_8001AFCC(void);
extern "C" void  fn_8001B2C4(void);
extern "C" void  fn_8001D398(int);
extern "C" void  fn_8001D4C4(void);
extern "C" void  fn_8001D4F8(void);
extern "C" void  fn_8001D560(void);
extern "C" void  fn_8001D594(void);
extern "C" void  fn_8001D5B4(void*);
extern "C" void  fn_8001D83C(void);
extern "C" int   fn_8001EDAC(u8);
extern "C" void  fn_8003CE84(const void*, void*);
extern "C" void  fn_8003CFD0(const void*, void*);
extern "C" void* fn_8003D1D4(const void*, void*, int, int);
extern "C" void  fn_80044770(void);
extern "C" void  fn_8005760C(void);
extern "C" void* fn_8005F1D8(Actor*);
extern "C" void* fn_8005F470(Actor*, int, int, int);
extern "C" void  fn_800714F8(void);
extern "C" void  fn_800956EC(void);
extern "C" void  fn_800A0E08(int);
extern "C" void  fn_800A97AC(void);
extern "C" void  fn_800A9C40(int);
extern "C" int   fn_800A9C74(void);
extern "C" void  fn_800AA0B8(int*);
extern "C" void  fn_800B44B4(void);
extern "C" void  fn_800C29C4(void);
extern "C" void  fn_800C2E18(Actor*, int);
extern "C" void  fn_801050A4(void);
extern "C" void  fn_80107464(void);
extern "C" void  fn_80109004(void);
extern "C" void  fn_8010E7D8(void);
extern "C" void  fn_80114CD8(void);
extern "C" void  fn_80127190(void);
extern "C" void  fn_801274A4(void);

extern "C" static __inline const Tbl* find_def(u8 v) {
    int i, j;
    const Tbl* p = (const Tbl*)lbl_8021CF38;
    for (i = 0; i < 24; i += 6) {
        for (j = 0; j < 7; j++, p++) {
            if (v == p->unk0) return p;
        }
    }
    return (const Tbl*)lbl_8021CF38;
}

/* find the 11-byte record whose first byte equals v; &table[0] when absent */
#define SEARCH(L, v, p)                             \
    p = (const Tbl*)lbl_8021CF38;                   \
    for (i = 0; i < 24; i += 6) {                   \
        for (j = 0; j < 7; j++, p++) {              \
            if ((v) == p->unk0) goto L;             \
        }                                           \
    }                                               \
    p = (const Tbl*)lbl_8021CF38;                   \
L: ;

#define KILL(self)                                                \
    {                                                             \
        Link* s_ = (self)->unk10;                                 \
        if (s_->unk88 != 0) {                                     \
            fn_8003CE84((const void*)(lbl_802B2900),s_->unk88);                 \
            fn_8003CFD0((const void*)(lbl_802B2900),s_->unk88);                 \
            s_->unk88 = 0;                                        \
        }                                                         \
    }

#define CREATE(self, off)                                         \
    {                                                             \
        Link* s_ = (self)->unk10;                                 \
        if (s_->unk88 == 0) {                                     \
            s_->unk88 = (Link*)fn_8001A938(s_, base + (off), 0, 0); \
        }                                                         \
    }

#define ZEROVEC()                                                 \
    lbl_802991A0[2] = lbl_80386C48;                               \
    lbl_802991A0[1] = lbl_80386C48;                               \
    lbl_802991A0[0] = lbl_80386C48

extern "C" void fn_8000ECC8(Actor* self) {
    u8* base = lbl_80200B40;
    int i;
    int j;
    const Tbl* p;
    int out;
    u32 args[3];

    switch (self->unk34) {
    case 35:
        fn_800956EC();
        lbl_80386148 = 0;
        p = (const Tbl*)fn_8003D1D4((const void*)(lbl_802B2900),self,-1,0x98);
        if (p != 0) {
            ((Obj98*)p)->unk20 = (void*)fn_800110F0;
            ((Obj98*)p)->unk2c = (void*)fn_80010F88;
            ((Obj98*)p)->unk28 = (void*)fn_80010F64;
            ((Obj98*)p)->unk6 = ((Obj98*)p)->unk6 | 1;
            ZEROVEC();
        }
        self->unk34 = 0x24;
        break;
    case 36:
        if (self->unk8 != 0) {
            break;
        }
        ZEROVEC();
        self->unk34 = 3;
        break;
    case 0:
        fn_8001D398(0);
        fn_8001D398(0xB);
        ZEROVEC();
        self->unk40 = 0x1E;
        self->unk34 = 4;
        break;
    case 4:
        if (self->unk8 != 0) {
            break;
        }
        lbl_802A2B60.unk148 = 0;
        lbl_802A2B60.unk15c = 0;
        lbl_802A2B60.unk14c = 0;
        CREATE(self, 0);
        self->unk34 = 5;
        break;
    case 5:
        if (lbl_80385B9C->unk88->unk54 != 0) {
            break;
        }
        args[0] = 1;
        args[1] = self->unk40;
        fn_8001A938(self, base + 0xC, 2, args);
        self->unk34 = 6;
        break;
    case 6:
        if (self->unk8 != 0) {
            break;
        }
        switch (lbl_802995E0.unk1b) {
        case 0:
            self->unk34 = 2;
            return;
        case 3:
            KILL(self);
            self->unk34 = 3;
            return;
        }
        {
            Game* g = &lbl_802A2B60;
            self->unk58 = 0;
            fn_8001D83C();
            fn_8001D5B4((void*)(lbl_802995E0.unk24));
            g->unk148 = 0;
            p = find_def(g->unk13c);
            self->unk5a = p->unk1;
            fn_800A97AC();
            if (lbl_802995E0.unk1b == 2) {
                KILL(self);
                self->unk34 = 0xC;
                return;
            }
            if (g->unk13c == 0x1F) {
                self->unk34 = 0x19;
                return;
            }
            if (lbl_802995E0.unk1d == 1) {
                KILL(self);
                self->unk34 = 0xA;
                return;
            }
            p = find_def(g->unk13c);
            if (p->unk7 != 0) {
                fn_80016FA8();
                fn_800C2E18(self, p->unk7);
            }
        }
        self->unk34 = 7;
        break;
    case 3:
        fn_80016FA8();
        fn_800C2E18(self, 0);
        self->unk40 = 0x1E;
        self->unk34 = 4;
        break;
    case 7:
        if (self->unk8 != 0) {
            break;
        }
        {
            Game* g = &lbl_802A2B60;
            p = find_def(g->unk13c);
            if (p->unkA == 0) {
                KILL(self);
                self->unk34 = 0xA;
                return;
            }
        }
        CREATE(self, 0);
        self->unk34 = 8;
        /* fall through */
    case 8: {
        u32 n;
        if (lbl_80385B9C->unk88->unk54 != 0) {
            break;
        }
        i = 1;
        n = lbl_802A2D0C[6];
        if (n != 0) {
            i = n - 1;
        }
        n = (u32)fn_8001EDAC(lbl_802A2B60.unk13c);
        args[0] = i + (n << 1);
        fn_8001A938(self, base + 0x18, 1, args);
        self->unk34 = 9;
        break;
    }
    case 9:
        if (self->unk8 != 0) {
            break;
        }
        lbl_80386148 = 1;
        KILL(self);
        self->unk34 = 0xA;
        break;
    case 10:
        if (lbl_802995E0.unk1d != 1) {
            Game* g = &lbl_802A2B60;
            p = find_def(g->unk13c);
            {
                s8 f = p->unk8;
                if (f != 0) {
                    fn_80016FA8();
                    fn_800C2E18(self, f);
                    self->unk34 = 0xB;
                    return;
                }
            }
        }
        self->unk34 = 0xC;
        break;
    case 11:
        if (self->unk8 != 0) {
            break;
        }
        self->unk34 = 0xC;
        break;
    case 12: {
        Game* g = &lbl_802A2B60;
        fn_8001D5B4((void*)((void*)g->unk13c));
        g->unk148 = 0;
        switch (lbl_802995E0.unk1b) {
        case 1:
            fn_8001D594();
            lbl_80386148 = 1;
            self->unk80 = (Eff*)fn_8005F470(self, g->unk13c, 1, 1);
            self->unk34 = 0xD;
            return;
        case 2:
            lbl_80386148 = 0;
            self->unk80 = (Eff*)fn_8005F1D8(self);
            self->unk34 = 0xD;
            return;
        case 0:
    default:
            self->unk34 = 2;
            return;
        }
    }
    case 13:
        if (self->unk8 == 0) {
            self->unk80 = 0;
            self->unk5b = 1;
            fn_8001D398(0);
            self->unk34 = 0xE;
            break;
        }
        if (self->unk80 == 0) {
            break;
        }
        if ((self->unk80->unk44 > lbl_80386C4C) != 0) {
            fn_800A0E08(0x5A);
        }
        break;
    case 14:
        switch (lbl_802995E0.unk1b) {
        case 1: {
            Game* g = &lbl_802A2B60;
            u8 v;
            fn_8001D4F8();
            fn_800B44B4();
            v = g->unk13f;
            lbl_802995E0.unk1e = 0;
            if (v == 0) {
                if (self->unk5b != 0) {
                    fn_8001A938(self, base + 0x24, 0, 0);
                } else {
                    fn_8001D398(1);
                }
            } else if (v == 1) {
                fn_8001A938(self, base + 0x30, 0, 0);
            } else if (v == 2) {
                fn_8001A938(self, base + 0x3C, 0, 0);
            }
            self->unk34 = 0xF;
            return;
        }
        case 2:
            fn_8001D398(0);
            fn_8001A938(self, base + 0x48, 0, 0);
            self->unk34 = 0x16;
            return;
        case 0:
    default:
            return;
        }
    case 15:
        if (fn_8001AF34() != 0) {
            break;
        }
        self->unk34 = 0x10;
        /* fall through */
    case 16: {
        Game* g = &lbl_802A2B60;
        if (fn_8001AF34() != 0) {
            break;
        }
        self->unk34 = 0x10;
        switch (g->unk142) {
        case 1:
            if (fn_800A9C74() != 0) {
                break;
            }
            p = find_def(g->unk13c);
            if (p->unk4 == 0) {
                fn_8001D398(3);
                return;
            }
            if (g->unk1a8 != 0) {
                break;
            }
            self->unk94 = 0;
            p = find_def(g->unk13c);
            fn_800A9C40(p->unk4);
            return;
        case 2:
            fn_800AA0B8((int*)(&out));
            if (out != 0xB) {
                break;
            }
            if (self->unk94 != 0) {
                break;
            }
            self->unk94 = 1;
            fn_8001A938(g->unk180, base + 0x54, 0, 0);
            return;
        case 7:
            if (g->unk14c != 0) {
                fn_8001B2C4();
                switch (lbl_802995E0.unk1d) {
                case 1:
                    self->unk40 = 0xD;
                    break;
                case 2:
                    self->unk40 = 0xB;
                    break;
                case 0:
    default:
                    self->unk40 = 0xB;
                    break;
                }
                fn_8003CE84((const void*)(lbl_802B2900),self);
                fn_80107464();
                fn_80109004();
                fn_8010E7D8();
                fn_801050A4();
                fn_80114CD8();
                fn_801274A4();
                fn_8005760C();
                fn_80044770();
                fn_800714F8();
                fn_800956EC();
                fn_80127190();
                self->unk34 = 4;
                return;
            }
            if (lbl_802A2D20[0xA8] != 0) {
                lbl_802995E0.unk1e = 1;
                p = find_def(g->unk13c);
                if (p->unk6 != 0) {
                    p = find_def(g->unk13c);
                    fn_800A9C40(p->unk6);
                    self->unk34 = 0x13;
                    return;
                }
                fn_8001B2C4();
                switch (lbl_802995E0.unk1d) {
                case 1:
                    self->unk40 = 0xD;
                    self->unk34 = 4;
                    return;
                case 2:
                    self->unk40 = 0x1E;
                    self->unk34 = 4;
                    return;
                case 0:
    default:
                    self->unk34 = 0x17;
                    return;
                }
            }
            fn_800C29C4();
            p = find_def(g->unk13c);
            {
                int c = (p->unk2 == 0);
                if (c) {
                    p = find_def(g->unk13c);
                    c = (p->unk3 != 0);
                }
                self->unk34 = c ? 0x11 : 0x12;
            }
            return;
        case 0:
    default:
            if (self->unk8 != 0) {
                break;
            }
            if (fn_8001AFCC() != 0) {
                break;
            }
            g->unk14c = 1;
            fn_8001D398(7);
            return;
        }
    }
    case 17:
        if (fn_8001AF34() != 0) {
            break;
        }
        lbl_80386148 = 1;
        self->unk80 = (Eff*)fn_8005F470(self, self->unk5a, 0, 1);
        self->unk78 = *(u32*)self->unk80;
        self->unk34 = 0x12;
        /* fall through */
    case 18: {
        Game* g = &lbl_802A2B60;
        if (self->unk80 != 0 && *(u32*)self->unk80 == self->unk78) {
            break;
        }
        self->unk80 = 0;
        g->unk1a9 = 1;
        p = find_def(g->unk13c);
        if (p->unk5 != 0) {
            self->unk94 = 0;
            p = find_def(g->unk13c);
            fn_800A9C40(p->unk5);
            self->unk34 = 0x13;
            return;
        }
        p = find_def(g->unk13c);
        if (p->unk2 != 0) {
            fn_8003CE84((const void*)(lbl_802B2900),self);
            self->unk34 = 0x17;
            return;
        }
        self->unk34 = 0x15;
        return;
    }
    case 19:
        if ((lbl_802A2B60.unk142 < 8) != 0) {
            break;
        }
        fn_800AA0B8((int*)(&out));
        switch (out) {
        case 5:
            if (self->unk94 != 0) {
                break;
            }
            if (fn_8001AF34() != 0) {
                break;
            }
            self->unk94 = 1;
            lbl_80386148 = 1;
            self->unk80 = (Eff*)fn_8005F470(self, self->unk5a, 0, 1);
            self->unk78 = *(u32*)self->unk80;
            break;
        }
        self->unk34 = 0x14;
        break;
    case 20: {
        Game* g = &lbl_802A2B60;
        s8 v;
        if (self->unk80 != 0 && *(u32*)self->unk80 == self->unk78) {
            break;
        }
        self->unk80 = 0;
        if (g->unk1a8 != 0) {
            break;
        }
        fn_800AA0B8((int*)(&out));
        self->unk34 = 0x13;
        switch (out) {
        case 1:
            fn_8001D398(7);
            fn_800A9C40(5);
            return;
        case 7:
            fn_8001D398(7);
            fn_800A9C40(6);
            return;
        case 0x15:
            fn_8001D398(7);
            fn_800A9C40(0x14);
            return;
        case 0x1C:
            fn_8001D398(7);
            fn_800A9C40(0x1B);
            return;
        }
        if (lbl_802995E0.unk1e != 0) {
            fn_8003CE84((const void*)(lbl_802B2900),self);
            v = lbl_802995E0.unk1d;
            if (v == 1) {
                fn_8001B2C4();
                self->unk40 = 0xD;
                self->unk34 = 4;
                return;
            }
            if (v == 2) {
                fn_8001B2C4();
                self->unk40 = 0x1E;
                self->unk34 = 4;
                return;
            }
            self->unk34 = 0x17;
            return;
        }
        p = find_def(g->unk13c);
        if (p->unk2 != 0) {
            fn_8003CE84((const void*)(lbl_802B2900),self);
            self->unk34 = 0x17;
            return;
        }
        self->unk34 = 0x15;
        return;
    }
    case 21: {
        Game* g = &lbl_802A2B60;
        u8 v;
        u8 m;
        v = g->unk13f;
        m = 0;
        if (v != 1 && v != 2) {
            if (v != lbl_80223560[self->unk5a * 0x14 + 5]) {
                m = 1;
            }
        } else {
            m = 1;
        }
        self->unk5b = (m != 0);
        if (self->unk5b != 0) {
            fn_8003CE84((const void*)(lbl_802B2900),self);
        }
        fn_8001D4C4();
        {
            Game* g2 = &lbl_802A2B60;
            p = find_def(g2->unk13c);
            fn_8001D5B4((void*)((void*)p->unk1));
            p = find_def(g2->unk13c);
            self->unk5a = p->unk1;
        }
        self->unk34 = 0xE;
        break;
    }
    case 22:
        if (lbl_802A2B60.unk142 < 7) {
            break;
        }
        fn_8003CE84((const void*)(lbl_802B2900),self);
        fn_80107464();
        fn_80109004();
        fn_8010E7D8();
        fn_801050A4();
        fn_80114CD8();
        fn_801274A4();
        fn_8005760C();
        fn_80044770();
        fn_800714F8();
        fn_800956EC();
        fn_80127190();
        {
            Game* g = &lbl_802A2B60;
            if (g->unk14c != 0) {
                fn_8003CE84((const void*)(lbl_802B2900),self);
                switch (g->unk14c) {
                case 2:
                    self->unk40 = 1;
                    break;
                case 3:
                    self->unk40 = 2;
                    break;
                case 0:
    default:
                    self->unk40 = 0x1E;
                    break;
                }
                self->unk34 = 4;
                return;
            }
        }
        self->unk34 = 0x17;
        break;
    case 23: {
        Game* g = &lbl_802A2B60;
        if (self->unk8 != 0) {
            break;
        }
        if (fn_8001AFCC() != 0) {
            break;
        }
        fn_80107464();
        fn_80109004();
        fn_8010E7D8();
        fn_801050A4();
        fn_80114CD8();
        fn_801274A4();
        fn_8005760C();
        fn_80044770();
        fn_800714F8();
        fn_800956EC();
        fn_80127190();
        (void)g;
        CREATE(self, 0);
        self->unk34 = 0x18;
        /* fall through */
    }
    case 24: {
        if (lbl_80385B9C->unk88->unk54 != 0) {
            break;
        }
        switch (lbl_802995E0.unk1b) {
        case 1: {
            u8 v;
            args[0] = 1;
            v = lbl_802995E0.unk1d;
            if (v == 0) {
                args[1] = 1;
            } else if (v == 2) {
                args[1] = 2;
            }
            fn_8001A938(self, base + 0x64, 2, args);
            self->unk34 = 0x19;
            return;
        }
        case 2:
            args[0] = 0;
            fn_8001A938(self, base + 0x64, 1, args);
            self->unk34 = 0x19;
            return;
        case 0:
    default:
            return;
        }
    }
    case 25: {
        Game* g;
        if (self->unk8 != 0) {
            break;
        }
        KILL(self);
        switch (lbl_802995E0.unk1b) {
        case 1:
            fn_8001D560();
            if (lbl_802A2D20[0xA8] != 0) {
                fn_8001B2C4();
                self->unk40 = 0xB;
                self->unk34 = 4;
                return;
            }
            g = &lbl_802A2B60;
            p = find_def(g->unk13c);
            {
                s8 f = p->unk9;
                if (f != 0) {
                    fn_80016FA8();
                    fn_800C2E18(self, f);
                    self->unk34 = 0x1A;
                    return;
                }
            }
            p = find_def(g->unk13c);
            if (p->unk2 == 2) {
                fn_8001B2C4();
                self->unk34 = 0x1F;
                return;
            }
            self->unk34 = 0x1B;
            return;
        case 2: {
            u8 v;
            v = lbl_802995E0.unk1c;
            if (v == 0) {
                fn_8001D83C();
                self->unk34 = 0xC;
                return;
            }
            if (v == 1) {
                self->unk40 = v;
                self->unk34 = 4;
                return;
            }
            if (v == 3) {
                self->unk34 = 0;
                self->unk40 = 0;
                return;
            }
            return;
        }
        case 0:
    default:
            return;
        }
    }
    case 26: {
        Game* g = &lbl_802A2B60;
        if (self->unk8 != 0) {
            break;
        }
        p = find_def(g->unk13c);
        if (p->unk2 == 2) {
            self->unk34 = 0x1C;
            break;
        }
        self->unk34 = 0x1B;
        break;
    }
    case 27: {
        Game* g = &lbl_802A2B60;
        u8 v;
        if (self->unk8 != 0) {
            break;
        }
        if (lbl_802995E0.unk1b == 1 && lbl_802995E0.unk1d == 1) {
            fn_8001B2C4();
            self->unk40 = 0xD;
            self->unk34 = 4;
            break;
        }
        p = find_def(g->unk13c);
        g->unk13c = p->unk1;
        v = g->unk13c;
        p = find_def(v);
        self->unk5a = p->unk1;
        fn_8001D5B4((void*)((void*)g->unk13c));
        g->unk148 = 0;
        v = g->unk13c;
        p = find_def(v);
        {
            s8 f = p->unk7;
            if (f != 0) {
                fn_80016FA8();
                fn_800C2E18(self, f);
            }
        }
        self->unk34 = 7;
        break;
    }
    case 28:
        if (self->unk8 != 0) {
            break;
        }
        CREATE(self, 0);
        self->unk34 = 0x1D;
        break;
    case 29:
        if (lbl_80385B9C->unk88->unk54 != 0) {
            break;
        }
        args[0] = 3;
        fn_8001A938(self, base + 0x64, 2, args);
        self->unk34 = 0x1E;
        break;
    case 30:
        if (self->unk8 != 0) {
            break;
        }
        KILL(self);
        self->unk34 = 0x1F;
        break;
    case 31:
        if (self->unk8 != 0) {
            break;
        }
        fn_80016FA8();
        fn_800C2E18(self, 9);
        self->unk34 = 0x20;
        break;
    case 32:
        if (self->unk8 != 0) {
            break;
        }
        self->unk40 = 0x1E;
        self->unk34 = 4;
        break;
    case 0:
    default:
        break;
    }
}
