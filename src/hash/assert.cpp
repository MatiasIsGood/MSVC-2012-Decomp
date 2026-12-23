// Hash table and assertion handling.  The bodies below follow the assembly one block at a
// time; the notes record what still keeps them from being byte-exact.
#include <cstdarg>
#include "tuple.h"

struct tagSYM;
struct tagFUNC;
struct tagHASHENTRY {
    char pad[0x10];
    tagSYM *sym;                 // 0x10
};

extern __declspec(thread) unsigned char tls_0[0x129c0];

Tuple *__fastcall FindUseSym(Tuple *t, tagSYM *sym, Tuple **out);
unsigned __fastcall HshGetAssertionOpcode(unsigned char cond);
tagSYM *__fastcall HshEnterAssertion(unsigned op, const TupleType type, Tuple *a, Tuple *b);
void __cdecl HshMakeSrcList(unsigned n, ...);
tagSYM *__fastcall sub_100a4ae0(unsigned op, const TupleType type);
#define HshEnterLocal sub_100a4ae0
tagHASHENTRY *__fastcall HshFindEntry(unsigned slot, const TupleType type);
tagHASHENTRY *__fastcall HshInsertEntry(unsigned slot, const TupleType type);
Tuple *__fastcall UseLeaf(Tuple *t);
Tuple *__fastcall MakeIntConst(TupleType type, __int64 value);
extern void *g_103e79d0;
extern char g_100168a0[];

// @ 0x10164f30 open other: register allocation differs for the address of the FindUseSym out-parameter and for the source list; the rare HshMakeSrcList arm also needs its block proving
void __fastcall HshCompareAssertion(Tuple *t)
{
    Tuple *out;
    Tuple *use = FindUseSym(t, t->dst->sym, &out);
    if (!use || (unsigned char)use->kind != 0x11)
        return;
    TupleType type = t->type;
    Tuple *src = t->src;
    unsigned op = HshGetAssertionOpcode(use->condition & 0x1f);
    if (op - 0x53f <= 5)
        t->field_2c = (int)HshEnterAssertion(op, type, src, src->next);
    else {
        HshMakeSrcList(2, src);
        t->field_2c = (int)HshEnterLocal(op, type);
    }
}

// @ 0x100db7e0 open other: register allocation and loop structure differ; the compiled body is 82 bytes against the original's 104
Tuple * __fastcall HshUseSrcList()
{
    Tuple *head = UseLeaf(*(Tuple **)&tls_0[0xe2b4]);
    Tuple *prev = head;
    if (*(Tuple **)&tls_0[0xe2b8] == 0)
        return head;
    Tuple **p = (Tuple **)&tls_0[0xe2b8];
    unsigned off = 0xe2b0;
    do {
        Tuple *leaf = UseLeaf(*(Tuple **)(&tls_0[off + 8]));
        prev->next = leaf;
        prev = leaf;
        ++p;
        off += 4;
    } while (*p != 0);
    return head;
}

// @ 0x100a4ae0 open other: register allocation around the HshGetLeafVal/HshFindEntry calls differs (the original keeps the source list in edx and the hash slot in ebx)
unsigned __fastcall HshGetLeafVal(Tuple *t);
tagSYM * __fastcall HshEnterLocal(unsigned op, const TupleType type)
{
    unsigned base = (type.bits & 0xfff) + op;
    unsigned total = base;
    unsigned n = 0;
    Tuple **list = (Tuple **)&tls_0[0xe2b4];
    while (*list) {
        total += HshGetLeafVal(*list);
        ++n;
        if (*(Tuple **)(&tls_0[0xe2b4 + n * 4]) == 0)
            break;
    }
    unsigned slot = total % 101;
    tagHASHENTRY *entry = HshFindEntry(slot, type);
    if (entry)
        return entry->sym;
    return HshInsertEntry(slot, type)->sym;
}

// @ 0x1019e8e0 open other: the branches around the argument kinds and the assert block do not match; the large number of spilled temporaries prevents a byte-exact frame
tagSYM * __fastcall HshEnterArgList(Tuple *call)
{
    unsigned short intrin = call->intrinNum;
    Tuple *src = call->src;
    Tuple *arg = MakeIntConst(TupleType(), intrin);
    *(Tuple **)&tls_0[0xe2b4] = arg;
    unsigned n = 1;
    if (intrin == 0xba4) {
        *(Tuple **)&tls_0[0xe2b4] = src;
        n = 1;
    } else {
        while (src) {
            if (src->flags & 0x1c)
                break;
            if ((unsigned char)src->kind == 0x0b) {
                unsigned op = *(unsigned *)src->sym;
                if (op == 0x50d || op == 0x524 || op == 0x57a) {
                    Tuple *v = src->next;
                    *(Tuple **)&tls_0[0xe2ac + n * 4] = v;
                    ++n;
                }
            }
            src = src->next;
        }
    }
    if (n >= 0x200)
        (void)g_100168a0;
    *(int *)&tls_0[0xe2b4 + n * 4] = 0;
    return HshEnterLocal(n, call->type);
}
