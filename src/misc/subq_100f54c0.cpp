// @ 0x100f54c0 open 35% other: only the bottom-up summary merge of the two symbols is reconstructed (BV unions, flag ANDs, SSRTREE merges); the original's two-getter-per-property flow, its shared zero-everything tail and the 604-byte cold area are not recovered, and only the 2008 compiler has this function by name.
// misc.obj: merge the interprocedural interface summary of one function symbol into another.
#include "tuple.h"

struct tagBV {
    void *head;               // 0x00
    unsigned char pool;       // 0x04
};

struct tagSSRTREE;

class BottomUpInformation {
    unsigned char field_0[0x10];
    tagBV *ipKilledRegsBv;         // 0x10
    tagBV *ipNotGlobalParamsBv;    // 0x14
    tagBV *ipReturnedParamsBv;     // 0x18
    tagBV *ipKillDerefParamsBv;    // 0x1c
    tagBV *ipRefDerefParamsBv;     // 0x20
    void *ipParamPtrGSInfo;        // 0x24
    unsigned ipSecureParamsBv;     // 0x28
    unsigned deadParamMap;        // 0x2c
    unsigned char field_30[9];
    unsigned char flags39;        // 0x39
    unsigned char flags3a;        // 0x3a
    unsigned char flags3b;        // 0x3b
    bool CanReadRealValue();
    bool CanWriteRealValue();
public:
    tagBV *get_ipRefDerefParamsBv();
    tagBV *get_ipKillDerefParamsBv();
    bool get_ipNoUnknownKills();
    bool get_ipNoUnknownRefs();
    bool get_ipSafeGlobalNotKilled();
    bool get_ipSafeGlobalNotRefd();
    bool get_ipNoGlobalStateMods();
    bool get_ipNoGlobalStateRefs();
    bool get_ipHasOnlyCanCseIntrinsics();
    tagSSRTREE *get_ipKilledGlobs();
    tagSSRTREE *get_ipRefdGlobs();
    tagSSRTREE *get_ipKilledSafeGlobs();
    tagSSRTREE *get_ipRefdSafeGlobs();
    void set_ipNoUnknownKills(bool);
    void set_ipNoUnknownRefs(bool);
    void set_ipSafeGlobalNotKilled(bool);
    void set_ipSafeGlobalNotRefd(bool);
    void set_ipNoGlobalStateMods(bool);
    void set_ipNoGlobalStateRefs(bool);
    void set_ipHasOnlyCanCseIntrinsics(bool);
};

struct tagCALLGRAPHNODE {
    int field_0;
    tagSYMBOL *sym;           // 0x04
    char field_8[0x48];
    BottomUpInformation bui;  // 0x50
};

struct tagSYMBOL {
    char field_0[0x58];
    tagCALLGRAPHNODE *info;    // 0x58
};

void __fastcall SbvOr(tagBV *, tagBV *);
void __fastcall SbvFree(tagBV *);
tagBV *__fastcall BvAllocPbv(int);
void __fastcall SsrTreePopulateBvSyms(tagSSRTREE *, tagBV *);
tagSSRTREE *__fastcall SsrTreeAddTreeToTree(tagBV *, tagSSRTREE *);

void __fastcall MscMergeFuncInterf(tagSYMBOL *a, tagSYMBOL *b)
{
    BottomUpInformation *ai = &a->info->bui;
    BottomUpInformation *bi = &b->info->bui;

    if (ai->get_ipRefDerefParamsBv() != 0 && bi->get_ipRefDerefParamsBv() != 0)
        SbvOr(bi->get_ipRefDerefParamsBv(), ai->get_ipRefDerefParamsBv());
    if (ai->get_ipKillDerefParamsBv() != 0 && bi->get_ipKillDerefParamsBv() != 0)
        SbvOr(bi->get_ipKillDerefParamsBv(), ai->get_ipKillDerefParamsBv());

    if (ai->get_ipNoUnknownKills() && !bi->get_ipNoUnknownKills())
        ai->set_ipNoUnknownKills(false);
    if (bi->get_ipKilledGlobs()) {
        tagBV *tmp = BvAllocPbv(8);
        tmp->pool = 8;
        SsrTreePopulateBvSyms(bi->get_ipKilledGlobs(), tmp);
        SsrTreeAddTreeToTree(tmp, bi->get_ipKilledGlobs());
        SbvFree(tmp);
    }
    if (ai->get_ipNoUnknownRefs() && !bi->get_ipNoUnknownRefs())
        ai->set_ipNoUnknownRefs(false);
    if (bi->get_ipRefdGlobs()) {
        tagBV *tmp = BvAllocPbv(8);
        tmp->pool = 8;
        SsrTreePopulateBvSyms(bi->get_ipRefdGlobs(), tmp);
        SsrTreeAddTreeToTree(tmp, bi->get_ipRefdGlobs());
        SbvFree(tmp);
    }
    if (ai->get_ipSafeGlobalNotKilled() && !bi->get_ipSafeGlobalNotKilled())
        ai->set_ipSafeGlobalNotKilled(false);
    if (bi->get_ipKilledSafeGlobs()) {
        tagBV *tmp = BvAllocPbv(8);
        tmp->pool = 8;
        SsrTreePopulateBvSyms(bi->get_ipKilledSafeGlobs(), tmp);
        SsrTreeAddTreeToTree(tmp, bi->get_ipKilledSafeGlobs());
        SbvFree(tmp);
    }
    if (ai->get_ipSafeGlobalNotRefd() && !bi->get_ipSafeGlobalNotRefd())
        ai->set_ipSafeGlobalNotRefd(false);
    if (bi->get_ipRefdSafeGlobs()) {
        tagBV *tmp = BvAllocPbv(8);
        tmp->pool = 8;
        SsrTreePopulateBvSyms(bi->get_ipRefdSafeGlobs(), tmp);
        SsrTreeAddTreeToTree(tmp, bi->get_ipRefdSafeGlobs());
        SbvFree(tmp);
    }
    if (ai->get_ipNoGlobalStateMods() && !bi->get_ipNoGlobalStateMods())
        ai->set_ipNoGlobalStateMods(false);
    if (ai->get_ipNoGlobalStateRefs() && !bi->get_ipNoGlobalStateRefs())
        ai->set_ipNoGlobalStateRefs(false);
    if (ai->get_ipHasOnlyCanCseIntrinsics() && bi->get_ipHasOnlyCanCseIntrinsics())
        return;
    ai->set_ipHasOnlyCanCseIntrinsics(false);
}
