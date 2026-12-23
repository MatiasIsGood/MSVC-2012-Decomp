// @ 0x1022ac10 exact
// std::_Node_assert vector deleting destructor. The class is declared here
// with its real mangled names; its class-specific operator delete forwards to
// the CRT's imported operator delete so the deleting dtor calls the IAT slot.
#pragma warning(disable: 4483)
extern "C" __declspec(dllimport) void __cdecl __identifier("??3@YAXPAX@Z")(void *);

namespace std {
class _Node_assert
{
public:
    virtual ~_Node_assert();

    __forceinline static void __cdecl operator delete(void *_Ptr)
    {
        __identifier("??3@YAXPAX@Z")(_Ptr);
    }
};
}

__declspec(noinline) std::_Node_assert::~_Node_assert()
{
}

void subq_1022ac10_probe(std::_Node_assert *_Ptr)
{
    delete _Ptr;
}
