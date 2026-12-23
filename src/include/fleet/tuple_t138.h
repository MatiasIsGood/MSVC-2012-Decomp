// src/include/tuple.h as fleet session t138 wrote it; its files build with this one
// The instruction list. Offsets are read off the code of 17.00.61030; say in the pull request which function shows a new one.
#pragma once

struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagFUNC;
struct tagPROBEINFO;
struct tagREGION;

// Tuple::kind
enum {
    KIND_REG = 1,          // a register operand
    KIND_PAS = 0x0b,       // the set of memory locations a call or store may touch
    KIND_BLOCK = 0x19,     // start of a basic block
    KIND_LABEL = 0x1a,
};

// Tuple::flags
enum { TUPLE_IS_INSTR = 1 };

enum TyBaseType { TY_UNKNOWN = 0 };
enum TyFEAlign { TY_ALIGN_DEFAULT = 0 };

class TupleType {
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);

public:
    unsigned bits;                                  // bits 12..16: the base type
    static bool EquivType(const TupleType &a, const TupleType &b);
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    unsigned short Size() const { return (unsigned short)bits & 0xfff; }
    TupleType() : bits(0) {}
    TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    union { Tuple *prev; Tuple *ud_link; };
    union { tagBLOCK *block; unsigned scale; };     // an address leaf keeps its scale in the low bits
    unsigned short line;
    unsigned short field_22;
    union { int field_24; tagSYM *sym; };
    union { int field_28; tagSYM *reg; };
    int field_2c;
    Tuple *src;
    Tuple *dst;
    // 0x38..0x57: what the code of several objects reads there (globopt, vect, pogoopt). Where two pull requests
    // disagreed, the type here is the one every user compiles with.
    int field_38;
    union { int field_3c; Tuple *condSetterList; };  // also a vectoriser record or label number
    int field_40;
    int field_44;
    union { unsigned short field_48; unsigned short intrinNum; };
    unsigned short field_4a;
    int field_4c;
    int field_50;
    int field_54;

    Tuple *get_src();
    Tuple *get_dst();
    Tuple *get_ud_link();
    Tuple *get_condSetterList();
    tagSYM *get_sym();
    tagSYM *get_reg();
    unsigned long get_opcode();
    unsigned char get_kind();
    unsigned short get_intrinNum();
    TupleType &get_tupleType();
    unsigned short get_tupleTypeSize();
    void set_ssa_DefNo(unsigned value);

    static Tuple *FindNextBB(Tuple *t, unsigned char kind);
    static Tuple *FindLeafPrev(Tuple *list, Tuple *leaf);
    static Tuple *FindPrevLabelOrInstr(Tuple *t);
    static Tuple *FindPrevLabelOrInstrBB(Tuple *t);
    static Tuple *FindNextInstrSegment(Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *InsertSrc2(Tuple *instr, Tuple *leaf);
    static void ClearLinenumbers(Tuple *first, Tuple *end);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *UnlinkDst(Tuple *t, Tuple *dst);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *c);
    static void InsertAfter(Tuple *where, Tuple *t);
    static void Free(Tuple *t);
    static Tuple *FindNextInstrBB(Tuple *t);
    static Tuple *MakeLabel(tagSYMBOL *sym);
    static tagBLOCK *FindBlock(Tuple *t);
    static void SetInstrBlock(tagFUNC *func);
    static void SetInstrBlockInRange(Tuple *first, Tuple *last);
    static Tuple *MakeBranch(unsigned long opcode, unsigned char cond, Tuple *a, Tuple *b, Tuple *c,
                             void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
    static tagSYMBOL *GetCallFeSym(Tuple *t);
    static Tuple *MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *t,
                               void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
    static Tuple *MakeUnaryNoDst(unsigned long opcode, TupleType type, Tuple *t,
                                 void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
    static Tuple *MakeExcept(unsigned long code, TupleType type);
    static Tuple *Copy(Tuple *t, int pool);
    static Tuple *AppendSrc(Tuple *t, Tuple *a, Tuple *b);
    static Tuple *AppendSrc(Tuple *t, Tuple *a);
    void set_isGcPtrRef(unsigned char v);
    static Tuple *InsertSrc1(Tuple *instr, Tuple *leaf);
    static int IsBeforeTup(Tuple *a, Tuple *b);
    static Tuple *FindAnAdjacentLabel(Tuple *t);
    static Tuple *FindPrevBB(Tuple *t, unsigned char kind);
    static Tuple *FindNext(Tuple *t, unsigned char kind);
    static Tuple *FindPrev(Tuple *t, unsigned char kind);
    static Tuple *FindNextOpcodeBB(Tuple *t, unsigned long opcode);
    static Tuple *FindPrevOpcodeBB(Tuple *t, unsigned long opcode);
    static Tuple *GetListHead(Tuple *t);
    static Tuple *GetListTail(Tuple *t);
    static Tuple *ReverseList(Tuple *list);
    static void Unlink(Tuple *t);
    static void InsertListAfter(Tuple *where, Tuple *list);
    static void SwapSrcs(Tuple *t);
    static int IsCmov(Tuple *t);
    static unsigned char IsOpcodeAssertion(unsigned long opcode);
    static unsigned char QuerySideEffect(Tuple *t);
    static unsigned char QuerySideEffectHelper(Tuple *t, unsigned char);
    static Tuple *FindDef(Tuple *t, Tuple *leaf, Tuple **out);
    static Tuple *FindDefSym(Tuple *t, tagSYM *sym, Tuple **out);
    static int GetParameterNumber(Tuple *t, Tuple *param);
    static int GetParameterNumberFromSym(Tuple *t, tagSYM *sym);
    static Tuple *FindPrevPragmaEBB(Tuple *t);
    static Tuple *MakeProbeWithInfo(tagPROBEINFO *info);
    static unsigned char SkipPas(Tuple **p);

    // More of Tuple's own helpers, used by pogoopt.obj. Declarations only; no change to the layout above.
    static Tuple *FindPrevInstrBB(Tuple *t);
    static Tuple *FindNextLabelOrInstr(Tuple *t);
    static Tuple *FindNextOpcodeBB(Tuple *t, unsigned, unsigned);
    static Tuple *FindNextInstr(Tuple *t);
    static Tuple *FindPrevInstr(Tuple *t);
    static void MoveAfter(Tuple *where, Tuple *t);
    static void MoveBefore(Tuple *where, Tuple *t);
    static void InvertCBranch(Tuple *t);
    static void ReplaceBranchTarget(Tuple *t, Tuple *dest, int);
    static int HasBranchLabel(Tuple *t);
    static int HasFallThrough(Tuple *t);
    static int CmpLeafs(Tuple *a, Tuple *b);
    static int ListUsesReg(Tuple *t, struct tagSYM *);

    // The makers of register and symbol operands, and the setter of a tuple's region: what ncolormd.obj calls to
    // put a physical register into the instruction stream. Declarations only, as above; the public names give the
    // signatures.
    static Tuple *MakeReg(unsigned long reg, TupleType type, tagSYM *a, tagSYM *b);
    static Tuple *MakeSym(unsigned long op, TupleType type, tagSYM *sym);
    void set_region(tagREGION *region);

    // What interf.obj calls to give a tuple the symbol sets of a PAS. Declarations only, as above.
    static Tuple *AppendSrcSymSet(Tuple *t, unsigned pas);
    static Tuple *AppendDstSymSet(Tuple *t, unsigned pas);

    // The address of a symbol's data as an operand (interf.obj's CreateRestrictUserVarDef). Declaration only.
    static Tuple *MakeDataAddr(unsigned long op, tagSYM *sym);

    // More helpers, used by finlower.obj. Declarations only; no change to the layout above.
    static Tuple *FindSrcRegInterf(Tuple *t, tagSYM *sym);
    static Tuple *FindDstRegInterf(Tuple *t, tagSYM *sym);
    static Tuple *FindNextOpcode(Tuple *t, unsigned long opcode);
    static Tuple *FindUseSym(Tuple *t, tagSYM *sym, Tuple **out);
    static void Remove(Tuple *t, int flag);
    static void RemoveSrc(Tuple *t, Tuple *src);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *a, Tuple *b);
    static Tuple *ReplaceAndUnlinkSrc(Tuple *t, Tuple *a, Tuple *b);
    static Tuple *PrependSrc(Tuple *t, Tuple *a);
    static Tuple *MakePhysReg(unsigned long reg, TupleType type);

    static void Init(Tuple *t, int ty);
    static void SzoRetypeLeaf(Tuple *t, TupleType ty);
    static Tuple *MakeUnary(int opcode, Tuple *src, void *where, void *before);
    static Tuple *UnlinkSrc(Tuple *t, Tuple *src, int a, int b);
    static Tuple *MakeBranch(int opcode, int target, char flag);
    static Tuple *ReplaceDst(Tuple *t, Tuple *src);
};
