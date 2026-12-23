// RdrProcessMbArg (reader.obj): one intrinsic argument of a call that the reader pushes.
#include "tuple.h"

struct tagSYM {
    char pad_0[0x14];
    int field_14;                   // 0x14
    char pad_18[0x18 - 0x14];
    Tuple *definition;              // 0x18
    char pad_24[0x28 - 0x24];
    struct tagSYM *field_28;         // 0x28
};
struct tagTUPSTACK {
    Tuple *head;                    // 0x00
    Tuple *field_4;
    Tuple *tail;                    // 0x08
    Tuple *field_c;
    Tuple *field_10;
    tagTUPSTACK *pre;               // 0x14
    tagTUPSTACK *next;              // 0x18
    Tuple *freeList;                // 0x1c
};
struct tagFUNC {
    tagSYM *symbol;                 // 0x00
    int field_4;
    void *graph;                    // 0x08
};

extern int Wvm_flag;
extern unsigned char SymAddressOpcode[];
extern __declspec(thread) char tls_8[];

int __fastcall MdmHoistIntrinsicCalls(unsigned intrin);
Tuple *__fastcall Copy(Tuple *t, int pool);
Tuple *__fastcall TupMakeUserAddr(tagSYM *sym);
void __fastcall newnametabwithname(int a, tagSYM **symtab, int b, int c, int d, int e, int g, int h, int i);
void __fastcall SymSetSyDef(tagSYM *sym, Tuple *def);

// @ 0x1018f0a0 open 14% partial: the left 2005 reader.c transcription is itself condensed for the second half, so only the mb-argument setup (0xde/other intrinsic) and the Wvm_flag destination fixup are reconstructed; the 0x6e5/0x2db rewiring is missing
void __fastcall RdrProcessMbArg(tagTUPSTACK *s, tagFUNC *f)
{
    Tuple *top = s->tail;
    Tuple *call = top->src;
    Tuple *intr = call;
    Tuple *src = intr->src;
    Tuple *mb;

    (void)src;
    if (intr->intrinNum == 0xde) {
        Tuple *nv;
        if (MdmHoistIntrinsicCalls(0xde) == 0) {
            newnametabwithname(0, (tagSYM **)f->symbol, 6, intr->dst->type.bits & 0xfff, 1, 0, 4, 0, 0);
            nv = TupMakeUserAddr(0);
        } else {
            nv = Copy(intr->dst, 0);
        }
        mb = nv;
    } else {
        tagSYM *sym = (tagSYM *)intr->src->sym;
        tagSYM *inner = *(tagSYM **)((char *)sym + 0x14 + 0x28 - 0x14);
        mb = (Tuple *)inner->definition;
    }
    (void)mb;
    if (Wvm_flag != 0 && s->tail->dst != 0 && ((1 << s->tail->dst->kind) & 6)) {
        Tuple *d = s->tail->dst;
        tagSYM *ds = (tagSYM *)d->sym;
        if (ds->definition != 0) {
            d->reg = 0;
            d->kind = 2;
            d->opcode = SymAddressOpcode[ds->definition->kind];
            if (ds->definition->src->next == 0)
                ds->definition = 0;
            else
                SymSetSyDef(ds, 0);
        }
    }
}
