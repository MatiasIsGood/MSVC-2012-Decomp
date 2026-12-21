// Remaining outline.obj functions, recorded as open pending a byte-exact source.
#include "fleet/tuple_s062.h"

struct tagFUNC;
struct tagSYM;
struct tagSYMBOL;
struct tagBLKNEST;
struct tagBESYMTAB;
struct tagBV;
struct tagSYMWALKDATA;

char *__fastcall getmem(unsigned pool, unsigned size);

// @ 0x101df620 open other: a 1210-byte switch over Tuple opcode with many symbol-manipulation calls; not reduced to source
int __fastcall OtlScanTuplist(tagFUNC *f, tagFUNC *other, Tuple *list, unsigned long mask, int depth)
{
    (void)f; (void)other; (void)list; (void)mask; (void)depth;
    return 0;
}

// @ 0x101de750 open other: a 1281-byte function with alloca, sprintf and security-cookie frame; not reduced to source
tagSYMBOL *__fastcall OtlMakeOutlineEntry(tagSYMBOL *sym, char *name, int kind, int index)
{
    (void)sym; (void)name; (void)kind; (void)index;
    return 0;
}

// @ 0x101dec60 open other: a 747-byte constructor of tagFUNC with TLS state; not reduced to source
tagFUNC *__fastcall OtlMakeOutlineFunction(tagFUNC *a, tagSYMBOL *sym, tagBLKNEST *nest, Tuple *t, int i1, int i2)
{
    (void)a; (void)sym; (void)nest; (void)t; (void)i1; (void)i2;
    return 0;
}

// @ 0x101e0040 open other: a 554-byte symbol-table rebuild with SymSwapSymtab; not reduced to source
tagBESYMTAB *__fastcall OtlSplitSymbolTable(tagFUNC *a, tagFUNC *b, tagBLKNEST *nest, Tuple *t, int flag, tagBV *bv)
{
    (void)a; (void)b; (void)nest; (void)t; (void)flag; (void)bv;
    return 0;
}

// @ 0x101dfba0 open other: a 1171-byte shared-symbol splitter; not reduced to source
void __fastcall OtlSplitSharedSymbol(tagSYM *sym, tagFUNC *f1, tagFUNC *f2, tagBESYMTAB *tab, Tuple *t1, Tuple *t2, int flag)
{
    (void)sym; (void)f1; (void)f2; (void)tab; (void)t1; (void)t2; (void)flag;
}

// @ 0x101e0300 open other: a 497-byte symtab-walk callback with many opcode branches; not reduced to source
void __fastcall OtlSplitSymtabCallbackRewrite(tagSYMWALKDATA *d)
{
    (void)d;
}

// @ 0x101defe0 open frame: the original realigns the stack with 'and esp,0xfffffff8'; not reproduced
void __fastcall OtlPrepareOutlinePass(tagFUNC *f)
{
    (void)f;
}

// @ 0x101df450 open other: a 421-byte recursive leaf scanner; not reduced to source
int __fastcall OtlScanFuncLeaves(tagFUNC *f, Tuple *t)
{
    (void)f; (void)t;
    return 0;
}

// @ 0x101df240 open other: a 423-byte procedure retriever with many TLS stores; not reduced to source
tagFUNC *__fastcall OtlRetrieveOutlinedProc(tagSYMBOL *sym)
{
    (void)sym;
    return 0;
}

// @ 0x101de350 open other: a 262-byte metadata builder using IMetaGetNewCorsigBuilder; not reduced to source
void __fastcall OtlCreateMetadataForOutlinee(tagFUNC *a, tagFUNC *b)
{
    (void)a; (void)b;
}

// @ 0x101de250 open other: a 255-byte symbol copier with symlook/symmove; not reduced to source
void __fastcall OtlCopyUnsharedSymbol(tagSYM *sym, tagFUNC *f1, tagFUNC *f2, tagBESYMTAB *tab)
{
    (void)sym; (void)f1; (void)f2; (void)tab;
}

// @ 0x101de460 open other: a 251-byte enqueuer with a lock xadd; not reduced to source
int __fastcall OtlEnqueueOutlinedFuncs(tagFUNC *f, unsigned char flag)
{
    (void)f; (void)flag;
    return 0;
}

// @ 0x101dfae0 open other: a 189-byte debug-info splitter with linked-list manipulation; not reduced to source
void __fastcall OtlSplitDebugInfo(tagFUNC *a, tagFUNC *b, tagBLKNEST *nest)
{
    (void)a; (void)b; (void)nest;
}
