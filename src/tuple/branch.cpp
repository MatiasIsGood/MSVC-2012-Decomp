// build: ltcg
// Retargeting the entries of a jump table.
struct tagSYMBOL;
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;
};
enum tagMEMPOOL { MP_HEAP = 0 };
enum { KIND_LABEL = 0x1a, OP_TABLE_ENTRY = 0x74 };

class Tuple {
    static void *operator new(unsigned, tagMEMPOOL);
    virtual int virtual_function_to_aid_debuggability();
public:
    Tuple *next;
    unsigned long opcode;
    unsigned char kind, flags, field_e, condition;
    Tuple(unsigned char k) : kind(k) {}

    static Tuple *FindNext(Tuple *, unsigned char);
    static void Free(Tuple *);
    static Tuple *MakeLabelRef(Tuple *, int);
    static void RemoveFromBranchList(Tuple *, Tuple *);
    static Tuple *AddToBranchList(Tuple *, Tuple *);
    static void ReplaceJumpTableTarget(Tuple *, Tuple *, Tuple *);
};
class CodeAddrTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    char field_10[0x14];
    tagSYMBOL *symbol;
    int field_28;
    CodeAddrTuple() : Tuple(4) {}
};
class LabelTuple : public Tuple {
public:
    char field_10[0x1c];
    tagSYMBOL *symbol;
};
class MemRefTuple : public Tuple {
public:
    char field_10[0x1c];
    tagSYM *table;
};
class InstrTuple : public Tuple {
public:
    char field_10[0x20];
    Tuple *src;
};
unsigned long MapOpcode(unsigned long);

// The body of leaf_constructors.cpp: it does not read its second argument, and the link leaves that out of the call.
__declspec(noinline) Tuple *Tuple::MakeLabelRef(Tuple *label, int)
{
    CodeAddrTuple *t = new(MP_HEAP) CodeAddrTuple;
    t->opcode = MapOpcode(0x506);
    t->symbol = static_cast<LabelTuple *>(label)->symbol;
    return t;
}

// @ 0x101e78e0 open 97% regalloc: with frame align pad only the reload of from differs: it stands in front of the opcode test here, behind it in the original
void Tuple::ReplaceJumpTableTarget(Tuple *jump, Tuple *from, Tuple *to)
{
    MemRefTuple *src = (MemRefTuple *)((InstrTuple *)jump)->src;
    Tuple *t = jump;
    do {
        t = FindNext(t, KIND_LABEL);
    } while (t && ((LabelTuple *)t)->symbol != src->table->symbol);
    for (;;) {
        InstrTuple *entry;
        CodeAddrTuple *target;
        do {
            t = t->next;
            if (t->opcode != OP_TABLE_ENTRY)
                return;
            entry = (InstrTuple *)t;
            target = (CodeAddrTuple *)entry->src;
        } while (target->symbol != ((LabelTuple *)from)->symbol);
        RemoveFromBranchList(from, jump);
        Free(target);
        entry->src = MakeLabelRef(to, 0);
        AddToBranchList(to, jump);
    }
}
