// @ 0x101445f0 open 61% other: case values and bodies guessed from the decision tree and shared cold blocks; the profile build keeps only 561 bytes hot and I could not reconstruct the cold arms.
// LoMdAddMissingDsts: adds the destinations an instruction is missing from the
// machine-description register sets, by opcode.

struct tagSYM;
struct TupleType {
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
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
};

extern __declspec(thread) int tls_dcf4;
extern __declspec(thread) int tls_116ac;
extern __declspec(thread) int tls_116b0;
extern __declspec(thread) char *tls_113f4;      // the physical register table
extern int FWvmSafe;

tagSYM *RegGetSubReg(tagSYM *, int, int);
void LoMdHasDstInPos(int pos, Tuple *t, tagSYM *regset);
void LoAddCallXMMXHRegs(Tuple *t);
void LoUseYMMXHRegsInCall(Tuple *t);

void __fastcall LoMdAddMissingDsts(Tuple *t)
{
    switch (t->opcode) {
    case 0x18:
        if (tls_dcf4) {
            if (FWvmSafe)
                return;
            if (!tls_116ac && !tls_116b0)
                return;
        } else if (!tls_116ac)
            return;
        LoUseYMMXHRegsInCall(t);
        return;
    case 0xf3:
    case 0xf4:
    case 0x76:
        LoAddCallXMMXHRegs(t);
        return;
    case 0x54:
    case 0x121:
        LoMdHasDstInPos(1, t, (tagSYM *)(tls_113f4 + 0x320));
        LoMdHasDstInPos(2, t, (tagSYM *)(tls_113f4 + 0xc8));
        break;
    case 0x163:
        LoMdHasDstInPos(2, t, RegGetSubReg((tagSYM *)(tls_113f4 + 0x12c),
                                          (t->type.bits & 0xfff) << 3, 0));
        break;
    case 0x59:
        LoMdHasDstInPos(1, t, (tagSYM *)(tls_113f4 + 0x6a4));
        LoMdHasDstInPos(2, t, (tagSYM *)(tls_113f4 + 0x7d0));
        LoMdHasDstInPos(3, t, (tagSYM *)(tls_113f4 + 0x708));
        LoMdHasDstInPos(4, t, (tagSYM *)(tls_113f4 + 0x76c));
        break;
    case 0x128:
        LoMdHasDstInPos(1, t, (tagSYM *)(tls_113f4 + 0x6a4));
        LoMdHasDstInPos(2, t, (tagSYM *)(tls_113f4 + 0x76c));
        LoMdHasDstInPos(3, t, (tagSYM *)(tls_113f4 + 0x708));
        break;
    case 0xa1:
        LoMdHasDstInPos(1, t, (tagSYM *)(tls_113f4 + 0x6a4));
        LoMdHasDstInPos(2, t, (tagSYM *)(tls_113f4 + 0x76c));
        break;
    case 0x153:
        LoMdHasDstInPos(1, t, (tagSYM *)(tls_113f4 + 0x64));
        LoMdHasDstInPos(2, t, (tagSYM *)(tls_113f4 + 0x12c));
        break;
    case 0x4f:
        LoMdHasDstInPos(1, t, (tagSYM *)(tls_113f4 + 0x1964));
        break;
    case 0x20c:
        LoMdHasDstInPos(1, t, (tagSYM *)(tls_113f4 + 0x320));
        LoMdHasDstInPos(2, t, (tagSYM *)(tls_113f4 + 0x2bc));
        LoMdHasDstInPos(3, t, (tagSYM *)(tls_113f4 + 0xc8));
        break;
    case 0x206:
    case 0x208:
    case 0x209:
    case 0x20a:
    case 0x20b:
    case 0x20d:
    case 0x20e:
    case 0x20f:
        LoMdHasDstInPos(1, t, (tagSYM *)(tls_113f4 + 0x320));
        LoMdHasDstInPos(2, t, (tagSYM *)(tls_113f4 + 0x2bc));
        break;
    case 0x207:
        LoMdHasDstInPos(1, t, (tagSYM *)(tls_113f4 + 0x6a4));
        LoMdHasDstInPos(2, t, (tagSYM *)(tls_113f4 + 0x76c));
        break;
    case 0x2cb:
        LoMdHasDstInPos(1, t, (tagSYM *)(tls_113f4 + 0x320));
        break;
    default:
        break;
    }
}
