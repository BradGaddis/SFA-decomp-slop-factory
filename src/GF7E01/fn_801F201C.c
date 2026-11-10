typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef signed char s8;
typedef short s16;
typedef int s32;
typedef long long s64;

extern void fn_801F1760(void *);

void fn_801F201C(u32 *self, u32 *param_2) {
    u32 *p;
    u32 *q;
    u32 *u;
    u32 *node;
    u32 *tmp;
    u32 h;
    u32 sz;
    u32 off;
    u32 back;
    u32 t;
    s32 flag;

    p = (u32 *) ((u8 *) param_2 - 8);
    h = p[0];
    sz = h & 0xfffffff8;
    p[0] = h & 0xfffffffd;
    q = (u32 *) (p[1] & 0xfffffffe);
    tmp = (u32 *) ((u8 *) p + sz);
    tmp[0] = tmp[0] & 0xfffffffb;
    tmp[-1] = sz;
    off = (q[3] & 0xfffffff8) - 4;
    node = *(u32 **) ((u8 *) q + off);
    if (node != 0) {
        p[2] = node[2];
        *(u32 *) (p[2] + 0xc) = (u32) p;
        p[3] = *(u32 *) ((u8 *) q + off);
        *(u32 *) (*(u32 *) ((u8 *) q + off) + 8) = (u32) p;
        *(u32 **) ((u8 *) q + off) = p;
        node = *(u32 **) ((u8 *) q + off);
        if ((node[0] & 4) == 0) {
            back = node[-1];
            if ((back & 2) != 0) {
                u = node;
            } else {
                u = (u32 *) ((u8 *) node - back);
                u[0] = u[0] & 7;
                u[0] = u[0] | ((back + (node[0] & 0xfffffff8)) & 0xfffffff8);
                if ((u[0] & 2) == 0) {
                    t = back + (node[0] & 0xfffffff8);
                    *(u32 *) ((u8 *) u + t - 4) = t;
                }
                if (*(u32 **) ((u8 *) q + off) == node) {
                    *(u32 *) ((u8 *) q + off) = node[3];
                }
                *(u32 *) (node[3] + 8) = node[2];
                *(u32 *) (*(u32 *) (node[3] + 8) + 0xc) = node[3];
            }
        } else {
            u = node;
        }
        *(u32 **) ((u8 *) q + off) = u;
        node = *(u32 **) ((u8 *) q + off);
        h = node[0];
        sz = h & 0xfffffff8;
        tmp = (u32 *) ((u8 *) node + sz);
        t = tmp[0];
        if ((t & 2) == 0) {
            node[0] = h & 7;
            sz = sz + (t & 0xfffffff8);
            node[0] = node[0] | (sz & 0xfffffff8);
            if ((node[0] & 2) == 0) {
                *(u32 *) ((u8 *) node + sz - 4) = sz;
            }
            if ((node[0] & 2) == 0) {
                *(u32 *) ((u8 *) node + sz) = *(u32 *) ((u8 *) node + sz) & 0xfffffffb;
            } else {
                *(u32 *) ((u8 *) node + sz) = *(u32 *) ((u8 *) node + sz) | 4;
            }
            if (*(u32 **) ((u8 *) q + off) == tmp) {
                *(u32 *) ((u8 *) q + off) = tmp[3];
            }
            if (*(u32 **) ((u8 *) q + off) == tmp) {
                *(u32 *) ((u8 *) q + off) = 0;
            }
            *(u32 *) (tmp[3] + 8) = tmp[2];
            *(u32 *) (tmp[2] + 0xc) = tmp[3];
        }
    } else {
        *(u32 **) ((u8 *) q + off) = p;
        p[2] = (u32) p;
        p[3] = (u32) p;
    }
    sz = **(u32 **) ((u8 *) q + off) & 0xfffffff8;
    if (q[2] < sz) {
        q[2] = sz;
    }
    flag = 0;
    if ((q[4] & 2) == 0 && (q[4] & 0xfffffff8) == (q[3] & 0xfffffff8) - 0x18) {
        flag = 1;
    }
    if (flag != 0) {
        node = (u32 *) q[1];
        if (node == q) {
            node = 0;
        }
        if ((u32 *) *self == q) {
            *self = (u32) node;
        }
        if (node != 0) {
            node[0] = q[0];
            *(u32 *) (node[0] + 4) = (u32) node;
        }
        q[1] = 0;
        q[0] = 0;
        fn_801F1760(q);
    }
}
