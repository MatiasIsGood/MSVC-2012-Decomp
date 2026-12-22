// Remaining buffer-overflow instrumentation helpers.
#include "fleet/bgi_s029.h"
#include "accessors.h"

CHECKED_READ(b40)

// @ 0x101c9780 open frame: the original stores the line at tls+0xdcbc and tls+0xdcb0 with 4-byte-displaced TLS accesses; the build uses tls_dcb0[0] and tls_dcb0[3] with shorter offsets, giving a one-byte difference in the TLS access encoding
void __fastcall WrapFunctionCall(tagFUNC *fn, Tuple *t, Tuple *src, char *name)
{
    (&tls_dcb0)[3] = t->line;
    if (t->line) {
        tls_dcb0 = t->line + *(int *)((char *)fn + 0x48);
    }
    const char *wname = _GetWrapperName(name, (const char *)g_100167e0);
    tagSYMBOL *wrapper = GetWrapper(wname);
    Tuple *code = MakeCodeAddr(0x505, wrapper);
    ReplaceSrc(t, src, code);
}

// @ 0x101c6ae0 open 84%
tagSYMBOL *__fastcall CreateGuardSymbol(tagFUNC *fn, char *name, unsigned int a3, int a4)
{
    tagSYMBOL *sym = newnametabwithname(name, (struct tagSYMTAB *)*(void **)((char *)fn + 0x18), 0, 1, 0, (enum tagMEMPOOL)0, 0, 0, 1, 6, 0);
    SSSetPASIndex(sym, 1);
    tagSYMBOL *u = sym;
    SymMakeUserVar(u);
    *(unsigned char *)((char *)u + 0xa) |= 4;
    unsigned x = a3 >> 1;
    unsigned char cl = 0;
    if (x) { cl = 1; x >>= 1; if (!x) cl++; }
    *(unsigned char *)((char *)u + 0x30) = cl;
    unsigned y = a3 >> 1;
    unsigned bl = 0;
    if (y) { bl = 1; y >>= 1; if (!y) bl++; }
    unsigned char al = Read_b40(sym) & 0xf | (bl << 4);
    sym->b40 = al;
    return sym;
}

// @ 0x101c40e0 open
void __fastcall BGIGlobalAnalysis()
{
    walk_syms_with_context(0, 0, (void (__fastcall *)(void *, tagSYMBOL *))AnalyzeGlobal);
}

// @ 0x101c3e70 open
void __fastcall AnalyzeModuleEmitLists(struct _tag_NSYMLIST *list)
{
    walk_syms_with_context(1, list, (void (__fastcall *)(void *, tagSYMBOL *))AnalyzeEmittedSymbol);
}

// @ 0x101c5e40 open
void __fastcall CheckSymWriteInBounds(tagSYM *sym, unsigned a2)
{
    if (!sym)
        return;
    Tuple *def = sym->def;
    if (!def)
        return;
    unsigned idx = 0;
    while (idx < a2) {
        def = def->src;
        idx++;
    }
    if (!def)
        return;
    CheckSymWriteInBounds(def->src ? (tagSYM *)*(unsigned *)((char *)def->src + 0xc) : 0, a2);
}

// @ 0x101c8b50 open
void __fastcall RecomputeSafety(tagFUNC *fn)
{
    if (*(unsigned *)((char *)fn + 0xe4) & 0x10000)
        return;
    Tuple *t = *(Tuple **)((char *)fn + 8);
    while (t) {
        AnalyzeCall(fn, t);
        t = t->next;
    }
}

// @ 0x101c4050 open
void __fastcall BGICreateInitSections()
{
    CreateBitmapReferences();
    CreateFunctionInitializers();
}

// @ 0x101c5c50 open
void __fastcall ChangeSymbolAlignment(tagSYMBOL *sym, unsigned align)
{
    if (align <= *(unsigned *)((char *)sym + 0x48))
        return;
    *(unsigned *)((char *)sym + 0x48) = align;
    SetStackAlignment((tagFUNC *)sym->field_10);
}

// @ 0x101c6420 open
void __fastcall ColorMemoryLib(tagFUNC *fn, Tuple *t, Tuple *a3, int a4, Tuple *a5, PadType pt)
{
    ColorMemory(fn, t, a3, a4, 0, a5, (MemoryType)pt);
}

// @ 0x101c7780 open
int __fastcall InsertRangeCheck(tagFUNC *fn, Tuple *t, Tuple *a3, __int64 a4)
{
    if (!t)
        return 0;
    if (!CanInsertRangeCheck(fn, t, a3, a4))
        return 0;
    RangeCheckFailInstruction(t, a3);
    return 1;
}

// @ 0x101c85d0 open
char *__fastcall IntrinsicWrapperName(unsigned short opcode)
{
    static const char *names[] = { 0 };
    if (opcode < 0x2ff)
        return (char *)g_10027fa4;
    return (char *)g_10027ff4;
}

// @ 0x101c8ff0 open other: the original reverses the list, walks it calling SSGetBESym/ChangeSymbolAlignment/allotemp/InsertGuardAfter, and restores stack alignment from TLS; the build just sums the +0x28 field of each symbol
long __fastcall TotalBytesForUnsafeLocals(struct _tag_NSYMLIST *list)
{
    unsigned total = 0;
    if (!list)
        return 0;
    for (int i = 0; i < *(int *)list; i++) {
        tagSYMBOL *s = ((tagSYMBOL **)((char *)list + 4))[i];
        total += *(unsigned *)((char *)s + 0x28);
    }
    return total;
}
