// The value hash table of hash.obj: keys, the source list, the symbol lists and the assertion tables.
#include "tuple.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct tagBV;
struct tagFUNC;

// A symbol keeps a list of definitions of its operands (+0x1c).
struct DepList {
    char pad_0[0xc];
    Tuple *first;
};

struct AssignNode {
    AssignNode *next;
    tagSYM *sym;
};

struct KillNode {
    KillNode *next;
    char pad_4[4];
    tagSYM *sym;
};

struct tagSYM {
    char pad_0[0x1c];
    DepList *field_1c;
    unsigned long field_20;
    tagSYM *field_24;
    int field_28;
    char pad_2c[0x10];
    KillNode *field_3c;
    char pad_40[4];
    AssignNode *field_44;
};

struct tagHASHENTRY {
    char pad_0[0x10];
    tagSYM *sym;
};

extern __declspec(thread) int tls_index;
extern __declspec(thread) Tuple *tls_e2b4[0x200];       // the source operands of the key being made
extern __declspec(thread) void *tls_eabc;
extern __declspec(thread) void *tls_eac0;
extern __declspec(thread) char tls_e0f0[];              // the free-symbol bucket array

extern const unsigned short g_100168a0[];
extern const unsigned long g_100168f4[];
extern const unsigned long g_10016904[];
extern const unsigned long g_10016914[];
extern const unsigned long g_1001691c[];
extern const unsigned long g_1001692c[];
extern const unsigned long g_10016934[];

void __declspec(noreturn) __fastcall assert(const unsigned short *text, int line);
void __fastcall HshInsertKill(tagSYM *sym, tagSYM *kill);
void __fastcall HshMarkFreeSyms(tagFUNC *func);
void __fastcall HshFreeSymsAndLeafTuples();
unsigned char __fastcall SbvTestAndSetBit(tagBV *bv, unsigned bit);
void __fastcall SbvSetBit(tagBV *bv, unsigned bit);
enum tagMEMPOOL { MEMPOOL_HASH = 13 };
void __fastcall freemem(tagMEMPOOL pool);
tagSYM *__fastcall HshEnterAssertion(unsigned long key, TupleType type, Tuple *a, Tuple *b);
tagSYM *__fastcall HshEnterLocal(unsigned long key, TupleType type);
tagHASHENTRY *__fastcall HshFindEntry(unsigned int hash, unsigned long key, TupleType type);

// @ 0x1015dcf0 forced 0,3,1,2,4,5; frame align pad
void __fastcall HshAddToKillList(tagSYM *sym, tagSYM *kill)
{
    KillNode *node = sym->field_3c;
    while (node) {
        if (node->sym == kill)
            return;
        node = node->next;
    }
    HshInsertKill(sym, kill);
}

void __fastcall HshRemoveFromAssignList(tagSYM *sym, tagSYM *kill);

// @ 0x101adca0 forced 0,3,4,8,9,10,11,6,7,5,2,1; frame align pad; counts entry=1000 bi@21.0=0:0:0 fill; speed off
unsigned char __fastcall HshDependsOn(Tuple *a, Tuple *b)
{
    if (!(unsigned char)Tuple::CmpLeafs(a, b))
        return 1;
    unsigned mask = 1u << a->kind;
    // Keep the register and address kind masks as separate tests.
    if ((mask & 6) || (_ReadWriteBarrier(), mask & 0x60)) {
        DepList *defs = a->sym->field_1c;
        if (!defs)
            return 0;
        for (Tuple *t = defs->first; t; t = t->next) {
            if (HshDependsOn(t, b))
                return 1;
        }
    }
    return 0;
}

unsigned __fastcall HshGetLeafVal(Tuple *t);

// @ 0x100a57e0 open regalloc: the original keeps the running sum in edx, the index in esi and the TLS base in edi; this build keeps the sum in esi, uses edi as the index and needs ebx for the TLS base.
unsigned __fastcall HshGetKey(unsigned long key, TupleType type)
{
    unsigned sum = key + (type.bits & 0xfff);
    for (int i = 0; tls_e2b4[i]; ++i)
        sum += HshGetLeafVal(tls_e2b4[i]);
    return sum % 101;
}

void __cdecl HshMakeSrcList(unsigned count, ...);

unsigned long __fastcall HshGetAssertionOpcode(unsigned char kind);

const unsigned long *__fastcall HshGetTrueAssertionOpcodeTable(unsigned long opcode);

const unsigned long *__fastcall HshGetFalseAssertionOpcodeTable(unsigned long opcode);

// @ 0x100cf2e0 open frame: the original reserves a dword with push ecx/pop ecx and the profile splits its two range compares into separate blocks; this build combines them into one lea/cmp/ja range test.
tagSYM *__fastcall HshEnter(unsigned long key, TupleType type, Tuple *a, Tuple *b)
{
    if (key >= 0x53f && key <= 0x544)
        return HshEnterAssertion(key, type, a, b);
    HshMakeSrcList(2, a, b);
    return HshEnterLocal(key, type);
}

// @ 0x101aee10 forced 0,3,2,1; frame align pad
tagSYM *__fastcall HshLookUp(unsigned long key, TupleType type, Tuple *a, Tuple *b)
{
    HshMakeSrcList(2, a, b);
    unsigned hash = HshGetKey(key, type);
    tagHASHENTRY *entry = HshFindEntry(hash, key, type);
    if (!entry)
        return 0;
    return entry->sym;
}

// @ 0x101a0110 open frame: the original reserves a dword with push ecx/pop ecx; it also keeps t in edi and the TLS base in esi, and calls SbvSetBit instead of tail-jumping to it.
void __fastcall HshMarkAsConvertedFromSDSU(Tuple *t)
{
    if (t->kind != 2)
        assert(g_100168a0, 0xe8);
    unsigned bit = t->sym->field_20;
    if (SbvTestAndSetBit((tagBV *)tls_eac0, bit))
        SbvSetBit((tagBV *)tls_eabc, bit);
}

// @ 0x10185270 forced frame align pad
void __fastcall HshTerm(tagFUNC *func)
{
    HshMarkFreeSyms(func);
    HshFreeSymsAndLeafTuples();
    freemem(MEMPOOL_HASH);
    tls_eabc = 0;
    tls_eac0 = 0;
}

void __fastcall HshFreeSymsAndLeafTuples();
