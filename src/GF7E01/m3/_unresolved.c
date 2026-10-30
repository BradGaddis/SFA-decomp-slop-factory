typedef unsigned int u32;
typedef signed int s32;

extern void OSReport(const char *fmt, ...);
extern u32 *fn_8012F93C(void);
extern const char lbl_7_rodata_0[];
extern const char lbl_7_rodata_28[];
extern const char lbl_7_rodata_50[];
extern const char lbl_7_rodata_6C[];

void _unresolved(void)
{
    u32 n;
    u32 *p;
    OSReport(lbl_7_rodata_0);
    OSReport(lbl_7_rodata_28);
    n = 0;
    p = fn_8012F93C();
    while (p != 0 && p != (u32 *)-1 && n++ < 16) {
        OSReport(lbl_7_rodata_50, p, p[0], p[1]);
        p = (u32 *)p[0];
    }
    OSReport(lbl_7_rodata_6C);
}
