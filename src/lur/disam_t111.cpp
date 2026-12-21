// Disassembler's expression parser in the loop unroller (lur.obj).
#include <stddef.h>

struct Tuple;
struct tagSYM { char pad_0[0x18]; Tuple *field_18; };

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;                 // 8
    unsigned char kind;         // 0xc
    char pad_d[0x17];
    tagSYM *field_24;           // 0x24
    char pad_28[8];
    Tuple *src;                 // 0x30
};

int __fastcall DisamParseExpr(Tuple *t);
int __fastcall DisamParseMultiply(Tuple *t);
int __fastcall DisamParseTerminal(Tuple *t);

extern __declspec(thread) int tls_f5a8;

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
static __forceinline int ParseSrc(Tuple *s)
{
    unsigned bit = 1u << s->kind;
    if (bit & 6) {
        tagSYM *sym = s->field_24;
        if (sym->field_18) {
            _ReadWriteBarrier(); // Reload the definition for the recursive call.
            return DisamParseExpr(sym->field_18);
        }
    }
    return DisamParseTerminal(s);
}

// @ 0x101b18f0 open 92% regalloc: t in edi and layout 0,1,2,3,4,33,34,5/6 through 32 recover the hot switch; the cold shift seed stays in ebx and the byte test excludes esi
int __fastcall DisamParseExpr(Tuple *t)
{
    switch (t->opcode) {
    case 0x516:
        tls_f5a8 = ~tls_f5a8;
        if (!ParseSrc(t->src))
            return 0;
        tls_f5a8 = ~tls_f5a8;
        return 0;
    case 0x52c:
        if (!ParseSrc(t->src))
            return 0;
        if (!ParseSrc(t->src->next))
            return 0;
        return 1;
    case 0x52d:
        if (!ParseSrc(t->src))
            return 0;
        tls_f5a8 = ~tls_f5a8;
        if (!ParseSrc(t->src->next)) {
            tls_f5a8 = ~tls_f5a8;
            return 0;
        }
        return 1;
    case 0x52e:
        if (DisamParseMultiply(t))
            return 1;
        break;
    }
    return 0;
}
