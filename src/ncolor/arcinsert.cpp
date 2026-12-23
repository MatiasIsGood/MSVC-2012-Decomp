// Choose the block in which to insert a load for an existing control-flow arc.
class Tuple;
struct tagFUNC;
struct tagSYM;
struct tagBLOCK;
struct tagARC {
    tagARC *nextOut;
    tagARC *nextIn;
    tagBLOCK *source;
    tagBLOCK *target;
};

struct tagBLOCK {
    char pad_0[8];
    tagARC *pred;
    tagARC *succ;
    char pad_10[0xa8];
    int number;
};

struct tagNCOLLOAD {
    char pad_0[0xc];
    unsigned from;
    unsigned to;
};

extern __declspec(thread) tagBLOCK **tls_f64c;
Tuple *NColGetBlockLoadPosition(tagBLOCK *);
unsigned char NColMdRequiresSingleSuccAirlock(tagSYM *, tagBLOCK *);
tagBLOCK *FgInsertAirlockBlock(tagFUNC *, tagARC *, tagBLOCK *, tagBLOCK *);
Tuple *NColGetBlockLoadPositionStart(tagBLOCK *);
