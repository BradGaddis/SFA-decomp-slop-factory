typedef unsigned int u32;
typedef signed int s32;
typedef void (*Fn)(void);

extern Fn _ctors[];
extern void *fn_7_1C0(u32);
extern void *fn_7_49C0(u32, u32);
extern void *fn_7_90C0(u32);

typedef struct {
    u32 a;
    u32 b;
    u32 c;
    s32 type;
    u32 d;
} Hdr;

extern Hdr lbl_8029E440;

void _prolog(void)
{
    Fn *p = _ctors;
    while (*p) {
        (*p)();
        p++;
    }
    switch (lbl_8029E440.type) {
    case 0:
        lbl_8029E440.b = (u32)fn_7_1C0(lbl_8029E440.a);
        break;
    case 1:
    case 2:
        lbl_8029E440.b = (u32)fn_7_49C0(lbl_8029E440.a, lbl_8029E440.d);
        break;
    case 3:
        lbl_8029E440.b = (u32)fn_7_90C0(lbl_8029E440.a);
        break;
    }
}
