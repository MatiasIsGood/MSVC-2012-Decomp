// build: ltcg
// Marks what the instructions of an exception handler read and write as having its address taken (interf.obj).

struct tagBV;

struct SymInfo {
    unsigned char field_0[0x34];
    unsigned char storage;          // 0x34
};

struct SymBase {
    unsigned char field_0[4];
    SymInfo *symbol;                // 0x04
    unsigned char field_8[2];
    unsigned char flags;            // 0x0a
    unsigned char field_b[5];
    SymBase *outer;                 // 0x10
    unsigned char field_14[0x20 - 0x14];
    unsigned index;                 // 0x20
};

struct tagSYM {
    unsigned char field_0[8];
    unsigned char kind;             // 0x08
    unsigned char flags;            // 0x09
    unsigned char field_a[2];
    SymBase *base;                  // 0x0c
};

struct tagUSERSCOPELIST {
    void *field_0;
    tagUSERSCOPELIST *outer;        // 0x04
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned long opcode;           // 0x08: 0x598 a scope begins, 0x599 it ends
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d: 1 an instruction
    unsigned char field_e[0x24 - 0xe];
    tagSYM *sym;                    // 0x24
    void *locals;                   // 0x28: a scope marker's
    tagSYM *indirSym;               // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
};

tagUSERSCOPELIST *ItfPushNestedLocals(tagUSERSCOPELIST *scopes, Tuple *scope);
int ItfSymIsInScopes(tagUSERSCOPELIST *scopes, tagSYM *sym);
void SymSetAddrTaken(tagSYM *sym);
void SbvSetBit(tagBV *bv, unsigned long bit);

// The thread's block: the compiler's state starts 8 bytes into it.
struct ThreadState {
    unsigned char field_0[0xec10];
    tagBV *field_ec10;
};
struct ThreadBlock {
    unsigned char field_0[8];
    ThreadState state;
};
__declspec(thread) ThreadBlock tls_block;

// @ 0x1018acd0 open 90% regalloc: a guessed profile (counts, with the main loop left unrotated by bi@9.0=0:0:0), speed off, scopes in ecx and depth in eax give the original's head and tail of the loop; what is left is that the original loads last again only after the dst loop and after the call, ours at every step, and the block order
void ProcessEhAliasing(Tuple *first, Tuple *last, int, int reads, int keepBase, int scoped)
{
    tagUSERSCOPELIST *scopes = 0;
    int nested = last && last->kind == 0x1a;
    int depth = 0;
    for (Tuple *t = first; t != last; t = t->next) {
        if (nested && t->kind == 0x1a) {
            Tuple *op = t->dst;
            while (op && op != last)
                op = op->next;
            if (op == last)
                break;
        }
        if (scoped) {
            if (t->opcode == 0x598) {
                if (t->locals) {
                    depth++;
                    scopes = ItfPushNestedLocals(scopes, t);
                }
            } else if (t->opcode == 0x599 && t->locals && depth > 0) {
                scopes = scopes->outer;
                depth--;
            }
        }
        if (!(t->flags & 1))
            continue;
        if (reads) {
            for (Tuple *op = t->src; op; op = op->next) {
                tagSYM *sym;
                switch (op->kind) {
                case 3:
                    sym = op->sym;
                    break;
                case 5:
                    sym = op->indirSym;
                    break;
                default:
                    continue;
                }
                if (!sym || sym->kind == 3 || scoped && ItfSymIsInScopes(scopes, sym))
                    continue;
                if (sym->base->symbol && sym->base->symbol->storage != 4 && sym->base->outer)
                    SymSetAddrTaken(sym);
                sym->flags |= 2;
                if (!keepBase) {
                    ThreadState *state = &tls_block.state;
                    __assume(state != 0);
                    SbvSetBit(state->field_ec10, sym->base->index);
                }
                for (SymBase *base = sym->base; base; base = base->outer)
                    if (!keepBase)
                        base->flags |= 1;
            }
        }
        for (Tuple *op = t->dst; op; op = op->next) {
            tagSYM *sym;
            switch (op->kind) {
            case 2:
                sym = op->sym;
                break;
            case 6:
                sym = op->indirSym;
                break;
            default:
                continue;
            }
            if (!sym || sym->kind == 3 || scoped && ItfSymIsInScopes(scopes, sym))
                continue;
            if (sym->base->symbol && sym->base->symbol->storage != 4) {
                if (sym->base->outer)
                    SymSetAddrTaken(sym);
                else
                    sym->flags |= 2;
            }
        }
    }
}
