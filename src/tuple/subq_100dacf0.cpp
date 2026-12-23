// @ 0x100dacf0 open 73% layout: the profile build splits the switch into hot cases plus 191 bytes of cold blocks, and its frame is `and esp,-8; sub esp,0x14` where ours is plain `sub esp,0x14`; the case values were reconstructed from the 2005 TupCopy scaffold, not from the jump table.
// Tuple::Copy: allocate a tuple of the same kind, copy its bytes over, then
// deep-copy what the kind owns (memory operands, instruction src/dst chains,
// branch and switch targets) and mark the copied children.

struct tagSYM;
struct tagBLOCK;
struct tagSYMBOL;

enum tagMEMPOOL { MP_HEAP = 0 };
struct TupleType {
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;               // 0x00
    Tuple *next;                // 0x04
    int opcode;                 // 0x08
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
    int field_24;               // 0x24
    int field_28;               // 0x28
    int field_2c;               // 0x2c
    Tuple *src;                 // 0x30
    Tuple *dst;                 // 0x34
    int field_38;               // 0x38
    int field_3c;               // 0x3c
    Tuple *field_40;            // 0x40

    static Tuple *__fastcall Alloc(unsigned char kind, tagMEMPOOL pool);
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *CopyUniqueList(Tuple *t, Tuple **map);
    static void AppendSrcInstrMemRefRegs(Tuple *t);
    static int HasBranchLabel(Tuple *t);
    static Tuple *AddToBranchList(Tuple *a, Tuple *b);
    static Tuple *CopyCondSetterList(Tuple *t);
    static Tuple *MakeCaseListNext(Tuple *t, long a, long b, Tuple *c, Tuple *d);
    static void Vectorize_ShallowCopyDoLoop(Tuple *t, Tuple *n);
    unsigned IsLeaf() const { return (1u << kind) & 0xffe; }
};

extern const int TupKindSize[];
extern __declspec(thread) int tls_1073c;
void PogoTupCopy(Tuple *t, Tuple *n, int flag);
void EhCopyOPPUSHSTATE(Tuple *t, Tuple *n);
void SehCopyOPFINALLYCALL(Tuple *t, Tuple *n);
char *getmem(unsigned, unsigned);
extern "C" void *__cdecl memcpy(void *, const void *, unsigned);

// The kinds whose operands are copied by the instruction arm.
static __forceinline int IsInstrKind(unsigned kind)
{
    unsigned bits = (1u << kind) & 0xffee;
    return bits != 0;
}

Tuple *__fastcall Tuple::Copy(Tuple *t, tagMEMPOOL pool)
{
    unsigned char kind = t->kind;
    Tuple *n = Alloc(kind, pool);
    unsigned char heap = n->field_e & 1;
    Tuple *l, *d, *c, *head, *last;
    char memref;

    memcpy(n, t, TupKindSize[kind]);
    n->field_e ^= (n->field_e ^ heap) & 1;
    n->next = 0;
    switch (kind) {
    case 2:
        n->operandFlags &= ~0x40c0;
        break;
    case 0x1a: case 0x19: case 0x1d: case 0x1e: case 0x1f: case 0x20: case 0x21:
        n->operandFlags &= ~0x40;
        break;
    case 10: case 11: case 12: case 13: case 14: case 15: case 0x16: case 0x17:
        if (t->src) {
            n->src = Copy(t->src, pool);
            n->src->operandFlags |= 0x40;
            n->src->operandFlags |= 0x80;
        }
        if (t->dst) {
            n->dst = Copy(t->dst, pool);
            n->dst->operandFlags |= 0x40;
            n->dst->operandFlags |= 0x80;
        }
        n->operandFlags &= ~0x40;
        n->field_3c = t->field_3c;
        break;
    case 1: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 0x10:
    case 0x11: case 0x12: case 0x13: case 0x14: case 0x15:
        if (kind == 0x15) {
            n->field_3c = (int)CopyUniqueList((Tuple *)t->field_3c, 0);
        } else if (kind == 0x14) {
            if (t->field_3c)
                n->field_3c = (int)CopyUniqueList((Tuple *)t->field_3c, 0);
        } else if (kind == 0x1f) {
            n->field_3c = (int)getmem(0, 0xe8);
            Vectorize_ShallowCopyDoLoop(t, n);
        } else if (t->opcode == 0x549) {
            SehCopyOPFINALLYCALL(t, n);
        } else if (t->opcode == 0x58d) {
            EhCopyOPPUSHSTATE(t, n);
        }
        if (kind != 0x14 && kind != 0x15 && kind != 0x1f) {
            memref = 0;
            if ((l = t->src) != 0) {
                d = n->src = Copy(l, pool);
                if (d->IsLeaf())
                    d->operandFlags |= 0x40;
                for (l = l->next; l; l = l->next) {
                    if (l->IsLeaf() && (l->operandFlags & 0x80)) {
                        memref = 1;
                    } else {
                        d->next = Copy(l, pool);
                        d = d->next;
                        if (d->IsLeaf())
                            d->operandFlags |= 0x40;
                    }
                }
            }
            if ((l = t->dst) != 0) {
                d = n->dst = Copy(l, pool);
                if (d->IsLeaf())
                    d->operandFlags |= 0x40;
                for (l = l->next; l; l = l->next) {
                    d->next = Copy(l, pool);
                    d = d->next;
                    if (d->IsLeaf())
                        d->operandFlags |= 0x40;
                }
            }
            if (memref)
                AppendSrcInstrMemRefRegs(n);
            if (kind == 0x11) {
                if (HasBranchLabel(n)) {
                    Tuple *label = n->src->field_24 ? (Tuple *)n->src->field_24 : 0;
                    AddToBranchList((Tuple *)n->src->field_24, n);
                    (void)label;
                }
            } else if (kind == 0x13) {
                AddToBranchList((Tuple *)n->field_3c, n);
                head = 0;
                last = 0;
                for (c = n->field_40; c; c = c->next) {
                    d = MakeCaseListNext(n, c->field_28, c->field_2c, (Tuple *)c->field_24, 0);
                    if (!head)
                        head = d;
                    else
                        last->next = d;
                    last = d;
                }
                n->field_40 = head;
            }
            if (kind == 0x11 && n->field_3c)
                n->field_3c = (int)CopyCondSetterList((Tuple *)n->field_3c);
        }
        n->prev = 0;
        break;
    case 0x18: case 0x1b: case 0x1c: case 0x22: case 0x23: case 0x24: case 0x25:
        n->prev = 0;
        break;
    default:
        __assume(0);
    }
    if (tls_1073c && (t->flags & 1))
        PogoTupCopy(t, n, 0);
    return n;
}
