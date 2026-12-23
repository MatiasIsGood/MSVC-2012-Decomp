// Whether inlining this function would grow the code too much.
struct tagFUNC;
struct tagSYM { char field_0[0x18]; int field_18; };
class Tuple {
public:
    char field_0[4];
    Tuple *next;            // 0x04
    char field_8[4];
    unsigned char kind;     // 0x0c
    char field_d[0x17];
    tagSYM *sym;            // 0x24
    char field_28[8];
    Tuple *src;             // 0x30
};
extern int InliningVolume;
extern __declspec(thread) char tls_0[];
extern int tls_index;
struct TLSState {
    char field_0[0xdd08];
    int field_dd08;         // 0xdd08
};

// @ 0x101980b0 open 11% partial: only the head is reconstructed (count of t->kind-mask-6 source operands whose sym field_18 is set, (count + 2) * InliningVolume, the TLS 0xdd08 guard); the rest of the 702-byte body is not
int __fastcall InlineeIsTooBig(tagFUNC *func, Tuple *a, Tuple *b)
{
    int count = 0;
    Tuple *p = a->src;
    for (Tuple *t = p->next; t; t = t->next) {
        if (((1 << t->kind) & 6) != 0 && t->sym->field_18 != 0)
            count++;
    }
    int volume = (count + 2) * InliningVolume;
    if (((TLSState *)tls_0)->field_dd08)
        return volume > 0;
    return volume;
}
