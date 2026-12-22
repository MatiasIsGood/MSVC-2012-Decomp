// build: ltcg
// std::char_traits<unsigned short> members from context.obj.
namespace std {
template<class T> struct char_traits;

template<>
struct char_traits<unsigned short> {
    typedef unsigned short char_type;
    static bool __cdecl eq(const char_type &a, const char_type &b);
    static char_type __cdecl not_eof(const char_type &c);
};

// @ 0x101bd320 exact
bool char_traits<unsigned short>::eq(const char_type &a, const char_type &b)
{
    return a == b;
}

// @ 0x101bd7e0 exact
char_traits<unsigned short>::char_type char_traits<unsigned short>::not_eof(const char_type &c)
{
    return c == (char_type)-1 ? 0 : c;
}
} // namespace std
