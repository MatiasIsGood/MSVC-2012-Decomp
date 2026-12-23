// Collects the symbols a function references (the SSA candidates) into *list, and marks the
// non-global outputs of __asm blocks as not restrict (wpatd.obj).
struct tagSYM;
struct tagSYMBOL;
struct tagBESYMLIST;

class Tuple {
public:
    void *vtable;                 // 0x00
    Tuple *next;                  // 0x04
    unsigned opcode;              // 0x08
    unsigned char kind;           // 0x0c
    unsigned char flags;          // 0x0d
    unsigned char field_e;
    unsigned char condition;
    unsigned typeBits;            // 0x10
    unsigned field_14;
    Tuple *prev;                  // 0x18
    unsigned operandFlags;        // 0x1c
    unsigned short line;          // 0x20
    unsigned short symbolTag;
    union { int field_24; tagSYM *sym; };
    union { int field_28; void *reg; };
    union { int field_2c; Tuple *parameters; };
    Tuple *src;                   // 0x30
    Tuple *dst;                   // 0x34
    int field_38;
    int field_3c;                 // 0x3c
};

struct tagSYM {
    char field_0[0xc];
    struct tagSSR *ssr;           // 0x0c
};

struct tagBESYMLIST {
    tagBESYMLIST *next;
    tagSYM *sym;
};

struct tagFUNC {
    char field_0[0xe4];
    unsigned flags;               // 0xe4
    char field_e8[0x10];
    Tuple *field_3c;              // hmm
};

char *getmem(unsigned, unsigned);
int WpaSymIsSafe(tagSSR *);
int WpaSymIsGlobal(tagSSR *);
int WpaSymIsUnaliasedScalar(tagSSR *);
int WpaSymIsListMember(tagSYM *, tagBESYMLIST *);
void WpaSetSymNoRestrict(tagSSR *);
void WpaTDMakeAsmConserv(Tuple *);
Tuple *EhFuncletTuples(Tuple *, tagBESYMLIST **);

// @ 0x100ce7e0 open 64%
void __fastcall WpaTDEnterTupList(tagFUNC *f, Tuple *t, tagBESYMLIST **list)
{
    while (t != 0) {
        Tuple *l;
        switch (t->opcode) {
        case 0x555:                 // funclets: the body is a list of its own
            WpaTDEnterTupList(f, EhFuncletTuples(t, list), list);
            break;
        case 0x579: {               // __asm: mark the outputs and be conservative
            for (l = t->dst; l != 0; l = l->next) {
                if (l->kind == 2 && l->sym != 0 && l->sym->ssr != 0 &&
                    !WpaSymIsGlobal(l->sym->ssr))
                    WpaSetSymNoRestrict(l->sym->ssr);
            }
            WpaTDMakeAsmConserv(t);
            break;
        }
        default:
            if (t->flags & 1) {
                for (l = t->dst; l != 0; l = l->next) {
                    if (l->kind == 2) {
                        tagSYM *base = l->sym;
                        if (base != 0) {
                            tagSSR *ssr = base->ssr;
                            if (ssr != 0 && !WpaSymIsSafe(ssr) &&
                                !WpaSymIsListMember(base, *list)) {
                                tagBESYMLIST *n = (tagBESYMLIST *)getmem(0, sizeof(tagBESYMLIST));
                                n->next = *list;
                                n->sym = base;
                                *list = n;
                            }
                        }
                    }
                }
                for (l = t->src; l != 0; l = l->next) {
                    if (l->kind == 2) {
                        tagSYM *base = l->sym;
                        if (base != 0) {
                            tagSSR *ssr = base->ssr;
                            if (ssr != 0 && WpaSymIsUnaliasedScalar(ssr) &&
                                !WpaSymIsListMember(base, *list)) {
                                tagBESYMLIST *n = (tagBESYMLIST *)getmem(0, sizeof(tagBESYMLIST));
                                n->next = *list;
                                n->sym = base;
                                *list = n;
                            }
                        }
                    }
                }
            }
            break;
        }
        t = t->next;
    }
}
