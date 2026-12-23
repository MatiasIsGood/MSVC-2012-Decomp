// @ 0x1008d020 open 84% regalloc: t/symbol registers swapped, 3-local frame, callconv folded

struct tagSYMBOL;
struct tagSYMLINK {
    int field_0;
    int field_4;
};
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;              // 0x04
    unsigned char kind;             // 0x08
    unsigned char field_9, field_a, field_b;
    tagSYMLINK *owner;              // 0x0c
    int field_10;
    int lifetime;                   // 0x14
    class Tuple *definition;        // 0x18
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned char flags;            // 0x20
    char field_21[0x13];
    unsigned char storage;          // 0x34
    char field_35[6];
    unsigned bits;
    char field_3f[0x11];
    unsigned callconv : 7;
    unsigned field_50 : 25;
};
#pragma pack(pop)
class Tuple {
public:
    void *field_0;
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    char field_e[0x16];
    union { int field_24; tagSYM *sym; };   // 0x24
    char field_28[8];
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    char field_38[4];
    Tuple *inlineList;              // 0x3c
    static Tuple *__fastcall FindNext(Tuple *t, unsigned char kind);
    static tagSYMBOL *__fastcall GetCallFeSym(Tuple *t);
    static void __fastcall RemoveEx(Tuple *t);
    static void __fastcall Remove(Tuple *t, int how);
    static Tuple *MakeBlock();
};
// The tuple at inlineList heads a list: its first word is the head and bit 4 of the word at 8 flags it.
struct InlineHead {
    Tuple *first;                   // 0x00
    int field_4;                    // 0x04
    unsigned opcode;                // 0x08
};
Tuple *__fastcall FindReturnUserVar(Tuple *t, Tuple **out, unsigned char n);
void __fastcall SduRemoveTree(Tuple *t);

__forceinline int refMask(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

class RefCounting {
private:
    static void __fastcall RemoveParameterBirthIfRequested(Tuple *t);
};

void __fastcall RefCounting::RemoveParameterBirthIfRequested(Tuple *t)
{
    Tuple *p = Tuple::FindNext(((InlineHead *)t->inlineList)->first, 0xe);
    Tuple *src = p->src->next->sym->definition->src;
    if (refMask(src) && src->sym->definition)
        src = src->sym->definition->src;
    tagSYMBOL *symbol = src->sym->symbol;
    if (!(symbol->flags & 4)) {
        for (; t; t = t->next) {
            if (!(t->flags & 1))
                continue;
            if (t->kind != 0xe)
                continue;
            tagSYMBOL *fe = Tuple::GetCallFeSym(t);
            if (!fe)
                continue;
            if (fe->storage != 4)
                continue;
            if ((fe->callconv & 0x7f) != fe->storage)
                continue;
            Tuple *out;
            Tuple *r = FindReturnUserVar(t, &out, fe->storage);
            tagSYM *s;
            if (r->kind == 2)
                s = r->sym;
            else if (r->kind == 1)
                s = r->sym;
            else
                continue;
            if (!s->owner->field_4)
                continue;
            if (s->symbol != symbol)
                continue;
            if (out != t)
                Tuple::Remove(out, 0);
            SduRemoveTree(t);
            ((InlineHead *)t->inlineList)->opcode |= 0x10;
            break;
        }
    }
    Tuple *first;
    if (!(symbol->flags & 4)) {
        first = ((InlineHead *)t->inlineList)->first;
        if (first->kind == 0x19) {
            Tuple *q = first->next;
            while (q) {
                Tuple *next = q->next;
                Tuple::RemoveEx(q);
                q = next;
            }
        } else {
            first = Tuple::MakeBlock();
        }
    } else {
        first = Tuple::MakeBlock();
    }
    ((InlineHead *)t->inlineList)->first = first;
}
