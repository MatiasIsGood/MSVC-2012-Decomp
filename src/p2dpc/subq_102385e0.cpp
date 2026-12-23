// _Builder<const char *, char, regex_traits<char> >::_Begin_assert_group, from <regex>.
// Hand-declared std pieces; operator new is the DLL's import.
#pragma warning(disable: 4483)
extern "C" __declspec(dllimport) void *__cdecl __identifier("??2@YAPAXI@Z")(unsigned);

namespace std {
enum _Node_flags { _Fl_none = 0 };
enum _Node_type { _N_nop = 1, _N_assert = 10, _N_neg_assert = 11 };

class _Node_base {
public:
    _Node_base(_Node_type _Ty, _Node_flags _Fl = _Fl_none)
        : _Kind(_Ty), _Flags(_Fl), _Next(0), _Prev(0) {}
    static __forceinline void *operator new(unsigned size) { return __identifier("??2@YAPAXI@Z")(size); }
    _Node_type _Kind;
    _Node_flags _Flags;
    _Node_base *_Next;
    _Node_base *_Prev;
    virtual ~_Node_base();
};

class _Node_assert : public _Node_base {
public:
    __declspec(noinline) _Node_assert(_Node_type _Ty, _Node_flags _Fl = _Fl_none) throw();
    _Node_base *_Child;
};

__declspec(noinline) _Node_assert::_Node_assert(_Node_type _Ty, _Node_flags _Fl) throw()
    : _Node_base(_Ty, _Fl), _Child(0) {}

// The original link folded the marker node's vftable into _Node_back's, which
// is the surviving name, so the marker is made out of _Node_back.
class _Node_back : public _Node_base {
public:
    _Node_back(_Node_type _Ty) : _Node_base(_Ty) {}
    virtual ~_Node_back();
};

template<class _Elem> class regex_traits;

template<class _FwdIt, class _Elem, class _RxTraits> class _Builder {
public:
    _Node_base *_Begin_assert_group(bool);
private:
    _Node_base *_Link_node(_Node_base *);
    _Node_base *_Root;
    _Node_base *_Current;
};
}

// @ 0x102385e0 open 95% schedule: the _Node_back vptr store is ordered after the field stores (original: first)
template<> std::_Node_base *std::_Builder<const char *, char, std::regex_traits<char> >::_Begin_assert_group(bool _Neg)
{
    _Node_assert *_Node1 = new _Node_assert(_Neg ? _N_neg_assert : _N_assert,
        _Node_flags(_Neg ? _N_neg_assert : _N_assert));
    _Node_back *_Node2 = new _Node_back(_N_nop);
    _Link_node(_Node1);
    _Node1->_Child = _Node2;
    _Node2->_Prev = _Node1;
    _Current = _Node2;
    return _Node1;
}
