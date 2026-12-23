// Adds copies of the value ranges in a list to a parameter's own list, leaving out those it already has.
struct s_realt;
struct tagWPACONSTINFO {
    unsigned char kind;
    union {
        __int64 integer;
        s_realt *real;
        unsigned key;
    };
};
struct tagWPARANGEDESC {
    tagWPARANGEDESC *next;
    int field_4;
    tagWPACONSTINFO low, high;
    unsigned char condition;
};
struct tagWPARANGEPARAMINFO {
    unsigned char param;
    tagWPARANGEDESC *range;
};
extern const unsigned char TupCCInverse[];
unsigned char WpaEqualConditionConst(tagWPARANGEDESC *range, tagWPACONSTINFO low, tagWPACONSTINFO high, unsigned char condition);
char *getmem(unsigned pool, unsigned size);
static __forceinline unsigned char Inverse(unsigned char condition) { return TupCCInverse[condition]; }
static __forceinline bool HasRange(tagWPARANGEDESC *list, tagWPARANGEDESC *range)
{
    tagWPARANGEDESC *at = list;
    if (at) {
        const tagWPACONSTINFO *high = &range->high;
        const tagWPACONSTINFO *low = &range->low;
        unsigned char condition = range->condition;
        do {
            if (WpaEqualConditionConst(list, *low, *high, condition) ||
                WpaEqualConditionConst(list, *low, *high, Inverse(condition)))
                return true;
            at = at->next;
        } while (at);
    }
    return false;
}

// @ 0x1019ce90 forced 0,9,10,1,2,3,4,5,6,8,7; order 5 3 < 1
void WpaBUCopyRanges(unsigned char param, tagWPARANGEPARAMINFO *params, tagWPARANGEDESC *range)
{
    tagWPARANGEDESC *list = params[param].range;
    for (;; range = range->next) {
        if (!range)
            break;
        if (!HasRange(list, range)) {
            tagWPARANGEDESC *copy = (tagWPARANGEDESC *)getmem(0x12, sizeof(tagWPARANGEDESC));
            *copy = *range;
            copy->next = list;
            list = copy;
        }
    }
    params[param].range = list;
}
