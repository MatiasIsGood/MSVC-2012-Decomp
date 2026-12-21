// Stack allocation entry. A symbol page contains a packed sequence of
// 0x64-byte back-end symbols, with a pointer just past the last one.
struct tagSYMBOL {
    char field_0[0x18];
    long offset, size;
    unsigned flags;
    char field_24[0x10];
    unsigned char kind;
    char field_35[11];
    unsigned char alignment, field_41, flags_42;
};
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;
    unsigned char kind, flags, flags_a, flags_b;
    tagSYM *equiv;
    char field_10[0x20];
    unsigned char alignment;
    char field_31[0x33];
};
struct SymbolPage {
    SymbolPage *next;
    tagSYM *end;
    int field_8;
    tagSYM symbols[1];
};
struct SymbolTable {
    char field_0[0x10];
    SymbolPage *pages;
};
struct tagFUNC {
    tagSYMBOL *symbol;
    char field_4[0x58];
    unsigned char flags_5c;
    char field_5d[11];
    tagSYMBOL *cookie;
    char field_6c[0x78];
    unsigned flags;
};
struct tagBV;
struct tagSYMWALKDATA;
struct StackState {
    char field_0[0xdcb0];
    int field_dcb0;
    char field_dcb4[0x18];
    tagFUNC *current;
    char field_dcd0[0x24];
    int field_dcf4;
    char field_dcf8[0xec18 - 0xdcf8];
    tagBV *field_ec18;
    char field_ec1c[0x114fc - 0xec1c];
    int field_114fc, field_11500;
    char field_11504[0x30];
    SymbolTable *table;
};
extern __declspec(thread) StackState tls_0;
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
enum tagMEMPOOL { FunctionPool = 8 };
void freemem(tagMEMPOOL);
void SymMarkVisited(tagSYMWALKDATA *);
void SymWalkFunction(tagFUNC *, void (*)(tagSYMWALKDATA *), int);
int GSBufferCandidate(tagFUNC *, tagSYMBOL *);
tagSYM *SSGetBESym(tagSYMBOL *);
void SymFree(tagSYM *);
void SbvFree(tagBV *);
long allotemp(long, long);
void __cdecl warning(unsigned, int, ...);

class StackPack {
    void *field_0, *colors;
    int elementCount;
    tagBV **interference;
    tagSYM *temps;
    unsigned char skipLiveness;
    char field_15[7];
    int field_1c;
    tagSYM **elements;
    int field_24, colorCount, tempCount, field_30;

    int HasReferencedBuffer(tagFUNC *);
    void StkAllocateSecurityCookie();
    void EhFuncletStackAlloc(tagFUNC *);
    void StkBuildFreshStack(tagFUNC *, int);
    bool IsEquivClassReferenced(tagSYM *);
protected:
    void EhCatchObjectAlloc(tagFUNC *);
    void StackPacking(tagFUNC *);
    void StkStackAlloc(tagFUNC *);
public:
    static int NeedFreshStack();
};

__forceinline int StackPack::HasReferencedBuffer(tagFUNC *func)
{
    int found = 0;
    for (SymbolPage *p = tls_0.table->pages; p; p = p->next)
        for (tagSYM *s = p->symbols; s < p->end; ++s)
            if (s->kind != 0x10)
                s->flags_a &= ~2;
    SymWalkFunction(func, SymMarkVisited, 1);
    for (SymbolPage *p = tls_0.table->pages; p; p = p->next) {
        tagSYM *end = p->end;
        for (tagSYM *s = p->symbols; s < end; ++s) {
            if (s->kind == 0x10 || (s->kind != 4 && s->kind != 6) || !s->symbol)
                continue;
            if (tls_0.field_dcf4 && !FWvmSafe.value && !(s->flags & 2))
                continue;
            if (GSBufferCandidate(func, s->symbol) && IsEquivClassReferenced(s)) {
                found = 1;
                break;
            }
        }
        if (found)
            break;
    }
    return found;
}

static __forceinline void AllocateRemaining()
{
    for (SymbolPage *p = tls_0.table->pages; p; p = p->next) {
        for (tagSYM *s = p->symbols; s < p->end; ++s) {
            if (s->kind == 0x10 || s->equiv != s)
                continue;
            tagSYMBOL *sym = s->symbol;
            if (sym && sym->kind == 1 && (sym->flags_42 & 0x80)) {
                sym->offset = allotemp(sym->size, 1L << (sym->alignment >> 4));
                sym->flags |= 0x800;
                SSGetBESym(sym)->flags |= 0x20;
                if (s->flags_b & 0x10) {
                    unsigned char shift = s->alignment - 1;
                    // The signed shift helper yields zero for shifts of 64 or more.
                    if (shift < 64 && (__int64)(1ui64 << shift) > 16)
                        warning(4, 0x2fc);
                }
            }
        }
    }
}

// @ 0x10091da0 open 91% layout: late allocation is a separate cold range and several callees omit this
void StackPack::StkStackAlloc(tagFUNC *func)
{
    tls_0.field_dcb0 = 0;
    field_1c = 0;
    elementCount = 0;
    tempCount = 0;
    interference = 0;
    colorCount = 0;
    tls_0.field_114fc = 0;
    temps = 0;
    field_30 = 0;
    if (func->cookie) {
        int referenced = HasReferencedBuffer(func);
        if (((!(func->flags & 0x1000) && !referenced) ||
             (func->symbol->flags & 0x10000000)) && !(func->flags & 0x10)) {
            SymFree(SSGetBESym(func->cookie));
            func->cookie = 0;
        }
    }
    tls_0.field_11500 = 0;
    if (NeedFreshStack())
        StkBuildFreshStack(func, 0);
    else {
        if (!tls_0.field_dcf4 || FWvmSafe.value)
            skipLiveness = 1;
        else
            skipLiveness = 0;
        StackPacking(func);
        if (func->flags & 0x800000)
            EhCatchObjectAlloc(func);
    }
    if (func->flags & 0x200000)
        EhFuncletStackAlloc(func);
    if (tls_0.field_ec18) {
        SbvFree(tls_0.field_ec18);
        tls_0.field_ec18 = 0;
    }
    StkAllocateSecurityCookie();
    if (tls_0.current->flags_5c & 1)
        AllocateRemaining();
    freemem(FunctionPool);
}
