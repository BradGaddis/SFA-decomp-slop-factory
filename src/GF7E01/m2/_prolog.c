typedef unsigned int u32;
typedef signed int s32;
typedef void (*Fn)(void);

extern Fn _ctors[];
extern void *fn_6_B18(s32, u32);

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
    void *r;
    Fn *p = _ctors;
    while (*p) {
        (*p)();
        p++;
    }
    switch (lbl_8029E440.type) {
    case 1:
        r = fn_6_B18(lbl_8029E440.a, lbl_8029E440.d);
        break;
    case 2:
        break;
    case 3:
        break;
    }
    lbl_8029E440.b = (u32)r;

}
