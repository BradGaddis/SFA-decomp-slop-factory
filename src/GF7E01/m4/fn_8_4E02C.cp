#include "types.h"

class Inner {
public:
    virtual void v00(u32 arg);
    virtual void v01(u32 arg);
    virtual void v02(u32 arg);
    virtual void v03(u32 arg);
    virtual void v04(u32 arg);
    virtual void v05(u32 arg);
    virtual void v06(u32 arg);
    virtual void v07(u32 arg);
    virtual void v08(u32 arg);
    virtual void v09(u32 arg);
    virtual void v10(u32 arg);
    virtual void v11(u32 arg);
    virtual void v12(u32 arg);
    virtual void v13(u32 arg);
    virtual void v14(u32 arg);
    virtual void v15(u32 arg);
    virtual void v16(u32 arg);
    virtual void v17(u32 arg);
    virtual void v18(u32 arg);
    virtual void v19(u32 arg);
    virtual void v20(u32 arg);
    virtual void v21(u32 arg);
    virtual void v22(u32 arg);
    virtual void v23(u32 arg);
    virtual void v24(u32 arg);
    virtual void v25(u32 arg);
    virtual void v26(u32 arg);
    virtual void v27(u32 arg);
    virtual void v28(u32 arg);
    virtual void v29(u32 arg);
    virtual void v30(u32 arg);
    virtual void v31(u32 arg);
    virtual void v32(u32 arg);
    virtual void v33(u32 arg);
    virtual void v34(u32 arg);
    virtual void v35(u32 arg);
    virtual void v36(u32 arg);
    virtual void v37(u32 arg);
    virtual void v38(u32 arg);
    virtual void v39(u32 arg);
    virtual void v40(u32 arg);
    virtual void v41(u32 arg);
    virtual void v42(u32 arg);
    virtual void v43(u32 arg);
    virtual void v44(u32 arg);
    virtual void v45(u32 arg);
    virtual void v46(u32 arg);
    virtual void v47(u32 arg);
    virtual void v48(u32 arg);
    virtual void v49(u32 arg);
    virtual void v50(u32 arg);
    virtual void v51(u32 arg);
    virtual void v52(u32 arg);
    virtual void v53(u32 arg);
    virtual void v54(u32 arg);
    virtual void v55(u32 arg);
    virtual void v56(u32 arg);
    virtual void v57(u32 arg);
    virtual void v58(u32 arg);
    virtual void v59(u32 arg);
    virtual void v60(u32 arg);
    virtual void v61(u32 arg);
    virtual void v62(u32 arg);
    virtual void v63(u32 arg);
    virtual void v64(u32 arg);
    virtual void v65(u32 arg);
    virtual void v66(u32 arg);
    virtual void v67(u32 arg);
    virtual void v68(u32 arg);
    virtual void v69(u32 arg);
    virtual void v70(u32 arg);
    virtual void v71(u32 arg);
    virtual void v72(u32 arg);
    virtual void v73(u32 arg);
};

struct Outer {
    u8 gap[16];
    Inner* inner;
};

extern "C" void fn_8_4E02C(Outer* self) {
    self->inner->v06((u32)self);
}
