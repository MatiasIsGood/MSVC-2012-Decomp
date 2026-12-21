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

// @ 0x100e4e10 open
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
                !(sym->symFlags & 2) &&
                (!tls_ebdc || !StkIsOverlayedWithAddrTakenSyms(sym))) {
                DagChkSymDefs(d->sym, node, 0x80, tuple);
                DagChkSymRefs(d->sym, node, 0x40, tuple);
                break;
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
