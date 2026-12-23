// globlopt.obj: LoptFindNextIV - find the next induction variable of a loop for a tuple.
struct _induct {
    char field_0[4];
    _induct *field_4;    // 0x04 next
    char field_8[0x30];
};
struct tagLOOP {
    char field_0[0x3c];
    _induct *field_3c;   // 0x3c
};
struct tagSYM {
    char field_0[0x100];
};
class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(unsigned b) : bits(b) {}
};
class Tuple {
public:
    char field_0[0xc];
    unsigned char kind;  // 0x0c
    char field_d[3];
    TupleType type;      // 0x10
    char field_14[0x14];
    int field_28;        // 0x28
    int field_2c;        // 0x2c
    Tuple *field_30;     // 0x30
};

int __fastcall LoptIsDependentInduc(tagLOOP *, _induct *);
int __fastcall LoptTranslateOpcode(int);
Tuple *__fastcall LoptTupConstK(Tuple *, tagLOOP *);
int __fastcall LoptDerivationDepth(_induct *, int);
int __fastcall LoptRegionConstRequiresReg(Tuple *);
int __fastcall LoptBoundOk(unsigned, Tuple *, Tuple *, Tuple *);
Tuple *__fastcall LoptCalcRegionConstantValue(Tuple *, tagLOOP *);
Tuple *__fastcall Copy(Tuple *, int);
Tuple *__fastcall LoptCalcBinary(Tuple *, Tuple *, unsigned);
_induct *__fastcall LoptGetInduc(tagLOOP *, int, Tuple *);
Tuple *__fastcall MakeSym(unsigned, TupleType);
Tuple *__fastcall LoptGetIVInitialValue(_induct *, tagLOOP *);
void __fastcall Free(Tuple *);
int __fastcall LoptIsRegionConstant(_induct *);

// @ 0x1015b470 open 23% partial: only the entry and the induction-variable scan skeleton are reconstructed (LoptIsDependentInduc, LoptTranslateOpcode, LoptTupConstK, LoptDerivationDepth, the depth compare against the best so far, LoptRegionConstRequiresReg and the 0x52e/0x52c BoundOk checks); the 0x28-byte local frame, the MakeSym/Free/LoptGetIVInitialValue path and all block conditions are not
_induct *__fastcall LoptFindNextIV(tagLOOP *loop, _induct *iv, tagSYM *sym, Tuple **tup,
                                   TupleType type, int a, int b)
{
    int best = -1;
    _induct *found = 0;
    Tuple *node = (Tuple *)sym;
    for (_induct *in = loop->field_3c; in; in = in->field_4) {
        _induct *cand = in;
        if (!LoptIsDependentInduc(loop, cand))
            continue;
        int code = LoptTranslateOpcode(*(int *)(*(int *)(cand + 0x1c) + 4));
        Tuple *k = LoptTupConstK(node, loop);
        int depth = LoptDerivationDepth(cand, 1);
        if (depth <= best)
            continue;
        if (LoptRegionConstRequiresReg(node))
            continue;
        if (code == 0x52e && LoptBoundOk(0, node, k, 0)) {
            best = depth;
            found = cand;
        } else if (code == 0x52c) {
            best = depth;
            found = cand;
        }
    }
    return found;
}


