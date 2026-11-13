typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef short s16;
typedef int s32;

typedef struct {
    u8 pad[2];
    s16 count;
    u8 len;
    u8 digits[1];
} Buf;

void fn_801F862C(Buf* __restrict b, s32 idx) {
    Buf *self = b;
    s8 d;
    u8* base;
    u8* p;
    u8* q;
    s32 len;
    s32 carry;
    u8 c;
    u32 t;

    if (idx >= 0) goto main;
zero:
    self->count = 0;
    self->len = 1;
    self->digits[0] = 48;
    return;
main:
    len = self->len;
    if (idx >= len) return;
    base = (u8*)self + idx;
    d = (s8)(base[5] - 48);
    p = base + 5;
    if (d == 5) {
        q = (u8*)self + len;
        q = q + 5;
        do {
            q--;
            if (q <= p) break;
        } while ((s8)*q == '0');
        if (q == p)
            carry = p[-1] & 1;
        else
            carry = 1;
    } else {
        carry = d > 5;
    }
    while (idx != 0) {
        c = *--p;
        carry = c + carry;
        d = (s8)(carry - 48);
        carry = d > 9;
        if (!carry) {
            if (d != 0) {
                *p = d + 48;
                break;
            }
        }
        idx--;
    }
    if (carry) {
        self->count = self->count + 1;
        self->len = 1;
        self->digits[0] = 49;
        return;
    }
    if (idx != 0) {
        self->len = idx;
        return;
    }
    goto zero;
}
