// sehgenw.obj: builds the return stubs of the EH funclets.

class TupleType {
public:
    unsigned bits;
};

struct tagSYM;
struct tagSYMBOL;
struct TagTuple;

class Tuple {
public:
    void *vtable;                                       // 0x00
    Tuple *next;                                        // 0x04
    unsigned long opcode;                               // 0x08
    unsigned char kind, flags, field_e, condition;       // 0x0c
    TupleType type;                                     // 0x10
    int field_14;
    union { Tuple *prev; Tuple *ud_link; };              // 0x18
    union { void *block; unsigned operandFlags; void *region; };  // 0x1c
    unsigned short line, field_22;                       // 0x20
    union { int field_24; tagSYM *sym; };                // 0x24
    union { int field_28; void *reg; };                  // 0x28
    union { int field_2c; void *indirectSym; Tuple *parameters; };  // 0x2c
    Tuple *src;                                         // 0x30
    Tuple *dst;                                         // 0x34
    static Tuple *__fastcall FindPrevLabelOrInstr(Tuple *t);
    static Tuple *__fastcall FindNextLabelOrInstr(Tuple *t);
    static Tuple *__fastcall FindNextInstr(Tuple *t);
    static void __fastcall InsertAfter(Tuple *where, Tuple *t);
    static void __fastcall Remove(Tuple *t);
    static Tuple *__fastcall MakeReturn(unsigned long op, TupleType type, Tuple *a,
                                        void (__fastcall *fn)(Tuple *, Tuple *), Tuple *where);
    static Tuple *__fastcall MakeSym(unsigned long op, TupleType type, tagSYM *sym);
    static Tuple *__fastcall MakeUnaryNoDst(unsigned long op, TupleType type, Tuple *a,
                                            void (__fastcall *fn)(Tuple *, Tuple *), Tuple *where);
    static Tuple *__fastcall MakeBranch(unsigned long op, unsigned char cond, Tuple *a, Tuple *b,
                                        Tuple *c, void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
    static Tuple *__fastcall ReplaceBranchTarget(Tuple *t, Tuple *target, int);
    static Tuple *__fastcall FindOrMakeAnAdjacentLabel(Tuple *t);
    static Tuple *__fastcall MakeLabel(tagSYMBOL *sym);
};

tagSYMBOL *__fastcall newlabel();

struct tagSYMBOL {
    char field_0[0x20];
    unsigned field_20;                                  // 0x20
    char field_24[0x17];
    unsigned field_3b;                                  // 0x3b
};
struct tagSYM {
    TupleType type;                                     // 0x00
    tagSYM *next;                                       // 0x04
    unsigned char kind;                                 // 0x08
    char field_9[3];
    int field_c;                                        // 0x0c
    char field_10[0x10];
    unsigned field_20;                                  // 0x20
    char field_24[0x31];
    void *field_55;                                     // 0x55
};
struct tagTUPLIST {
    tagTUPLIST *next;                                   // 0x00
    Tuple *tuple;                                       // 0x04
    char field_8[8];
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *marker;                                      // 0x1c
    Tuple *last;                                        // 0x20
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    tagSYMBOL *symbol;                                  // 0x00
    char field_4[4];
    tagFLOWGRAPH *graph;                                // 0x08
};

extern TupleType g_103fa154;
extern unsigned long SymExtractOpcode[];
extern void *g_100db600;                                // InsertAfter
tagSYM *__fastcall newname(int, int, int, int, unsigned);
tagSYM *__fastcall SymMakeUserVar(tagSYM *sym);
Tuple *__fastcall WvmGetNontrivialRetTypeFromSig(tagSYMBOL *sig);

// @ 0x101b0ca0 open 33% partial: the first stub (ret type, newname/SymMakeUserVar, MakeReturn 0x621, MakeSym + MakeUnaryNoDst 0x5c8/0x5d5/0x5ce) is outlined; the list loop's branch/label rewrites and the cold EH paths are not
void __fastcall WvmEhCreateRetStubs(tagTUPLIST *list, tagTUPLIST *list2, tagFUNC *func)
{
    if (list->tuple->type.bits != g_103fa154.bits) {
        Tuple *retType = WvmGetNontrivialRetTypeFromSig(func->symbol);
        tagSYM *var = newname(1, 0, 4, 0, func->symbol->field_3b & 0x1f);
        var->field_55 = retType;
        if (retType)
            var->field_20 |= 0x2000000;
        var = SymMakeUserVar(var);
        Tuple *instr = Tuple::FindPrevLabelOrInstr(func->graph->last->last);
        if (!(instr->flags & 1)) {
            Tuple *label = Tuple::MakeLabel(newlabel());
            Tuple::InsertAfter(instr, label);
            instr = label;
        }
        Tuple::MakeReturn(0x621, var->type, 0, Tuple::InsertAfter, instr);
        int k = var->kind == 5 ? 0 : -1;
        Tuple *op = Tuple::MakeSym(SymExtractOpcode[var->kind], var->type, var);
        Tuple::MakeUnaryNoDst((k & 0xd) + 0x5c8, var->type, op, Tuple::InsertAfter, instr);
        for (; list; list = list->next) {
            Tuple *prev = Tuple::FindPrevLabelOrInstr(list->tuple);
            Tuple *next = Tuple::FindNextLabelOrInstr(list->tuple);
            if (var->kind == 5)
                ;
            else if (prev->opcode == 0x5c8 && prev->src->sym->field_c == var->field_c)
                ;
            (void)next;
        }
    }
}
