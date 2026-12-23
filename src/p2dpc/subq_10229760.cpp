// @ 0x10229760 exact
// std::_Matcher<const char *, char, std::regex_traits<char>, const char *>::_Matcher
// from p2dpc.obj.
// Hand-declared: the original's STL differs from the VC11 headers (it stores 0 in
// _Mflags, compares only _Fl_longest, and keeps the _Tgt_state_t constructor out of line).

namespace std {

namespace regex_constants {
enum syntax_option_type { _Sf_none = 0 };
enum match_flag_type { _Mf_none = 0 };
}

template<class T> class allocator {};

template<class T, class Alloc = allocator<T> > class vector {
public:
    T *_Myfirst;
    T *_Mylast;
    T *_Myend;
    vector() : _Myfirst(0), _Mylast(0), _Myend(0) {}
    void resize(unsigned);
};

template<class E> class regex_traits;

struct _Loop_vals_t {
    int _Loop_idx;
    void *_Loop_iter;
};

enum _Node_flags { _Fl_longest = 8 };
// The mask and the shift both show in the original: the assumption keeps c2 from folding them into one bit test.
static __forceinline bool _Is_longest(int _Flags)
{
    unsigned int _Bit = _Flags & _Fl_longest;
    __assume(_Bit <= _Fl_longest);
    unsigned char _Set = _Bit >> 3;
    return (bool &)_Set;
}

class _Root_node {
public:
    virtual ~_Root_node();
    int _Kind;              // 4
    _Node_flags _Flags : 8; // 8 (the original loads it with movsx)
    _Root_node *_Next;      // 0xc
    _Root_node *_Prev;      // 0x10
    int _Fl;                // 0x14
    unsigned _Loops;        // 0x18
};

template<class BidIt> class _Bt_state_t {
public:
    BidIt _Cur;
    vector<bool> _Grp_valid;
};

template<class BidIt> class _Tgt_state_t : public _Bt_state_t<BidIt> {
public:
    struct _Grp_t {
        BidIt _Begin;
        BidIt _End;
    };

    vector<_Grp_t> _Grps;
    int _Pad;               // guess: the original state object is 0x20 bytes
    _Tgt_state_t();
};

template<class BidIt, class Elem, class RxTraits, class It> class _Matcher {
public:
    _Matcher(It _Pfirst, It _Plast, const RxTraits &_Tr, _Root_node *_Re, int _Nx,
        regex_constants::syntax_option_type _Sf, regex_constants::match_flag_type)
        : _First(_Pfirst), _End(_Plast), _Traits(_Tr), _Rep(_Re),
          _Sflags(_Sf), _Mflags((regex_constants::match_flag_type)0), _Matched(false),
          _Ncap(_Nx), _Longest(_Is_longest(_Re->_Flags))
    {
        _Loop_vals.resize(_Re->_Loops);
    }

    _Tgt_state_t<It> _Tgt_state;                 // 0x00
    _Tgt_state_t<It> _Res;                       // 0x20
    vector<_Loop_vals_t> _Loop_vals;             // 0x40
    It _Begin;                                  // 0x4c
    It _End;                                    // 0x50
    It _First;                                  // 0x54
    _Root_node *_Rep;                           // 0x58
    regex_constants::syntax_option_type _Sflags; // 0x5c
    regex_constants::match_flag_type _Mflags;    // 0x60
    bool _Matched;                              // 0x64
    bool _Cap;                                  // 0x65
    int _Ncap;                                  // 0x68
    bool _Longest;                              // 0x6c
    const RxTraits &_Traits;                     // 0x70
    bool _Full;                                 // 0x74
    long _Max_complexity_count;                  // 0x78
    long _Max_stack_count;                      // 0x7c
};

template class _Matcher<const char *, char, regex_traits<char>, const char *>;

}
