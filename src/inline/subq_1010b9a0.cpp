// inline.obj: ConsiderCandidate - decide whether a call candidate can be inlined and inline it.
struct tagCANDIDATES {
    char field_0[4];
    void *call;          // 0x04
};
struct tagTUPLELIST;
struct tagFUNC {
    char field_0[0x48];
    int field_48;        // 0x48
};
struct ThreadState {
    char field_0[0xdcb0];
    int field_dcb0;      // 0xdcb0
    int field_dcb4;
    int field_dcb8;
    int field_dcbc;      // 0xdcbc
};
extern __declspec(thread) ThreadState tls_8;
extern void *global_symtab_lock;

int __fastcall InDPStubProcessing(void *);
int __fastcall ShouldInlineCallTuple(void *, void *, int, int, int, void *, void *);
void *__fastcall GetCandidateInsertionPoint(void *, void *, void *);
void *__fastcall GetInlinee(void *, void *, void *, void *, void *, void *);
int __fastcall ShouldInlineInlinee(void *, void *, void *, void *, void *);
void *__fastcall LinVirtualToLineRange(int);
void __fastcall MergeInlineeLexicalScope(void *, void *);
int __fastcall InlineInlinee(void *, void *, void *, void *, void *, void *);
int __fastcall LinSetInlineeLineNumber(void *, void *, int);
void __fastcall LinReleaseInlineeLineNumber(void *, void *);
int __fastcall SSGetEEAlwaysPartialInline(void *);
extern int InlineLog;

// @ 0x1010b9a0 open 37% partial: only the candidate/call setup, the InDPStubProcessing gate, ShouldInlineCallTuple/GetCandidateInsertionPoint/GetInlinee/ShouldInlineInlinee/InlineInlinee chain and the line-number release are sketched; most block conditions and the cold printf/log path are not
int __fastcall ConsiderCandidate(tagCANDIDATES *cand, tagFUNC *func, int a, int b, long *c,
                                 unsigned char *d, int e, int f, __int64 g, tagTUPLELIST **h)
{
    void *call = cand->call;
    unsigned short n = *(unsigned short *)((char *)call + 0x20);
    tls_8.field_dcbc = n;
    if (n != 0)
        tls_8.field_dcb0 = n + func->field_48;
    void *src = *(void **)((char *)call + 0x30);
    void *sym = 0;
    if (((unsigned char *)src)[0xc] == 4)
        sym = *(void **)((char *)src + 0x24);
    InDPStubProcessing((char *)&tls_8 + 0x850);
    if (ShouldInlineCallTuple(cand, func, (int)d, e, a, (void *)b, src)) {
        int *insert = (int *)GetCandidateInsertionPoint(func, call, 0);
        if (insert != 0) {
            void *inl = GetInlinee(cand, func, insert, (void *)e, (void *)f, 0);
            if (inl != 0) {
                if (ShouldInlineInlinee(inl, insert, (void *)e, (void *)f, func))
                    ;
                if (InlineInlinee(inl, insert, func, (void *)e, (void *)f, 0)) {
                    if (!LinSetInlineeLineNumber(inl, func, a) && !InDPStubProcessing(0)) {
                        LinReleaseInlineeLineNumber(inl, func);
                        return 1;
                    }
                }
            }
        }
    }
    if (InlineLog != 0)
        SSGetEEAlwaysPartialInline(sym);
    return 0;
}





