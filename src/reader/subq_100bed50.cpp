// Reads the ENTRY node of a function: builds the entry Tuple, its formal
// parameter list and the hidden struct-return parameter (reader.obj).

#include "reader.h"

struct tagILMAP;
struct tagNODE { int op; };
struct tagSSR {
    char field_0[0x20];
    unsigned field_20;
    char field_24[0x17];
    unsigned char field_3b;
    char field_3c[8];
    unsigned field_44;
};
struct tagSYMBOL { char field_0[0x58]; void *function; };
struct tagFUNC { tagSYMBOL *symbol; };

enum RDRFUNCTYPE { RDR_NORMAL = 0 };


extern void *EntryTuple_vftable[];      // ??_7EntryTuple@@6B@
extern void *SymTuple_vftable[];        // ??_7SymTuple@@6B@
extern unsigned long SymExtractOpcode[];
extern int tls_index;
extern tagSSR *SymMakeUserVar(tagSSR *);
extern void *getmem(int, unsigned);
extern void RdrReadNextILExpression(tagTUPSTACK *);
extern long MscHasStructParam(unsigned, unsigned, int);
extern int p2type(unsigned, unsigned);

Tuple *RdrGetEntrySymbol(tagTUPSTACK **);
tagTUPSTACK *RdrNewTupStack();
int newnametab(int, int, int, int, int, int, int);

// @ 0x100bed50 open 22% partial: entry-tuple setup only; the parameter loop, the struct-return parameter reorder and the tuple-stack free list are not reconstructed
void __fastcall RdrEntry(tagILMAP *ilm, tagFUNC *f, tagTUPSTACK **pstk, tagNODE *n, RDRFUNCTYPE type)
{
    tagTUPSTACK *s = *pstk;
    Tuple *retParam;
    Tuple *thisParam;
    Tuple *entry;

    if (type == 0) {
        thisParam = RdrGetEntrySymbol(&s);
        retParam = 0;
    } else {
        retParam = RdrTupStackPop(&s);
        thisParam = RdrGetEntrySymbol(&s);
    }
    entry = (Tuple *)getmem(0, 0x34);
    entry->field_e |= 1;
    entry->kind = 0x17;
    entry->vtable = EntryTuple_vftable;
    entry->opcode = 0x592;
    entry->field_28 = (int)f;
    entry->line = (unsigned short)s->field_c;
    Free(thisParam);

    {
        tagTUPSTACK *ns = RdrNewTupStack();
        Tuple *top = ns->top;
        Tuple *held = (Tuple *)top->field_24;
        top->field_24 = entry;
        entry->prev = top;
        if (held)
            InsertListAfter(held, (Tuple *)entry, 0);
    }
    *pstk = s;

    if (n->op == 0x4c)
        return;

    {
        tagSSR *e = (tagSSR *)f->symbol->function;      // entry
        if (MscHasStructParam((unsigned)e->field_3c, e->field_44 & 0x1c, p2type(e->field_3b & 0x1f, (unsigned)e->field_3c))) {
            int rs = newnametab(0, 0x100, 4, 0, 3, 0xfff, 3);
            *(char *)(rs + 0x5e) = 1;
            *(int *)(rs + 0x20) &= ~0x2000u;
        }
    }
}


