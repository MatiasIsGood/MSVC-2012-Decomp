#include "tuple.h"

class DPCCodeEmitter {
public:
    class TextBuffer {
    public:
        template <class T> void __thiscall Append(T v);
        void __cdecl Format(const char *fmt, ...);
    };
    char pad[0x18];
    TextBuffer buf;                             // 0x18
protected:
    void __thiscall GenVarUse(Tuple *, int, int, int);
    void __thiscall GenIntrinArgs(Tuple *, int);
};

// The argument list of an intrinsic: its sources, separated, without the memory sets; one of type 0x5008 is printed by
// its position.
// @ 0x10230c40 exact
void __thiscall DPCCodeEmitter::GenIntrinArgs(Tuple *t, int arg)
{
    buf.Append<char *>("(");
    int count = 0;
    for (Tuple *src = t->src; src; src = src->next) {
        if (count)
            buf.Append<char *>(",");
        if (src->kind == KIND_PAS)
            continue;
        if (((1 << src->kind) & 6) && src->type.bits == 0x5008)
            buf.Format("src%d", count);
        else
            GenVarUse(src, 1, 0, 0);
        ++count;
    }
    buf.Append<char *>(")");
}
