// @ 0x10094f00 open 90%

struct tagFUNC;
struct tagEntry {
    char field_0[8];
    void *module;            // 0x08
    char field_c[0x4c];
    void *cg;                // 0x58
    unsigned flags50;        // 0x5c
    unsigned short size;     // 0x60
};
struct tagCANDIDATES {
    char field_0[4];
    void *entry;             // 0x04
    char field_8[0x14];
    unsigned char flags;     // 0x1c
};
struct WvmFuncFlagsState { int field_0[10]; };

extern __declspec(thread) char tls_0[];
class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;

tagEntry *__fastcall GetCandidateEntry(void *);
void __fastcall WvmInitFuncFlags(tagEntry *);
tagFUNC *__fastcall RdrReadProc(tagEntry *);
int __fastcall SSGetEEAlwaysPartialInline(tagEntry *);
int __fastcall PrepareInlinee(tagFUNC *, tagFUNC *, tagCANDIDATES *, long *, int, int, int, int);
void __fastcall WvmAddFuncFlagState(WvmFuncFlagsState *);
void __fastcall WvmSetFuncFlagState(WvmFuncFlagsState *);
void __fastcall RemoveBESyms(tagFUNC *, int);
void __fastcall GSOpt(int);

tagFUNC *__fastcall GetInlinee(tagCANDIDATES *cand, tagFUNC *f, long *budget, int depth, int p8, int flags, int placeFlag)
{
    void *savedMod = *(void **)(tls_0 + 0x850);
    tagEntry *e = GetCandidateEntry(cand->entry);
    int first = *(int *)(tls_0 + 0xebbc) == 0;
    int savedSpeed = 0;
    tagFUNC *inlinee;
    WvmFuncFlagsState st;
    int savedFlags[10];

    if (first)
        *(void **)(tls_0 + 0xebbc) = savedMod;
    *(void **)(tls_0 + 0x850) = e->module;
    *(void **)(tls_0 + 0x854) = *(void **)((char *)e->module + 4);
    if (*(int *)(tls_0 + 0x1073c) == 0 &&
        ((cand->flags & 0x10) != 0 || SSGetEEAlwaysPartialInline(e) != 0)) {
        savedSpeed = *(int *)(tls_0 + 0xdd08);
        *(int *)(tls_0 + 0xdd08) = *(unsigned *)((char *)e->cg + 0xb7) & 0x800000;
    }
    savedFlags[0] = *(int *)(tls_0 + 0x123f4);
    savedFlags[1] = *(int *)(tls_0 + 0x123f8);
    savedFlags[2] = *(int *)(tls_0 + 0x123fc);
    savedFlags[3] = *(int *)(tls_0 + 0x12404);
    savedFlags[4] = *(int *)(tls_0 + 0x12408);
    savedFlags[5] = *(int *)(tls_0 + 0x1240c);
    savedFlags[6] = *(int *)(tls_0 + 0x12414);
    savedFlags[7] = *(int *)(tls_0 + 0x12418);
    savedFlags[8] = *(int *)(tls_0 + 0x12410);
    st.field_0[0] = savedFlags[0];
    st.field_0[1] = savedFlags[1];
    st.field_0[2] = savedFlags[2];
    st.field_0[3] = savedFlags[3];
    st.field_0[4] = savedFlags[4];
    st.field_0[5] = savedFlags[5];
    st.field_0[6] = savedFlags[6];
    st.field_0[7] = savedFlags[7];
    st.field_0[8] = savedFlags[8];
    WvmInitFuncFlags(e);
    inlinee = RdrReadProc(e);
    if (*(unsigned short *)((char *)e + 0x20) != 0) {
        *(unsigned *)(tls_0 + 0xdcbc) = *(unsigned short *)((char *)e + 0x20);
        *(unsigned *)(tls_0 + 0xdcb0) = *(unsigned short *)((char *)e + 0x20) + *(int *)((char *)f + 0x48);
    } else {
        *(unsigned *)(tls_0 + 0xdcbc) = 0;
    }
    if (*(int *)(tls_0 + 0x1073c) == 0 &&
        ((cand->flags & 0x10) != 0 || SSGetEEAlwaysPartialInline(e) != 0))
        *(int *)(tls_0 + 0xdd08) = savedSpeed;
    if (Ltcg.value != 0) {
        *(void **)(tls_0 + 0x850) = savedMod;
        *(void **)(tls_0 + 0x854) = *(void **)((char *)savedMod + 4);
    }
    if (first)
        *(int *)(tls_0 + 0xebbc) = 0;
    if (((*(unsigned *)((char *)e + 0x5c)) & 0x2000) == 0) {
        if (*(unsigned short *)((char *)e + 0x60) > 0x28)
            *budget -= *(unsigned short *)((char *)e + 0x60);
        *(unsigned *)(tls_0 + 0xeadc) += *(unsigned short *)((char *)e + 0x60);
    }
    if (PrepareInlinee(inlinee, f, cand, budget, depth, p8, flags, placeFlag) != 0) {
        WvmAddFuncFlagState(&st);
        return inlinee;
    }
    if (SSGetEEAlwaysPartialInline(e) != 0) {
        if ((cand->flags & 0x10) == 0) {
            cand->flags |= 0x10;
            PrepareInlinee(inlinee, f, cand, budget, depth, p8, flags, placeFlag);
            return inlinee;
        }
    }
    RemoveBESyms(inlinee, depth);
    if (*(int *)(tls_0 + 0x1073c) != 2) {
        *(int *)(tls_0 + 0x123f4) = savedFlags[0];
        *(int *)(tls_0 + 0x123f8) = savedFlags[1];
        *(int *)(tls_0 + 0x123fc) = savedFlags[2];
        *(int *)(tls_0 + 0x12404) = savedFlags[3];
        *(int *)(tls_0 + 0x12408) = savedFlags[4];
        *(int *)(tls_0 + 0x1240c) = savedFlags[5];
        *(int *)(tls_0 + 0x12414) = savedFlags[6];
        *(int *)(tls_0 + 0x12418) = savedFlags[7];
        *(int *)(tls_0 + 0x12410) = savedFlags[8];
    }
    return 0;
}
