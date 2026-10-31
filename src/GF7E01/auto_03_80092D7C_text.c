typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef signed short s16; typedef unsigned int u32; typedef signed int s32;
extern s8 *lbl_802C9640[];
s32 fn_80092D7C(u8 *out, s32 id) {
    s8 *p;
    s32 n;
    s32 off;
    s32 i;
    s32 j;
    s16 v;
    s32 r;
    s8 *q;
    if (id < 0 || id >= 0x610) return -1;
    p = lbl_802C9640[id];
    if (p == 0) return -1;
    n = p[2] & 0xff;
    n += (p[3] & 0xff) << 8;
    off = p[0x20] & 0xff;
    off += (p[0x21] & 0xff) << 8;
    off += (p[0x22] & 0xff) << 16;
    off += (p[0x23] & 0xff) << 24;
    q = p + off;
    for (i = 0, j = 0; i < n; i += 2, j++) {
        v = (q[0] & 0xff) + ((q[1] & 0xff) << 8);
        r = (v < 0) ? -1 : (v >> 1);
        q += 0x20;
        out[0x24 + j] = r;
    }
    return n >> 1;
}
