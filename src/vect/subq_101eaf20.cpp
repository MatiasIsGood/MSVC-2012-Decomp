// @ 0x101eaf20 open 87% inline: the original calls list-iterator operator!= in both list loops; this build inlines it to a node compare. TLS temp order (esi/eax) and one frame slot also differ.
#include "pool.h"
#include <list>

struct tagSYM {
    char pad_0[4];
    char field_4[8];
    char pad_c[0x28 - 0xc];
    long field_28;
    char pad_2c[0x40 - 0x2c];
    tagSYM *field_40;
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    char pad_e[2];
    int pad_10;
    int pad_14;
    int pad_18;
    unsigned operandFlags;
    unsigned short pad_20;
    unsigned short symbolTag;
    int pad_24;
    tagSYM *reg;
    Tuple *parameters;
    static Tuple *FindNext(Tuple *t, unsigned char kind);
    static Tuple *MakeSymSimple(tagSYM *sym);
};

struct tagBV {
    void *nodes;
};

struct tagSBVNEXTPOS {
    void *node;
    unsigned bits0;
    unsigned bits1;
};

struct tagBESYMTAB;

struct SymAux {
    char pad_0[4];
    void *field_4;
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char pad_0[0x62];
    unsigned short field_62;
    char pad_64[0xb2 - 0x64];
    SymAux *field_b2;
};
#pragma pack(pop)

struct TagBlock {
    char pad_0[0x1c];
    Tuple *marker;
};

struct TagFlowGraph {
    TagBlock *first;
    TagBlock *last;
};

struct SymListInner {
    SymListInner *field_0;
    tagSYM *field_4;
};

struct SymListOuter {
    char pad_0[4];
    SymListInner *field_4;
    char pad_8[4];
    SymListOuter *field_c;
};

struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    TagFlowGraph *graph;
    char pad_c[0xc];
    tagBESYMTAB *symbols;
    char pad_1c[0x28 - 0x1c];
    SymListOuter *field_28;
};

struct GlobalFlags {
    char pad_0[0x394];
    unsigned field_394;
};

struct TlsBlock {
    char pad_0[0x850];
    GlobalFlags *field_850;
    char pad_854[0x11534 - 0x854];
    void *field_11534;
};

extern "C" unsigned long __readfsdword(unsigned long offset);
extern "C" int _tls_index;

template class std::list<tagSYM *, UTCPoolAllocator<33, tagSYM *> >;

unsigned long __fastcall SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
void __fastcall SbvFree(tagBV *bv);
void __fastcall SsrRemoveFromSymList(tagSYM *sym, SymListInner **list);
tagSYM *__fastcall symtablook(tagBESYMTAB *tab, unsigned long bit);
void __fastcall symmove(tagSYM *sym, tagBESYMTAB *from, tagBESYMTAB *to);
void __fastcall SymFree(tagSYM *sym);
void __fastcall VNF_SimpleDeadStores(tagFUNC *func);

void __fastcall Vectorize_PAR_OutlineAfterSplitSym(tagFUNC *func1, tagFUNC *func2,
                                                   tagSYM *symA, tagSYM *symB,
                                                   std::list<tagSYM *, UTCPoolAllocator<33, tagSYM *> > &list,
                                                   tagBV *bv)
{
    tagSYM *equivB = symB->field_40;
    tagSYM *equivA = symA->field_40;
    TlsBlock **tlsArray = (TlsBlock **)__readfsdword(0x2c);
    int tlsIndex = _tls_index;
    TlsBlock *tls = tlsArray[tlsIndex];
    void *savedSymtab = tls->field_11534;
    tls->field_11534 = func2->symbol->field_b2->field_4;

    Tuple *entry = Tuple::FindNext(func2->graph->first->marker, 0x17);
    Tuple *leafB = Tuple::MakeSymSimple(equivB);
    leafB->next = entry->parameters;
    entry->parameters = leafB;
    leafB->operandFlags |= 0x40;
    Tuple *leafA = Tuple::MakeSymSimple(equivA);
    leafA->next = entry->parameters;
    entry->parameters = leafA;
    leafA->operandFlags |= 0x40;

    func2->symbol->field_62 += 2;
    VNF_SimpleDeadStores(func2);

    tagSBVNEXTPOS pos;
    for (unsigned long bit = SbvNextEx(bv, &pos); bit != (unsigned long)-1; bit = SbvNextEx(0, &pos))
        symmove(symtablook(func1->symbols, bit), func1->symbols, func2->symbols);

    if ((tls->field_850->field_394 & 0x1000) != 0 && bv->nodes && func1->field_28) {
        for (SymListOuter *outer = func1->field_28; outer; outer = outer->field_c) {
            for (SymListInner *cur = outer->field_4; cur; cur = cur->field_0) {
                tagSYM *sym = cur->field_4;
                if ((((unsigned char *)sym)[0x36] & 0x20) == 0 &&
                    SbvTestBit(bv, (unsigned long)sym->field_28))
                    SsrRemoveFromSymList(sym, &outer->field_4);
            }
        }
    }

    SbvFree(bv);
    for (Tuple *t = func2->graph->first->marker; t; t = t->next) {
        if (t->opcode == 0x59e && func1)
            symmove(t->reg, func1->symbols, func2->symbols);
        if (t->flags & 1)
            t->symbolTag = 0;
    }

    symmove(*(tagSYM **)&equivA->field_4, func1->symbols, func2->symbols);
    symmove(*(tagSYM **)&equivB->field_4, func1->symbols, func2->symbols);
    for (std::list<tagSYM *, UTCPoolAllocator<33, tagSYM *> >::iterator it = list.begin(); it != list.end(); ++it)
        symmove(*(tagSYM **)&(*it)->field_4, func1->symbols, func2->symbols);

    tls->field_11534 = savedSymtab;
    SymFree(symB);
    SymFree(symA);
    for (std::list<tagSYM *, UTCPoolAllocator<33, tagSYM *> >::iterator it = list.begin(); it != list.end(); ++it)
        SymFree(*it);
}
