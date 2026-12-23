// @ 0x101e0e30 exact
// std::_Uhash_compare for the ReachingName must-ownership map's key type.
// The original inlines std::equal_to but keeps std::operator== on the pair as a call,
// so the pieces are declared here with that split spelled out.
namespace std {

template <class T1, class T2> struct pair {
    T1 first;
    T2 second;
    pair(const T1 &a, const T2 &b) : first(a), second(b) {}
};

template <class T1, class T2>
__declspec(noinline) bool operator==(const pair<T1, T2> &l, const pair<T1, T2> &r)
{
    return l.first == r.first && l.second == r.second;
}

template <class T> struct equal_to {
    bool operator()(const T &l, const T &r) const { return l == r; }
};

template <class K, class H, class E> class _Uhash_compare : public H, public E {
public:
    bool operator()(const K &l, const K &r) const { return !E::operator()(l, r); }
};

} // namespace std

namespace ReachingName {

class ReachingNameAnalyzer {
public:
    class SymRegPairHash {
    public:
        unsigned int operator()(const std::pair<unsigned long, unsigned long> &p) const
        {
            return p.first + (p.second << 16);
        }
    };
};

} // namespace ReachingName

typedef std::pair<unsigned long, unsigned long> SymRegPair;

template class std::_Uhash_compare<SymRegPair,
    ReachingName::ReachingNameAnalyzer::SymRegPairHash, std::equal_to<SymRegPair> >;
