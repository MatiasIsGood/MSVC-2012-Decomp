// Anti- and output-dependences for the destination operands of an instruction.

struct tagDAGNODE;
struct tagBV;

struct tagSYM {
    int field_0;
    int field_4;
    unsigned char symKind;              // 8
    unsigned char symFlags;             // 9
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                        // 4
    int opcode;                         // 8
    unsigned char kind;                 // 0xc
    char fill_d[0x17];                  // 0xd .. 0x23
    union {
        tagSYM *sym;                    // 0x24
        tagBV *bv;
    };
    tagSYM *reg;                        // 0x28
    int field_2c;
    Tuple *src;                         // 0x30
    Tuple *dst;                         // 0x34
};

extern __declspec(thread) int tls_ebdc;

int __fastcall SchmdPseudoCCDef(Tuple *d, Tuple *tuple, Tuple *extra);
void __fastcall DagChkSymDefs(tagSYM *sym, tagDAGNODE *node, unsigned mode, Tuple *tuple);
void __fastcall DagChkSymRefs(tagSYM *sym, tagDAGNODE *node, unsigned mode, Tuple *tuple);
void __fastcall DagChkMemrefDefs(Tuple *tuple, tagDAGNODE *node, unsigned mode, Tuple *extra);
void __fastcall DagChkMemrefRefs(Tuple *tuple, tagDAGNODE *node, unsigned mode, Tuple *extra);
void __fastcall DagChkRegsetDefs(tagBV *bv, tagDAGNODE *node, unsigned mode, Tuple *tuple);
void __fastcall DagChkRegsetRefs(tagBV *bv, tagDAGNODE *node, unsigned mode, Tuple *tuple);
int __fastcall StkIsOverlayedWithAddrTakenSyms(tagSYM *sym);

// @ 0x100e4e10 forced 0,24,1,8,9,10,11,12,13,23,25/2,3,4,5,6,22,7,14,15,16,17,18,20,21,19; conv ?DagChkSymRefs@@YIXPAUtagSYM@@PAUtagDAGNODE@@IPAVTuple@@@Z dead=3; conv ?DagChkMemrefRefs@@YIXPAVTuple@@PAUtagDAGNODE@@I0@Z dead=2; conv ?DagChkRegsetRefs@@YIXPAUtagBV@@PAUtagDAGNODE@@IPAVTuple@@@Z dead=2,3; reg node ebx; order 13 3 < 2
void __fastcall DagMakeAntiOutputDeps(tagDAGNODE *node, Tuple *tuple, Tuple *extra)
{
    for (Tuple *d = tuple->dst; d; d = d->next) {
        switch (d->kind) {
        case 1:
            if (d->reg && d->reg->symKind != 2) {
                if (!SchmdPseudoCCDef(d, tuple, extra))
                    DagChkSymDefs(d->reg, node, 4, tuple);
                DagChkSymRefs(d->reg, node, 2, tuple);
                break;
            }
            // fall through
        case 2: {
            tagSYM *sym = d->sym;
            if ((sym->symKind == 4 || sym->symKind == 5 || sym->symKind == 3) &&
                !(sym->symFlags & 2)) {
                if (!tls_ebdc) {
                    DagChkSymDefs(sym, node, 0x80, tuple);
                    DagChkSymRefs(d->sym, node, 0x40, tuple);
                    break;
                }
                if (!StkIsOverlayedWithAddrTakenSyms(sym)) {
                    DagChkSymDefs(d->sym, node, 0x80, tuple);
                    DagChkSymRefs(d->sym, node, 0x40, tuple);
                    break;
                }
            }
            // fall through
        }
        case 6:
        case 11:
            DagChkMemrefDefs(d, node, 0x80, tuple);
            DagChkMemrefRefs(d, node, 0x40, tuple);
            break;
        case 10:
            DagChkRegsetDefs(d->bv, node, 4, tuple);
            DagChkRegsetRefs(d->bv, node, 2, tuple);
            break;
        }
    }
}
