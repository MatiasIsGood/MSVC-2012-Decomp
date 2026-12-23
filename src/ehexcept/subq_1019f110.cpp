// build: ltcg
// A catch/finally label is gone: walk the EH root list, drop the label from its try, mark the try
// numbered and free its scope-exit tuple; when no state is left unnumbered clear the function's EH
// flags (ehexcept.obj).
struct tagSYMBOL {
    char field_0[4];
};

class Tuple;
class EhNode;

extern int tls_index;
extern "C" unsigned long __readfsdword(unsigned long);

struct ThreadState {
    char field_0[0xdb3c];
    EhNode *field_db3c;         // 0xdb3c: EH root list
    char field_db40[0xdccc - 0xdb40];
    char *field_dccc;           // 0xdccc: current function
    char field_dcd0[0xdd1c - 0xdcd0];
    int field_dd1c;             // 0xdd1c
    int field_dd20;             // 0xdd20
    char field_dd24[0x123f4 - 0xdd24];
    int field_123f4;            // 0x123f4: WVM code generation on
    char field_123f8[0x12428 - 0x123f8];
    int field_12428;            // 0x12428
};
#define TLS ((ThreadState *)((void **)__readfsdword(0x2c))[tls_index])

struct EhCatch {
    EhCatch *next;              // 0
    char field_4[0xc];
    tagSYMBOL *label;           // 0x10
};

struct EhTry {
    char field_0[0x1c];
    int field_1c;               // 0x1c: catch count
    char field_20[8];
    Tuple *tuple;               // 0x28
    char field_2c[4];
    Tuple *field_30;            // 0x30
};

struct EhNode {
    int field_0;
    EhNode *rootNext;          // 0x04
    int field_8;
    int field_c;
    unsigned kindFlags;         // 0x10
    char field_14[8];
    EhTry *list;                // 0x1c
};

struct tagFUNC {
    char field_0[0xe4];
    unsigned flags;             // 0xe4
    unsigned field_e8;          // 0xe8
};

void Remove(Tuple *, int);
Tuple *FindNextLabelOrInstr(Tuple *);
void set_region(Tuple *, Tuple *);
void RgnDeleteTryRegion(Tuple *);
void ComEHCleanupDeadTuples(EhTry *);

// @ 0x1019f110 open 53% other: 2012 EH data model differs from the 2005 reference; struct offsets and the catch/finally walk reconstructed from the listing
void __fastcall EhFreeLabel(tagSYMBOL *label)
{
    ThreadState *tls = TLS;
    unsigned allNumbered = 1;

    if (tls->field_12428 != 0)
        return;
    for (EhNode *r = tls->field_db3c; r != 0; r = r->rootNext) {
        EhTry *tr;
        if ((r->kindFlags & 0xff) != 6 || (tr = r->list) == 0)
            continue;
        EhCatch *c;
        for (c = (EhCatch *)tr->field_20; c; c = c->next)
            if (c->label == label)
                break;
        if (c) {
            if (!(r->kindFlags & 0x400)) {
                r->kindFlags |= 0x400;
                if (tr->tuple) {
                    if (tls->field_123f4)
                        ComEHCleanupDeadTuples(tr);
                    Remove(tr->tuple, 0);
                }
            }
            continue;
        }
        if (tr->field_30 == 0 || (tagSYMBOL *)tr->field_30 != label)
            allNumbered &= (r->kindFlags >> 10) & 1;
        else if (!(r->kindFlags & 0x400)) {
            Tuple *pe = tr->tuple;
            r->kindFlags |= 0x400;
            if (tls->field_123f4)
                ComEHCleanupDeadTuples(tr);
            if (pe)
                Remove(pe, 0);
        }
    }
    if (tls->field_db3c != 0 && allNumbered == 0)
        return;
    tagFUNC *fn = (tagFUNC *)tls->field_dccc;
    fn->flags &= ~0x800000;
    fn->field_e8 &= ~2;
    if (!(fn->flags & 0x200000))
        return;
    tls->field_dd1c = 0;
    tls->field_dd20 = 0;
}
