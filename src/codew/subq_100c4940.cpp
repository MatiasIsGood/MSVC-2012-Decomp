// Emits the exception-information table (EIT) of a function's EH clauses.
struct tagMOD;
struct tagSYMBOL;
struct DATABUF {
    void Write(const char *p, unsigned n);
    void Fixup(unsigned long off, tagSYMBOL *sym, unsigned short kind);
};
struct tagFUNC {
    tagSYMBOL *symbol;
    char field_4[0x68];
    unsigned codeSize;
    char field_70[0x58];
    unsigned maxStack;
    char field_cc[0x1c];
    unsigned flags;
};

// One exception clause record.
struct WVMEH {
    void *a;                                    // 0
    void *b;                                    // 4
    void *c;                                    // 8
    unsigned kind;                              // c
    WVMEH *next;                                // 10
};

struct MethodState {
    char field_0[0x12414];
    WVMEH *ehHead;                              // 12414 (tls 1241c)
    unsigned ehCount;                           // 12418 (tls 12424)
    char field_12420[0x430];
    void *module;                               // 850 of the outer state
};
struct ThreadState { char field_0[8]; MethodState method; };
extern __declspec(thread) ThreadState tls_0;
extern const unsigned short *g_1001abfc;

long __fastcall WvmCoGetLabelOffset(class Tuple *tuple);
unsigned long IMetaClassToken(const char *module, const unsigned short *name);
void __fastcall WvmEmitEITHeader(unsigned count, DATABUF *buf);
void __fastcall WvmEmitEITRecord(unsigned long flags, unsigned long start, unsigned long end,
                                 unsigned long handler, unsigned long handlerEnd, unsigned long token,
                                 int relocate, tagSYMBOL *type, DATABUF *buf);

// @ 0x100c4940 open 81% regalloc: prologue saves edi/esi/ebx in another order and the two branches of the clause loop are interleaved differently; the record arguments are reconstructed from the disassembly and the 2005 reference (MSVC-2005-Decomp c2/codew.c)
void __fastcall WvmEmitEITForEH(tagFUNC *f, long base, DATABUF *buf)
{
    WVMEH *e;

    WvmEmitEITHeader(tls_0.method.ehCount, buf);
    base += 0xc;
    for (e = tls_0.method.ehHead; e != 0; e = e->next) {
        unsigned kind, start1, end1, start2, end2, token;
        int hasToken;
        tagSYMBOL *sym = 0;

        if (e->kind != 0) {
            kind = 4;
            start1 = WvmCoGetLabelOffset((Tuple *)e->a) - base;
            end1 = WvmCoGetLabelOffset((Tuple *)e->b) - base;
            start2 = end1;
            end2 = WvmCoGetLabelOffset((Tuple *)e->c) - base;
            token = IMetaClassToken((char *)tls_0.method.module + 0x2f4, g_1001abfc);
            hasToken = 1;
        } else {
            void *rec = e->a;
            void *r = *(void **)((char *)rec + 0x10);
            void *h = *(void **)rec;

            start1 = WvmCoGetLabelOffset((Tuple *)*(void **)((char *)r + 0x34)) - base;
            if (h != 0) {
                void *q = *(void **)((char *)h + 0x24);
                if (q != 0) {
                    token = *(int *)((char *)*(void **)((char *)q + 0x2c) + 0x18) - base;
                    hasToken = 0;
                    kind = 1;
                    end1 = WvmCoGetLabelOffset((Tuple *)*(void **)((char *)r + 0x3c)) - base;
                    start2 = *(int *)((char *)*(void **)((char *)h + 0x10) + 0x18) - base;
                    end2 = *(int *)((char *)*(void **)((char *)h + 0x1c) + 0x2c) - base;
                } else {
                    void *x = *(void **)((char *)rec + 8);
                    token = IMetaClassToken((char *)tls_0.method.module + 0x2f4, g_1001abfc);
                    kind = 2;
                    hasToken = 1;
                    start2 = *(int *)((char *)*(void **)((char *)x + 4) + 0x18) - base;
                    end2 = *(int *)((char *)*(void **)((char *)x + 0xc) + 0x2c) - base;
                    end1 = start2;
                }
            } else {
                void *x = *(void **)((char *)rec + 8);
                token = IMetaClassToken((char *)tls_0.method.module + 0x2f4, g_1001abfc);
                kind = 2;
                hasToken = 1;
                start2 = *(int *)((char *)*(void **)((char *)x + 4) + 0x18) - base;
                end2 = *(int *)((char *)*(void **)((char *)x + 0xc) + 0x2c) - base;
                end1 = start2;
            }
        }
        WvmEmitEITRecord(kind, start1, end1, start2, end2, token, hasToken, sym, buf);
    }
}

