// One argument-map node per formal of the inlinee: maps formals to actuals and decides
// whether an actual may replace the formal outright.

struct tagARGMAP;
struct tagFUNC;
class Tuple;

class Tuple {
public:
    Tuple *prev;              // 0x00
    Tuple *next;              // 0x04
    int opcode;               // 0x08
    unsigned char kind;       // 0x0c
    unsigned char iflags;     // 0x0d
    char field_0e[2];
    unsigned char field_10;   // 0x10
    char field_11[7];
    unsigned char field_18;   // 0x18
    char field_19[0xb];
    struct tagSYM *sym;       // 0x24
    char field_28[8];
    Tuple *src;               // 0x30
    Tuple *field_34;          // 0x34
};

struct tagSYMBase {
    char field_0[0x1c];
    void *hsh;                // 0x1c
    char field_20[0x14];
    tagARGMAP *hshIndirNext;  // 0x34
};

struct tagSYM {
    struct tagSYM *equivNext; // 0x00
    int offset;               // 0x04
    int size;                 // 0x08
    tagSYMBase *base;         // 0x0c
    unsigned ty;              // 0x10
    unsigned char fl5;        // 0x14
    char field_15[3];
    Tuple *def;               // 0x18
};

struct tagARGMAP {
    char field_0[4];
    Tuple *actual;            // 0x04
    Tuple *formal;            // 0x08
    Tuple *repl;              // 0x0c
};

struct tagFUNC {
    char field_0[4];
    void *retSym;             // 0x04
    char field_8[0xa4];
    unsigned flags;           // 0xac
};

extern __declspec(thread) int tls_index;
extern __declspec(thread) char tls_0[];
extern int Wvm_flag;

void *__fastcall getmem(unsigned pool, unsigned size);
Tuple *__fastcall Copy(Tuple *t, int flag);
int __fastcall KilledBetween(Tuple *leaf, Tuple *start, Tuple *end);
int __fastcall TreeKilledBetween(Tuple *tree, Tuple *start, Tuple *end);
int __fastcall IsCompatibleWith(void *type, int *other);
int __fastcall IsDPDebugCodegen();
struct tagSYM *__fastcall FindUse(Tuple *t, Tuple **out);
Tuple *__fastcall FindNextUseSym(Tuple *t, struct tagSYM *sym, int flag);
Tuple *__fastcall SduTreeRoot(Tuple *t);
void __fastcall SduHoistTuple(Tuple *t);
void __fastcall SduMoveExpr(Tuple *t);

// @ 0x100b9e10 open 67% layout: ported from the 2005 source with the 2012 ARGMAP/Tuple offsets; the alloca hoist path and the equivalence-chain walk are approximated and the profile-moved block order differs 67%
tagARGMAP *__fastcall BuildArgMap(tagFUNC *inl, Tuple *ent, Tuple *call)
{
    tagARGMAP *head = 0, *prev = 0, *n;
    Tuple *a;
    Tuple *fl;

    if (inl->retSym == 0) {
        a = call->src;
    } else {
        Tuple *d;
        head = n = (tagARGMAP *)getmem(8, 0x10);
        d = call->src->sym->def;
        n->actual = d;
        n->repl = Copy(d->src, 0);
        n->repl->prev = 0;
        n->formal = (Tuple *)inl->retSym;
        ((tagSYM *)n->formal)->base->hshIndirNext = n;
        ((tagSYM *)n->formal)->base->hsh = inl;
        a = call->src->next;
        prev = n;
    }
    fl = *(Tuple **)((char *)ent + 0x2c);
    a = a->next;
    for (;;) {
        Tuple *d, *v;
        tagSYM *fs, *c;
        int plain;
        int link;

        if (a == 0)
            break;
        d = a->sym->def;
        if (((1 << a->kind) & 6) == 0 || d == 0)
            break;
        if (d->opcode != 0x50d && d->opcode != 0x524)
            break;
        n = (tagARGMAP *)getmem(8, 0x10);
        n->repl = 0;
        n->actual = d;
        fs = fl->sym;
        n->formal = (Tuple *)fs;
        fs->base->hshIndirNext = n;
        fs->base->hsh = inl;
        v = d->src;
        link = 0;
        if (Wvm_flag && v->kind == 4 && (*(unsigned *)((char *)v->sym + 0x20) & 0x40))
            link = 1;
        else if (!IsCompatibleWith((char *)a + 0x10, (int *)((char *)fl + 0x10)))
            link = 1;
        else {
            plain = v->kind == 0xe && d == 0;
            for (c = (tagSYM *)fs->base; c; c = c->equivNext) {
                int bad = 0;

                if (c == fs)
                    bad = 1;
                else if (c->offset < fs->size + fs->offset && fs->offset < c->size + c->offset)
                    bad = 1;
                if (!bad)
                    continue;
                if (!plain || ((c->ty >> 12) != 0xd && (c->ty >> 12) != 0xe && (c->ty >> 12) != 0xf)) {
                    if ((c->ty >> 12) == 5) {
                        if ((fs->ty & 0xf000) != 0x5000)
                            link = 1;
                    } else {
                        if ((fs->ty & 0xf000) == 0x5000)
                            link = 1;
                    }
                    if (fs->size < c->size)
                        link = 1;
                }
            }
            if ((fs->fl5 & 2) != 0)
                link = 1;
            else {
                n->repl = v;
                {
                    int killed = 0;
                    unsigned k = 1u << (v->kind & 0x1f);

                    if ((k & 6) == 0 || v->sym->def == 0) {
                        if (v->kind == 0xe) {
                            if ((v->field_10 & 0x40) == 0)
                                killed = KilledBetween(v, d, call);
                            else
                                killed = 1;
                        } else if (v->kind == 0x14) {
                            if ((inl->flags & 0x10) || (v->field_10 & 0x40) || KilledBetween(v, d, call))
                                killed = 1;
                            else {
                                Tuple *ad = v->field_34;
                                if (ad->kind == 0xe && ad->sym->def)
                                    killed = TreeKilledBetween(ad->sym->def, d, call);
                                else if (ad->kind == 0xe)
                                    killed = (ad->field_10 & 0x40) ? 1 : KilledBetween(ad, d, call);
                            }
                        }
                    } else {
                        Tuple *tree = v->sym->def;
                        if (tree->opcode == 0x2cc && *(unsigned short *)((char *)tree + 0x48) == 0xde) {
                            Tuple *cl = call;
                            Tuple *dd;
                            do {
                                cl = FindNextUseSym(cl, *(tagSYM **)((char *)cl->field_34 + 0x18), 0);
                            } while (cl->kind != 0xe);
                            dd = cl->field_34;
                            if (dd) {
                                if (dd->kind == 0xe && dd->sym->def) {
                                    Tuple *root = SduTreeRoot(cl);
                                    SduHoistTuple(dd->sym->def);
                                    if (root->kind != 0x12
                                        || (root->src && ((1u << (root->src->kind & 0x1f)) & 6)
                                            && root->src->sym->def))
                                        SduMoveExpr(root);
                                }
                                *(unsigned char *)((char *)dd->sym + 0xb) |= 4;
                            }
                        }
                        tree = n->repl->sym->def;
                        if (!(tree->opcode == 0x2cc && *(unsigned short *)((char *)tree + 0x48) == 0x21b)
                            && !(inl->flags & 0x10))
                            killed = TreeKilledBetween(tree, d, call);
                    }
                    if (killed)
                        n->repl = 0;
                }
            }
        }
        if (link)
            continue;
        if (n->repl) {
            if (prev == 0)
                head = n;
            else
                prev->formal = (Tuple *)n;
            prev = n;
        }
        a = a->next;
    }
    return head;
}
