// build: ltcg
// @ 0x101c0900 open 60% regalloc: original keeps the running pointer in ecx and materializes the 16-bit load (mov ax,[ecx]; cmp ax,dx); ours folds the compare into memory (cmp [eax],dx)

// std::char_traits<unsigned short>::length, hand-declared (as in
// src/context/char_traits.cpp) so the loop body is emitted under the exact
// mangled name.
namespace std {
template <class _Elem>
struct char_traits;

template <>
struct char_traits<unsigned short> {
    typedef unsigned short _Elem;
    static unsigned int __cdecl length(const _Elem *_First);
};
}

unsigned int __cdecl std::char_traits<unsigned short>::length(const unsigned short *_First) {
    const unsigned short *_End = _First;
    while (*_End != 0)
        ++_End;
    return (unsigned int)(_End - _First);
}
