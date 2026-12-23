// @ 0x1022a3d0 exact
// build: ltcg
// std::_Node_class<char, std::regex_traits<char> >::~_Node_class from p2dpc.obj.
#include <regex>

#pragma warning(disable: 4483)

namespace std {

// the import slot of operator delete; the original calls it indirectly
extern "C" void (__cdecl *__identifier("_imp_??3@YAXPAX@Z"))(void *);

template<>
class _Node_class<char, regex_traits<char> > : public _Node_base
{
public:
    _Sequence<char> *_Coll;
    _Bitmap *_Small;
    _Buf<char> *_Large;
    _Buf<char> *_Ranges;
    regex_traits<char>::char_class_type _Classes;
    _Sequence<char> *_Equiv;

    virtual ~_Node_class() _NOEXCEPT;

    __declspec(noinline) void _Tidy(_Sequence<char> *_Head);
};

// same body as the header's; noinline keeps it a call and ltcg sees that this is dead
void _Node_class<char, regex_traits<char> >::_Tidy(_Sequence<char> *_Head)
{
    while (_Head)
    {
        _Sequence<char> *_Temp = _Head;
        _Head = _Head->_Next;
        delete _Temp;
    }
}

_Node_class<char, regex_traits<char> >::~_Node_class() _NOEXCEPT
{
    _Tidy(_Coll);
    __identifier("_imp_??3@YAXPAX@Z")(_Small);
    delete _Large;
    delete _Ranges;
    _Tidy(_Equiv);
}

}
