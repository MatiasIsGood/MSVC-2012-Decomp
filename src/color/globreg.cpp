// Updating the global registers affected by a split.
struct tagFUNC;
class Tuple;
enum GLOBREGLASS_ENUM { GRE_CLASS0, GRE_CLASS1, GRE_CLASS2, GRE_CLASS3 };
enum tagMEMPOOL { Temp = 9 };
struct tagBV { void *head; unsigned char pool; };
struct tagSYM {
    char pad[9];
    unsigned char flags;
    char pad_a[0xa];
    tagSYM *field_14;                    // 0x14
    char pad_18[8];
    unsigned long number;                // 0x20
    tagBV *interference;                 // 0x24
    char pad_28[0x18];
    Tuple *field_40;                     // 0x40
};
struct ColorState {
    char pad[0x115d8];
    tagBV *sets[4];                      // TLS offset 0x115e0
};
extern __declspec(thread) ColorState tls_8;

unsigned long SbvNext(tagBV *);
void SbvClrBit(tagBV *, unsigned long);
void SbvSetBit(tagBV *, unsigned long);
void SbvFree(tagBV *);
tagBV *BvAllocPbv(tagMEMPOOL);
tagSYM *ColGetGlobreg(unsigned long);
__declspec(noreturn) int BetterToDefer(tagSYM *);
int CanRecalc(Tuple *);
void TryToRecalc(tagSYM *);
void InsertAdditionalSplits(tagFUNC *, tagBV *, tagBV *);

// @ 0x101bcf60 open 97% regalloc: first cursor in edi and folded TLS adjustment
tagBV *__fastcall UpdateAffectedGlobregs(tagFUNC *func, GLOBREGLASS_ENUM cls, tagSYM *sym,
                                        tagBV *affected, tagBV *extra)
{
    ColorState *state = &tls_8;
    tagBV *table = state->sets[cls];
    tagBV *splits = 0;
    if (affected->head) {
        unsigned long number = sym->field_14->number;
        for (unsigned long bit = SbvNext(affected); bit != -1UL; bit = SbvNext(0)) {
            tagSYM *gr = ColGetGlobreg(bit);
            SbvClrBit(gr->interference, number);
            if (!gr->interference->head) {
                if (!(gr->flags & 4))
                    BetterToDefer(gr);
                if (!splits) {
                    splits = BvAllocPbv(Temp);
                    splits->pool = Temp;
                }
                SbvSetBit(splits, bit);
            }
        }
    }
    SbvFree(affected);
    if (extra) {
        for (unsigned long bit = SbvNext(extra); bit != -1UL; bit = SbvNext(0)) {
            tagSYM *gr = ColGetGlobreg(bit);
            gr->flags |= 2;
            if (!(gr->flags & 4))
                BetterToDefer(gr);
            if (!(gr->flags & 8) && CanRecalc(gr->field_40) && gr->interference->head)
                TryToRecalc(gr);
        }
    }
    if (splits) {
        InsertAdditionalSplits(func, splits, table);
        for (unsigned long bit = SbvNext(splits); bit != -1UL; bit = SbvNext(0)) {
            tagSYM *gr = ColGetGlobreg(bit);
            gr->flags |= 2;
            if (!(gr->flags & 8) && CanRecalc(gr->field_40))
                TryToRecalc(gr);
            if (!extra) {
                extra = BvAllocPbv(Temp);
                extra->pool = Temp;
            }
            SbvSetBit(extra, bit);
        }
        SbvFree(splits);
    }
    if (extra && !extra->head) {
        SbvFree(extra);
        return 0;
    }
    return extra;
}
