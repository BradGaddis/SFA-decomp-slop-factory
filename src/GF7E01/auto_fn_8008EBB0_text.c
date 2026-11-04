typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct {
    u8 pad00[0x38];
    s16 f38;
    s16 f3a;
    s8 f3c;
    s8 f3d;
    s16 f3e;
    s32 f40;
    s32 f44;
    s32 f48;
    u8 pad4c[0x10];
    u16 f5c;
} Obj;

extern u32 lbl_80385B04;
extern f32 lbl_803885B8;
extern u8 lbl_8022244C[];
extern u8 lbl_802B2900[];
extern u8 lbl_8020B3F4[];
extern u8 lbl_8020B408[];

void fn_8018E534(s16, void*);
void fn_8018E7A0(s16);
void fn_8018E0AC(s16);
void fn_8018E7A8(s16);
void fn_8018DB88(s16);
void fn_8018DA10(s16, u32, u32);
void fn_8018E754(s16, f32);
void fn_8003CFD0(void*, void*);
void fn_8001747C(const void*, ...);

void fn_8008EBB0(Obj* p)
{
    s32 t;
    u16 s;
    s32 u;

    fn_8018E534(p->f38, (u8*)p + 0x4c);
    if (p->f3d == 0) {
        t = p->f40;
        if (t < 0x012BED40) {
            p->f40 = t + lbl_80385B04;
        }
    }
    if (p->f3c == 0 && p->f5c == 3) {
        fn_8018E7A0(p->f38);
        p->f3c = 1;
    }
    if (p->f3e == 1) {
        s = p->f5c;
        if (s == 3) {
            p->f3e = 5;
        } else if (s == 2) {
            p->f3e = 2;
        }
    }
    if (p->f3e == 3) {
        s = p->f5c;
        if (s == 3) {
            p->f3e = 5;
        } else if (s == 2) {
            fn_8018E0AC(p->f38);
            fn_8001747C(lbl_8020B3F4, p->f38);
        }
    }
    if (p->f3e == 4) {
        s = p->f5c;
        if (s == 3) {
            p->f3e = 5;
            p->f48 = 0;
        } else {
            t = p->f48;
            if (t >= 0x3c) {
                if (s == 2) {
                    fn_8018E7A8(p->f38);
                    fn_8018DB88(p->f38);
                    fn_8018DA10(p->f38, *(u32*)(lbl_8022244C + p->f3a * 12), 0);
                    fn_8018E754(p->f38, lbl_803885B8);
                    p->f48 = 0;
                    fn_8001747C(lbl_8020B408, p->f38);
                }
            } else {
                p->f48 = t + 1;
            }
        }
    }
    u = p->f44;
    if (u > 0) {
        p->f44 = u - lbl_80385B04;
    } else if (p->f3e == 7) {
        p->f3e = 0;
    }
    if (p->f5c == 0) {
        p->f3e = 0;
    }
    if (p->f3e == 0) {
        fn_8003CFD0(lbl_802B2900, p);
    }
}
