// Whether "cond ? a : b" built from this compare would need no jumps.
class Tuple;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &o) : bits(o.bits) {}
    static bool __fastcall EquivType(const TupleType &a, const TupleType &b);
};
extern TupleType g_103e8184, g_103e8188, g_103e818c;
extern unsigned char TupCCInverse[];
struct tagSYM;
class Tuple {
public:
    char field_0[4];
    Tuple *next;            // 0x04
    int opcode;             // 0x08
    unsigned char kind;     // 0x0c
    char field_d[0x23];
    Tuple *src;             // 0x30
    Tuple *dst;             // 0x34
    static Tuple *__fastcall Copy(Tuple *t, int pool);
    static int __fastcall CmpLeafs(Tuple *a, Tuple *b);
    static void __fastcall Free(Tuple *t);
};
struct tagSYM { char pad[0x24]; };
int __fastcall QuesNoJumpsNeeded(Tuple *);
Tuple *__fastcall MakeTmpQuestion(unsigned opcode, TupleType type, Tuple *a, Tuple *b, Tuple *c, unsigned char cc, int d, int e);
int __fastcall MscQuestionToIntrinsic(Tuple *, int);
void __fastcall SymFree(tagSYM *);

// @ 0x100ce380 open 56% partial: only the head of the 2012 body is reconstructed (class tests, EquivType guards, CmpLeafs check, the MakeTmpQuestion/Copy/QuesNoJumpsNeeded tail); the zero-constant compare handling and the cold class 0xc/0xd/0xe paths are not
int __fastcall MscIsQuestionable(TupleType type, Tuple *a, Tuple *b, Tuple *c, unsigned char cc, int flag, bool noJumps)
{
    unsigned cls = type.bits >> 12 & 0x1f;
    Tuple *p;
    Tuple *q1, *q2, *q3, *qt;
    int r;

    if (cls == 6 || cls == 7 || cls == 0xf ||
        TupleType::EquivType(type, g_103e8184) ||
        TupleType::EquivType(type, g_103e8188) ||
        TupleType::EquivType(type, g_103e818c))
        return 0;
    if ((cls == 0xc || cls == 0xd || cls == 0xe) && (type.bits & 0xfff) <= 0x10)
        return 0;
    if (flag != 0 && Tuple::CmpLeafs(b, a) == 0)
        return 1;
    if (a->opcode == 0x53d) {
        p = a->src;
        if (((1 << p->kind) & 0x180) == 0 || ((1 << p->next->kind) & 0x180) == 0) {
            if (flag != 0 && (cc == 1 || cc == 2)) {
                if (Tuple::CmpLeafs(c, b) == 0)
                    return 1;
            }
            q1 = Tuple::Copy(a, 0);
            q2 = Tuple::Copy(b, 0);
            q3 = Tuple::Copy(a->dst, 0);
            qt = MakeTmpQuestion(0x550, type, q1, q2, q3, cc, 0, 0);
            r = QuesNoJumpsNeeded(qt);
            SymFree((tagSYM *)qt->dst->field_0);
            Tuple::Free(qt);
            return r;
        }
    }
    return 0;
}
