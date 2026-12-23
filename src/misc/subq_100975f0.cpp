// @ 0x100975f0 open 75%
// partial: tuple loop and parameter marking reconstructed; the TK_CALL/TK_BRANCH callee-flag tail and the exact switch case bodies are missing
// MscTrackParameterAndFunctionUsage from misc.obj: marks parameters that are
// referenced and callees that are used (adapted from the 2005 reference, c2/misc.c:368,
// to the 2012 field offsets read off the disassembly).
struct SSR {
    char field_0[0x20];
    unsigned flags;                             // +0x20
};

struct SYM {
    char field_0[8];
    int kind;                                   // +8, 5 = SK_PARAM
    char field_c[4];
};

struct SYMBASE {
    char field_0[4];
    SSR *ssr;                                   // +4
    int kind;                                   // +8
};

struct TUPLE {
    int field_0;
    TUPLE *next;                                // +4
    unsigned long opcode;                       // +8
    unsigned char kind;                         // +0xc
    unsigned char iflags;                       // +0xd
    char field_e[0x16];
    SYM *sym;                                   // +0x24
    char field_28[8];
    TUPLE *src;                                 // +0x30
    TUPLE *dst;                                 // +0x34
    char field_38[4];
    TUPLE *eh_aux;                              // +0x3c
};

struct tagFUNC {
    char field_0[8];
    TUPLE **firstblock;                         // +8: first block
    char field_c[0xd8];
    unsigned field_e4;                          // flags
};

extern __declspec(thread) void *tls_0[];         // thread block, index through tls_index
extern __declspec(thread) int tls_f5e0;
extern int tls_index;
extern int inDstSaved;                          // MscNeedToCleanupParameterAppearances

TUPLE *FindNext(TUPLE *t, unsigned char kind);
void __fastcall MscClearParamUsedAttrib(TUPLE *entry);
void __fastcall MscTrackParameterAndFunctionUsage(tagFUNC *f);

#define T_NEXT(t) ((t)->next)
#define T_KIND(t) ((t)->kind)
#define T_OP(t) ((t)->opcode)
#define T_SRC(t) ((t)->src)
#define T_DST(t) ((t)->dst)
#define TK_EA 1
#define TK_INDIR 2
#define TK_REG 3
#define TK_SYM 4
#define TK_DATAADDR 5
#define TK_ENTRY 0x17
#define TK_CALL 0x577
#define TK_BRANCH 0x579
#define OPPUSHSTATE 0x579
#define OPSIDEEFFECT 0x577
#define SK_PARAM 5

void __fastcall MscTrackParameterAndFunctionUsage(tagFUNC *f)
{
    TUPLE *t;
    TUPLE *l;
    TUPLE *entry;
    int inDst;

    if ((f->field_e4 & 0x80000) == 0) {
        entry = FindNext(*f->firstblock, TK_ENTRY);
        MscClearParamUsedAttrib(entry);
    }
    for (t = (*f->firstblock)->next; t != 0; t = T_NEXT(t)) {
        if ((t->iflags & 1) == 0 || T_KIND(t) == TK_ENTRY)
            continue;
        if (T_OP(t) == OPPUSHSTATE) {
            TUPLE *aux = t->eh_aux;
            MscTrackParameterAndFunctionUsage((tagFUNC *)((TUPLE **)aux)[1]);
            continue;
        }
        inDst = 0;
        l = T_SRC(t);
        for (;;) {
            if (l == 0) {
                if (inDst)
                    break;
                l = T_DST(t);
                inDst++;
                if (l == 0)
                    break;
            }
            switch (T_KIND(l)) {
            case TK_EA: case TK_INDIR: {
                SYM *sym = l->sym;
                if (sym == 0 || ((SYMBASE *)sym->field_0[8])->kind != SK_PARAM) {
                    l = T_NEXT(l);
                } else if (inDst == 1 && T_OP(t) == OPSIDEEFFECT) {
                    l = T_NEXT(l);
                    inDstSaved = inDst;
                } else {
                    ((SYMBASE *)sym->field_0[8])->ssr->flags |= 0x100;
                    l = T_NEXT(l);
                }
                break;
            }
            case TK_REG: case TK_SYM: case TK_DATAADDR: {
                SYM *sym = (SYM *)l;
                if (sym == 0 || ((SYMBASE *)sym->field_0[8])->kind != SK_PARAM) {
                    l = T_NEXT(l);
                } else if (inDst == 1 && T_OP(t) == OPSIDEEFFECT) {
                    l = T_NEXT(l);
                    inDstSaved = inDst;
                } else {
                    ((SYMBASE *)sym->field_0[8])->ssr->flags |= 0x100;
                    l = T_NEXT(l);
                }
                break;
            }
            default:
                l = T_NEXT(l);
            }
        }
    }
}
