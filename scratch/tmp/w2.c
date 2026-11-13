#include "types.h"
extern s16 lbl_802974B0[];
extern u32 fn_801B46BC(u8 *, s32, u32);
extern s32 fn_801B48A8();
u32 fn_801B4958(u8 *arg0, s32 arg1, s32 arg2) {
    u8 *base; u8 *p; u32 word; u32 next; u32 value; u32 t; u32 v; u32 n; u32 m;
    s16 entry; s32 bit; s32 count; s32 off; s32 flags; void *r;
    base = (u8 *) ((u32) arg0 & 0xFFFFFFFC);
    bit = ((u32) arg0 - (u32) base) * 8;
    word = *(u32 *) base;
    next = *(u32 *) (base + 4);
    t = word << bit;
    if (bit != 0) { value = t | (next >> (0x20 - bit)); word = next << bit; }
    else { value = t; word = next; }
    next = *(u32 *) (base + 8);
    base += 0xC;
    if (value != 0x101) return 0;
    if (bit >= 0x1B) {
        bit -= 0x1B;
        word = next;
        if (bit != 0) { word = next << bit; }
        next = *(u32 *) base; base += 4;
    } else { word = word << 5; bit += 5; }
    v = word >> 31;
    if (bit == 0x1F) { word = next; next = *(u32 *) base; base += 4; bit = 0; }
    else { word = word << 1; bit += 1; }
    if (v != 0) return 0;
    v = word >> 31;
    if (bit == 0x1F) { word = next; next = *(u32 *) base; base += 4; bit = 0; }
    else { word = word << 1; bit += 1; }
    if (v == 0) return 0;
    v = word >> 27;
    if (bit > 0x1B) v |= next >> (0x3B - bit);
    if (v != 7) return 0;
    bit += 5;
    if (bit >= 0x20) { bit -= 0x20; word = next << bit; next = *(u32 *) base; base += 4; }
    else word = word << 5;
    count = arg2 - 1;
loop:
    v = word >> 21;
    if (bit > 0x15) v |= next >> (0x35 - bit);
    if (v == 8) {
        bit += 0xB;
        if (bit >= 0x20) { bit -= 0x20; word = next << bit; next = *(u32 *) base; base += 4; }
        else word = word << 11;
        count -= 0x21;
        if (count > 0x21) goto loop;
    }
    if ((count <= 0) || (count > 0x21)) return 0;
    entry = lbl_802974B0[count];
    n = entry & 0xFF;
    m = 0x20 - n;
    if (bit >= (s32) m) {
        bit -= m;
        if (bit != 0) { word |= next >> (n - bit); v = word >> m; word = next << bit; }
        else { v = word >> m; word = next; }
        next = *(u32 *) base; base += 4;
    } else { v = word >> m; bit += n; word = word << n; }
    if (v != ((u32) entry >> 8)) return 0;
    v = word >> 27;
    if (bit > 0x1B) v |= next >> (0x3B - bit);
    if (v != 7) return 0;
    bit += 5;
    if (bit >= 0x20) { bit -= 0x20; base += 4; }
    p = base + ((bit + 7) >> 3) - 8;
    off = (s32) ((u32) p - (u32) arg0);
    if (off > arg1) return 0;
for2:
    r = (void *) fn_801B46BC(p, arg1 - off, 0xCC);
    if (r == NULL) return 0;
    flags = fn_801B48A8();
    if (flags & 4) {
        if ((((*(s8 *) ((u8 *) r + 5) << 1) & 6) | ((*(u8 *) ((u8 *) r + 6) >> 7) & 1)) != 3) return 0;
        off = (s32) ((u32) r + 1 - (u32) arg0);
        p = (u8 *) r + 1;
        goto for2;
    }
    if (flags & 0x40) { off = (s32) ((u32) r + 1 - (u32) arg0); p = (u8 *) r + 1; goto for2; }
    if (flags & 0x80) {
        off = (s32) ((u32) r + 4 - (u32) arg0);
        if (off > arg1) {
            return 0;
        }
        goto ret1;
    }
    if (flags & 8) {
        if (*(u8 *) ((u8 *) r + 7) & 0x40) {
            off = (s32) ((u32) r + 7 - (u32) arg0);
            if (off > arg1) {
                return 0;
            }
            goto ret1;
        }
        return 0;
    }
    return 0;
ret1:
    return 1;
}
