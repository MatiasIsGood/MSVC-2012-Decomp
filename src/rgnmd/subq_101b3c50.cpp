// @ 0x101b3c50 open 18% other: only the hot path (field_48 0xd7/0xd9 dispatch, GetRegion kind 4/6 arm, MakeSym/MakeUnary/set_region/SymSetSyDef) is present; 734 of 926 bytes are cold and the region-kind arms were not reconstructed.
// RgnMdGenSehIntrin: builds the machine-description tuples for an SEH
// intrinsic, per the region kind the instruction sits in.

struct Tuple;
struct tagREGION;
struct tagSYM { char field_0[0x18]; Tuple *field_18; };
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
    union { int field_24; tagSYM *sym; };   // 0x24
    int field_28;               // 0x28
    int field_2c;               // 0x2c
    Tuple *src;                 // 0x30
    Tuple *dst;                 // 0x34
    int field_38;               // 0x38
    Tuple *field_3c;            // 0x3c
    Tuple *field_40;            // 0x40
    unsigned short field_44;    // 0x44
    unsigned short field_46;    // 0x46
    unsigned short field_48;    // 0x48
    unsigned IsLeaf() const { return (1u << kind) & 0xffe; }
    void set_region(tagREGION *r);
};

struct tagREGION {
    int field_0;
    int kind;                   // +4
    int field_8;
    int field_c;
    int field_10;
    void *field_14;
    Tuple *field_24;
    Tuple *field_2c;
    Tuple *field_34;
};

extern TupleType g_103fa848, g_103fa840, g_103fa850;
extern char g_100193d8[];
extern __declspec(thread) char *tls_113f4;
extern __declspec(thread) int tls_dccc;
extern __declspec(thread) int tls_1073c;

tagREGION *GetRegion(Tuple *t);
int RgnFindParentKind(tagREGION *r);
int RgnFindContainingKind(tagREGION *r, int kind);
void SymSetSyDef(tagSYM *s, Tuple *d);
tagSYM *SymMakeTmpVar(TupleType);
tagSYM *SymMakeEquiv(tagSYM *, TupleType, int, int);
Tuple *SymMakeUserVar(tagSYM *);
Tuple *MakeSym(unsigned long, TupleType, tagSYM *);
Tuple *MakeUnary(unsigned long, TupleType, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
Tuple *MakeReg(unsigned long, TupleType, tagSYM *);
Tuple *MakeUserVar(tagSYM *);
Tuple *MakeCodeAddr(unsigned long, TupleType, tagSYM *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
Tuple *LoMakeCall(TupleType, Tuple *, int, Tuple *);
Tuple *FindNextInstr(Tuple *t);
Tuple *FindNextInstrBB(Tuple *t);
Tuple *AppendSrc(Tuple *t, Tuple *a);
unsigned long MapOpcode(unsigned long);
void ItfAddPasForTmpVar(tagSYM *);
tagSYM *newname(int, int, int, int, int, int);
void *libentry(char *name, int, void *);
void InsertBefore(Tuple *, Tuple *);

Tuple *__fastcall RgnMdGenSehIntrin(Tuple *t, Tuple **pp)
{
    Tuple *result = 0;
    unsigned op = t->field_48;

    if (op == 0xd9) {
        tagREGION *region = GetRegion(t);
        int kind = region->kind;
        if (kind == 4) {
            region = GetRegion(t);
            kind = RgnFindParentKind(region);
            t->dst = region->field_34;
            (void)kind;
            return result;
        }
        if (kind == 6) {
            tagSYM *s = (tagSYM *)region->field_10;
            Tuple *d = s->field_18;
            result = MakeSym(0x4fc, t->dst->type, (tagSYM *)d);
            result = MakeUnary(0x13b, t->dst->type, result, InsertBefore, t);
            result->set_region((tagREGION *)t->operandFlags);
            if (result->dst->IsLeaf() && result->dst->sym->field_18) {
                result->dst->sym->field_18 = result;
            } else {
                SymSetSyDef(result->dst->sym, result);
            }
            return result;
        }
    } else if (op == 0xd7) {
        tagREGION *region = GetRegion(t);
        RgnFindContainingKind(region, 5);
        return result;
    }
    return result;
}
