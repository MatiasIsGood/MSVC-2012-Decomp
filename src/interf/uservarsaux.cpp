// Follow definitions to user variables, collecting the union of reaching
// definitions even if another operand has already made the count unknown.
struct tagBV;
struct tagSYM;
class Tuple {
public:
    char pad_0[4];
    Tuple *next;
    int opcode;
    unsigned char kind;
    char pad_d[0xf];
    unsigned char flags;
    char pad_1d[7];
    tagSYM *sym;
    char pad_28[8];
    Tuple *src;
    char pad_34[0x14];
    unsigned short intrinsic;
};
struct tagSYM {
    char pad_0[9];
    unsigned char flags;
    char pad_a;
    unsigned char flags_b;
    char pad_c[0xc];
    Tuple *def;
};
extern __declspec(thread) int tls_123f4;
int __fastcall MscCorManagedMemAccessIntrin(unsigned short);
tagBV *__fastcall SymReachingDefs(tagSYM *, tagBV *);
void __fastcall SbvOr(tagBV *, tagBV *);
void __fastcall SbvFree(tagBV *);

// @ 0x100d1a70 open 92% regalloc: the saved defs pointer reloads at the loop latch and after the managed-intrinsic test
int __fastcall GetUserVarsAux(tagSYM *sym, tagBV *defs, tagSYM **last, tagBV **result, int *flagged)
{
    Tuple *def = sym->def;
    int count = 0;
    if (def->opcode == 0x53d)
        return 0;
    if (def->kind == 14 || (def->kind == 18 &&
            (!tls_123f4 || !MscCorManagedMemAccessIntrin(def->intrinsic))))
        return -1;
    for (Tuple *t = def->src; t; t = t->next) {
        switch (t->kind) {
        case 1:
        case 2:
            if (t->flags & 0x80)
                break;
            if (((1u << t->kind) & 6) && t->sym->def) {
                int n = GetUserVarsAux(t->sym, defs, last, result, flagged);
                if (n == -1)
                    count = -1;
                else if (count != -1)
                    count += n;
            } else if (t->sym->flags & 8) {
                tagBV *v = SymReachingDefs(t->sym, defs);
                if (*result) {
                    SbvOr(*result, v);
                    SbvFree(v);
                } else {
                    *result = v;
                }
                if (count != -1)
                    ++count;
                tagSYM *var = t->sym;
                *last = var;
                if (var->flags_b & 0x20)
                    ++*flagged;
            } else {
                count = -1;
            }
            break;
        case 6:
            count = -1;
            break;
        }
    }
    return count;
}
