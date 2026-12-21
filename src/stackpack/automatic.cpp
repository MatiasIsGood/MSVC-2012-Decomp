// build: ltcg
// Allocation of an automatic, including the unsafe-local and address-taken paths.
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[4];
    void *field_4;
    char field_8[0x10];
    long offset, size;
    unsigned flags, field_24, hash;
    char field_2c[8];
    unsigned char kind;
    char field_35[6];
    unsigned baseType;
    char field_3f;
    unsigned char alignment, field_41, flags42;
};
#pragma pack(pop)

struct tagSYM {
    unsigned type;
    tagSYMBOL *symbol;
    unsigned char kind, flags, field_a, field_b;
    tagSYM *equiv;
    char field_10[0x14];
    long size;
};

#include "tuple.h"

struct Block {
    char field_0[0x1c];
    Tuple *marker;
};
struct Graph { Block *first; };
struct tagFUNC {
    char field_0[8];
    Graph *graph;
    char field_c[0x3c];
    unsigned lineBase;
    long stackAlignment;
    char field_50[0xc];
    unsigned char frameFlags;
    char field_5d[0x87];
    unsigned flags;
};

struct Module {
    char field_0[0x398];
    unsigned flags;
};
struct _tag_NSYMLIST { unsigned field_0, field_4; };
struct MapEntry {
    MapEntry *next;
    tagSYMBOL *symbol;
    tagSYM *beSym;
};
struct StackState {
    char field_0[0x850];
    Module *module;
    unsigned field_854;
    MapEntry *buckets[1024];
    char field_1858[0xb95c - 0x1858];
    _tag_NSYMLIST unsafeLocals;
    char field_b964[0xdcb0 - 0xb964];
    unsigned absoluteLine;
    char field_dcb4[8];
    unsigned line;
    char field_dcc0[0xc];
    tagFUNC *function;
    char field_dcd0[0xc];
    int rtc;
    char field_dce0[0xe0ec - 0xdce0];
    tagSYMBOL *field_e0ec;
    char field_e0f0[0x1073c - 0xe0f0];
    int profile;
    char field_10740[0xa8];
    tagSYM *profileSym;
};
__declspec(thread) StackState tls_0;

// The original keeps the symbol in ecx across consecutive lookups.
__declspec(noinline) tagSYM *SSGetBESym(tagSYMBOL *symbol)
{
    MapEntry *entry = tls_0.buckets[symbol->hash & 0x3ff];
    while (entry && entry->symbol != symbol)
        entry = entry->next;
    return entry ? entry->beSym : 0;
}

int Contains(_tag_NSYMLIST *, tagSYMBOL *);
void BGIAllocateUnsafeLocal(tagSYMBOL *);
void RtcAllocateAddrTaken(tagSYMBOL *);
long allotemp(long, long);

static __forceinline bool needsAddress(tagSYMBOL *sym)
{
    if (sym->field_4 &&
        (!(tls_0.function->frameFlags & 1) || sym->kind != 1 || !(sym->flags42 & 0x80))) {
        if (SSGetBESym(sym)) {
            if (SSGetBESym(sym)->equiv->symbol &&
                ((SSGetBESym(sym)->flags & 2) || (SSGetBESym(sym)->type & 0x1f000) == 0x6000 ||
                 (SSGetBESym(sym)->type & 0x1f000) == 0x7000))
                return true;
        } else if ((sym->flags & 0x2000) || (sym->baseType & 0x1f) == 6) {
            return true;
        }
    }
    return false;
}

class StackPack {
    void StkAllocateAutomatic(tagSYMBOL *);
    void StkAllocateTemp(tagSYM *);
    void StkAllocateInstrLocals(Tuple *, int);
    void StkAllocateLocals(tagFUNC *, int);
};

// @ 0x1005f9d0 forced 0,3,4,5,8,9,10,11,12,13,16,18,19,21,22,24,28,29,30,31,17,25,26,20,23,27/1,2,6,7,14,15; shrinkwrap off
void StackPack::StkAllocateAutomatic(tagSYMBOL *sym)
{
    if ((tls_0.module->flags & 0x78000000) && Contains(&tls_0.unsafeLocals, sym)) {
        BGIAllocateUnsafeLocal(sym);
    } else if (tls_0.rtc && (needsAddress(sym) || sym == tls_0.field_e0ec)) {
        RtcAllocateAddrTaken(sym);
    } else {
        long size = SSGetBESym(sym) ? SSGetBESym(sym)->equiv->size : sym->size;
        sym->flags |= 0x800;
        long align = 1L << (sym->alignment >> 4);
        long limit = tls_0.function->stackAlignment;
        sym->offset = allotemp(size, align < (limit ? limit : 16) ? align : (limit ? limit : 16));
    }
    if (SSGetBESym(sym))
        SSGetBESym(sym)->flags |= 0x20;
}

struct ExtraLocals {
    char field_0[0x14];
    tagSYMBOL *symbol;
};
struct ProfileOperands {
    char field_0[0x20];
    Tuple *first, *second, *third, *fourth;
};

static __forceinline bool isProfileBranch(Tuple *t)
{
    unsigned op = t->opcode;
    return t->field_3c || op == 0x54d || (op > 0x5bb && op < 0x71d &&
        op != 0x627 && op != 0x63f && op != 0x6ae && op != 0x6af);
}

// @ 0x1017c7c0 open 88% layout: profile operands, nested instruction lists and the final profile symbol are in a cold range
void StackPack::StkAllocateLocals(tagFUNC *func, int allocate)
{
    for (Tuple *t = func->graph->first->marker; t; t = t->next) {
        tls_0.line = t->line;
        if (t->line)
            tls_0.absoluteLine = t->line + func->lineBase;
        if (t->flags & TUPLE_IS_INSTR) {
            StkAllocateInstrLocals(t, allocate);
            if (t->opcode == 0x57e) {
                ExtraLocals *extra = *(ExtraLocals **)t->field_3c;
                if (extra->symbol && allocate)
                    StkAllocateAutomatic(extra->symbol);
            }
            if (tls_0.profile == 1) {
                ProfileOperands *ops = (ProfileOperands *)t->field_28;
                tagSYM *a = 0, *b = 0;
                if (t->kind == 0x11 && isProfileBranch(t) && ops && ops->third) {
                    a = ops->first->sym;
                    b = ops->second->sym;
                } else if (t->kind == 0xe && ops && ops->first) {
                    a = ops->third->sym;
                    b = ops->fourth->sym;
                }
                if (a) {
                    if (a->kind == 3) {
                        StkAllocateTemp(a);
                        StkAllocateTemp(b);
                    } else if (allocate) {
                        StkAllocateAutomatic(a->symbol);
                        StkAllocateAutomatic(b->symbol);
                    }
                }
            }
        }
        if (allocate && t->kind == 0x15)
            for (Tuple *in = t->inlineList; in; in = in->next)
                if (in->flags & TUPLE_IS_INSTR)
                    StkAllocateInstrLocals(in, allocate);
    }

    if (tls_0.profile && tls_0.profileSym && !(func->flags & 0x80000)) {
        if (tls_0.profileSym->kind == 3)
            StkAllocateTemp(tls_0.profileSym);
        else if (allocate)
            StkAllocateAutomatic(tls_0.profileSym->symbol);
    }
    tls_0.line = 0;
}
