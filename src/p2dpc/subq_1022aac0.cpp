// @ 0x1022aac0 exact
// std::_Node_class<char, std::regex_traits<char>> vector deleting destructor
// (??_E, ICF-folded with the scalar deleting destructor ??_G): destroys the
// object, deletes it when bit 0 of the flags argument is set, returns the
// pointer. The class is declared here with its real mangled names; its
// class-specific operator delete forwards to the CRT's imported operator
// delete so the deleting dtor calls the IAT slot.
#pragma warning(disable: 4483)
extern "C" __declspec(dllimport) void __cdecl __identifier("??3@YAXPAX@Z")(void *);

namespace std {

template<class _Elem>
class regex_traits;

template<class _Elem, class _RxTraits>
class _Node_class
{
public:
    virtual ~_Node_class();

    __forceinline static void __cdecl operator delete(void *_Ptr)
    {
        __identifier("??3@YAXPAX@Z")(_Ptr);
    }
};

}

__declspec(noinline) std::_Node_class<char, std::regex_traits<char> >::~_Node_class()
{
}

void subq_1022aac0_probe(std::_Node_class<char, std::regex_traits<char> > *_Ptr)
{
    delete _Ptr;
}
