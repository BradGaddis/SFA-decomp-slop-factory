typedef signed int s32;

extern "C" {
s32 fn_8017D288(s32 a);
s32 fn_80181684(s32 a, s32 b);
}

class Base {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2(s32 a);
};

extern "C" s32 fn_8017C99C(s32 p0, s32 p1) {
    s32 v3 = fn_80181684(p0, fn_8017D288(p1));
    if (v3 == 0) {
        return 0;
    }
    *(s32 *)((char *)v3 - 20) = p1;
    ((Base *)p1)->v2(v3);
    return 1;
}
