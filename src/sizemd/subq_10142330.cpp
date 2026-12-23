// @ 0x10142330 open 46% other: the 2005 SmdResizeWorthIt body is ported to the 2012 Tuple offsets but the opcode numbers changed between the compilers (the original tests 0x32/0x13b/0x407/0x510/0x514/0x52b/0x52e/0x53d/0x537/0x530), and the profile build's cold blocks (241 bytes) could not be reconstructed.
// SmdResizeWorthIt: is it worth shrinking this instruction to `size` bytes?

class Tuple;
struct TupleType {
    unsigned bits;
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};
class Tuple {
public:
    void *vtable;               // 0x00
    Tuple *next;                // 0x04
    unsigned long opcode;       // 0x08
    unsigned char kind;         // 0x0c
    unsigned char flags;        // 0x0d
    unsigned char field_e;      // 0x0e
    unsigned char condition;    // 0x0f
    TupleType type;             // 0x10
    int field_14;               // 0x14
    Tuple *prev;                // 0x18
    unsigned operandFlags;      // 0x1c
    unsigned short line;        // 0x20
    unsigned short field_22;    // 0x22
    union { int field_24; struct tagSYM *sym; };   // 0x24
    union { __int64 ival; int field_28; };          // 0x28
    Tuple *src;                 // 0x30
    Tuple *dst;                 // 0x34
    int field_38;               // 0x38
    int field_3c;               // 0x3c
    unsigned IsLeaf() const { return (1u << kind) & 0xffe; }
};

struct tagSYM { char field_0[0x30]; unsigned char field_30; };
extern int Speed;
Tuple *FindUse(Tuple *t, Tuple **out);
int SmdOpcodeIsShift(Tuple *t);
int CmpLeafs(Tuple *a, Tuple *b);

int __fastcall SmdResizeWorthIt(Tuple *t, int size)
{
    unsigned sz = t->type.bits & 0xfff;
    Tuple *a;
    int v;
    if (sz != 2) {
        if (sz != 4)
            return 0;
        switch (t->opcode) {
        case 0x32:
        case 0x109:
        case 0x3d5: {
            if (t->src->kind != 7)
                return 0;
            return t->src->ival != 0 && (int)t->src->ival != 0;
        }
        case 0x13b: {
            int r;
            if (size == 2) {
                Tuple *c;
                if (Speed != 0)
                    return 0;
                c = t->src->next;
                if (c->kind != 7)
                    return 0;
                v = (int)c->ival;
                r = (char)v - v;
            } else {
                Tuple *use, *dl;
                tagSYM *ds;
                unsigned uv;
                if (size != 1)
                    return 0;
                dl = t->dst;
                if (!dl->IsLeaf())
                    return 0;
                ds = (tagSYM *)dl->sym;
                if (ds->field_0 == 0)
                    return 0;
                use = FindUse(t, &use);
                if (use->opcode != 0x52b)
                    return 0;
                a = t->src->next;
                if (a->kind != 7)
                    return 0;
                v = (int)a->ival;
                if (v == 0)
                    return 1;
                if (v < 1)
                    return 0;
                uv = (unsigned)v;
                if (uv & (uv - 1))
                    return 0;
                r = CmpLeafs(t->src->next, use->src);
            }
            return r != 0;
        }
        case 0x52b:
        case 0x52e:
            break;
        default:
            return 0;
        }
        if (size == 1)
            return 1;
        if (size == 2) {
            Tuple *p = t->src;
            Tuple *l[2];
            l[0] = p;
            l[1] = p->next;
            for (int i = 0; i < 2; i++) {
                Tuple *d;
                if (l[i]->IsLeaf() && (d = (Tuple *)l[i]->sym)) {
                    unsigned short st;
                    if (d->opcode == 0x510) {
                        st = (unsigned short)d->src->type.bits;
                        if (((1 << ((st >> 12) & 0xf)) & 0xe) && (st & 0xfff) == 2)
                            return 1;
                    }
                    if ((d->type.bits & 0xfff) == 2 && d->opcode == 0x32)
                        return 1;
                }
            }
        }
        return 0;
    }
    if (size != 4)
        return 1;
    if (t->opcode == 0x32) {
        if (!t->dst->IsLeaf() || !t->dst->sym)
            return 1;
        if (!t->src->IsLeaf() || !t->src->sym)
            return 1;
    }
    a = t->src;
    if (!a)
        return 1;
    for (; a; a = a->next)
        if (a->IsLeaf() && a->sym && (a->type.bits & 0xfff) == 2 && (((Tuple *)a->sym)->type.bits & 0xfff) == 2)
            return 0;
    return 1;
}
