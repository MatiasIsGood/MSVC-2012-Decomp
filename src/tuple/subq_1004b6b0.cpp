// @ 0x1004b6b0 open 81% inline: SetRenameTmpSym is inlined at one call site in the original (SymMakeEquiv visible) and called at the others; registers and frame slots differ
// Tuple::CopyOneUnique: copies one tuple and renames the single-definition temps it
// defines or uses (tuple.obj). 2005: MSVC-2005-Decomp/c2/tuple.c TupCopyOneUnique.

class Tuple;

struct tagLABEL {
    char field_0[0x37];
    Tuple *tuple;                                   // 0x37
};

struct tagSYM {
    char field_0[0x8];
    char kind;                                      // 0x08
    char field_9[3];
    tagSYM *base;                                   // 0x0c
    tagSYM *equivNext;                              // 0x10
    unsigned ty;                                    // 0x14
    Tuple *def;                                     // 0x18
    char field_1c[8];
    int size;                                       // 0x24
    int offset;                                     // 0x28
    char field_2c[0xc];
    unsigned char fl7;                              // 0x38
};

class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    unsigned opcode;                                // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d
    char field_e[10];
    Tuple *prev;                                    // 0x18
    unsigned operandFlags;                          // 0x1c
    char field_20[4];
    tagSYM *sym;                                    // 0x24
    tagSYM *reg;                                    // 0x28
    int field_2c;                                   // 0x2c
    union { Tuple *src; int field_30; };             // 0x30
    Tuple *dst;                                     // 0x34
    int field_38;
    int field_3c;
    unsigned IsLeaf() const { return (1u << kind) & 0xffe; }
    static Tuple *CopyOneUnique(Tuple *, Tuple *);
    static Tuple *Copy(Tuple *, int);
    static tagSYM *SetRenameTmpSym(tagSYM *);
    static tagSYM *GetRenameTmpSym(tagSYM *);
    static void SymSetSyDef(tagSYM *, Tuple *);
};

tagLABEL *newlabel();
void MakeCondSetterList(Tuple *, Tuple *);
void PogoTupCopy(int, Tuple *, Tuple *);
void __declspec(noreturn) __fastcall assert(const unsigned short *file, int line);
extern const unsigned short g_1002ba08[];
extern __declspec(thread) int tls_1073c;

#define SETSYDEF_WALK(sym, newdef) do {                                              \
        if (!(sym)->base->equivNext) (sym)->def = (newdef);                          \
        else { tagSYM *m; for (m = (sym)->base; m; m = m->equivNext)                 \
            if (m == (sym) || (m->offset < (sym)->size + (sym)->offset &&            \
                              (sym)->offset < m->size + m->offset)) m->def = (newdef);\
        }                                                                           \
    } while (0)

Tuple *__fastcall Tuple::CopyOneUnique(Tuple *t, Tuple *unused)
{
    Tuple *n = Copy(t, 0);
    Tuple *l;
    tagSYM *old;
    tagSYM *s;
    tagSYM *r;

    if (t->kind == 0x1a) {
        n->field_2c = (int)newlabel();
        ((tagLABEL *)n->field_2c)->tuple = n;
        n->field_30 = 0;
    }
    if (!(n->flags & 1))
        return n;
    for (l = n->dst; l; l = l->next) {
        if ((l->IsLeaf() & 6) && (old = l->sym)->def) {
            s = SetRenameTmpSym(old);
            l->sym = s;
            SETSYDEF_WALK(s, n);
            if (l->kind == 1) {
                r = l->reg;
                if (r->kind == 3 && r->def) {
                    if (r == old) {
                        l->reg = l->sym;
                    } else {
                        r = SetRenameTmpSym(r);
                        l->reg = r;
                        SymSetSyDef(r, n);
                    }
                } else if (l->kind == 1 && r != 0 && r->kind == 1) {
                    ;
                } else {
                    assert(g_1002ba08, r ? 0x9f0 : 0xa1b);
                }
            }
        } else if (l->kind == 1 && (l->sym->fl7 & 0x40)) {
            s = SetRenameTmpSym(l->sym);
            l->sym = s;
            if (l->kind == 1) {
                if (l->reg->fl7 & 0x40)
                    l->reg = s;
                else if (l->reg->kind == 1)
                    ;
                else
                    assert(g_1002ba08, l->reg ? 0x9f0 : 0xa1b);
            }
        }
    }
    for (l = n->src; l; l = l->next) {
        if ((l->IsLeaf() & 6) && (old = l->sym)->def) {
            s = GetRenameTmpSym(old);
            l->sym = s;
            if (l->kind == 1) {
                r = l->reg;
                if (r->kind == 3 && r->def) {
                    if (r == old)
                        l->reg = s;
                    else
                        l->reg = GetRenameTmpSym(r);
                } else if (l->kind == 1 && r != 0 && r->kind == 1) {
                    ;
                } else {
                    assert(g_1002ba08, r ? 0x9f0 : 0xa1b);
                }
            }
        } else if (l->kind == 1 && (old = l->sym)->fl7 & 0x40) {
            s = GetRenameTmpSym(old);
            l->sym = s;
            if (l->kind == 1) {
                if (l->reg->fl7 & 0x40)
                    l->reg = s;
                else if (l->reg->kind == 1)
                    ;
                else
                    assert(g_1002ba08, l->reg ? 0x9f0 : 0xa1b);
            }
        }
    }
    if (n->kind == 0x11 && n->field_3c) {
        n->field_3c = 0;
        MakeCondSetterList(n, n->src->next->sym->def);
    }
    if (tls_1073c == 1 && (t->flags & 1))
        PogoTupCopy(1, n, t);
    return n;
}

