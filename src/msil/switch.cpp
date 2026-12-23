// build: ltcg
// MSIL switch: make a label and a switch tuple, then fill in the case list.
class Tuple;
struct tagFUNC;
struct tagSYMBOL;
struct tagLABELOFFSETLIST;
enum tagMEMPOOL { MP_HEAP = 0 };

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
    virtual int virtual_function_to_aid_debuggability();
    static void *operator new(unsigned, tagMEMPOOL);
public:
    typedef void (__fastcall *Insert)(Tuple *, Tuple *);
    Tuple *next;
    unsigned long opcode;
    unsigned char kind, flags;
    char field_e[2];
    TupleType type;
    int field_14;
    Tuple *prev;                                      // +0x18: on the reader's stack, the entry below
    char field_1c[0xc];

    Tuple(unsigned char k) : kind(k) {}
    static void InsertBefore(Tuple *, Tuple *);
    static void Free(Tuple *);
    static Tuple *UseLeaf(Tuple *);
    static Tuple *AddToBranchList(Tuple *, Tuple *);
    static void CompleteInstr(Tuple *, Tuple *, Insert);
    static Tuple *MakeLabel(tagSYMBOL *);
    static Tuple *MakeSwitch(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeCaseListNext(Tuple *, Tuple *, long, long, Tuple *);
};
class IntConstTuple : public Tuple {
public:
    int value;                                        // +0x28
};
class SwitchTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    char field_28[8];
    Tuple *src, *dst;
    unsigned field_38;
    Tuple *defaultTarget;                             // +0x3c
    Tuple *cases;                                     // +0x40
    char field_44[0x10];
    SwitchTuple() : Tuple(19) {}
};
extern TupleType g_103fa150;
unsigned long MapOpcode(unsigned long);
tagSYMBOL *funcnewlabel(tagFUNC *);
Tuple *MSILGetTargetLabel(tagLABELOFFSETLIST *, unsigned);

// The original was linked knowing that this maker never reads its fifth argument, so the caller below pushes a
// register nobody loaded for it. Its body and its other caller (both matched in files of their own) are here for
// the whole-program link.
__declspec(noinline) Tuple *Tuple::MakeSwitch(unsigned long op, TupleType type, Tuple *src, Tuple *target,
                                              Tuple *, Insert insert, Tuple *where)
{
    SwitchTuple *t = new (MP_HEAP) SwitchTuple;
    t->flags |= 1;
    t->opcode = MapOpcode(op);
    t->type = type;
    t->cases = 0;
    t->defaultTarget = target;
    if (target)
        AddToBranchList(target, t);
    if (src)
        t->src = UseLeaf(src);
    CompleteInstr(where, t, insert);
    return t;
}

Tuple *ExceptMakeScopeExit(void (*insert)(Tuple *, Tuple *), Tuple *where, Tuple *target)
{
    return Tuple::MakeSwitch(0x551, g_103fa150, 0, target, 0, insert, where);
}

// @ 0x10201190 exact
Tuple *MSILSwitch(Tuple *stack, Tuple *offsets, Tuple *where, tagFUNC *func, unsigned base, tagLABELOFFSETLIST *labels)
{
    Tuple *index = stack;
    stack = stack->prev;
    Tuple *label = Tuple::MakeLabel(funcnewlabel(func));
    Tuple::InsertBefore(where, label);
    Tuple *sw = Tuple::MakeSwitch(0x550, index->type, index, label, 0, Tuple::InsertBefore, label);

    // The offsets are listed first to last, the case list is built from its end.
    int n = 0;
    Tuple *reversed = 0;
    while (offsets) {
        Tuple *next = offsets->next;
        offsets->next = reversed;
        ++n;
        reversed = offsets;
        offsets = next;
    }
    if (--n >= 0) {
        do {
            Tuple *entry = reversed;
            unsigned offset = ((IntConstTuple *)entry)->value;
            reversed = entry->next;
            Tuple::Free(entry);
            Tuple *target = MSILGetTargetLabel(labels, base + offset);
            Tuple::MakeCaseListNext(sw, target, n, n, ((SwitchTuple *)sw)->cases);
        } while (--n >= 0);
    }
    return stack;
}
