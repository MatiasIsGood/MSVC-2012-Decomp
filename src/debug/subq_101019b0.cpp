// build: ltcg
// @ 0x101019b0 open 91% regalloc: zero path returns via eax instead of sharing the ecx epilogue
// std::char_traits<char>::length from debug.obj (strlen inlined into the header body).
namespace std {
template<class T> struct char_traits;

template<>
struct char_traits<char> {
    typedef char char_type;
    static unsigned int __cdecl length(const char_type *s);
};

unsigned int char_traits<char>::length(const char_type *s)
{
    const char *q = s + 1;
    if (s[0] == 0)
        return 0;
    while (*s++)
        ;
    return (unsigned int)(s - q);
}
} // namespace std
