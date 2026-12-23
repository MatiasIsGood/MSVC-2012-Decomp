// @ 0x101bfcd0 exact
// std::error_category deleting destructor from debug.obj.
// The operator delete slot is the c2.dll IAT entry (imp_??3@YAXPAX@Z at 0x103fc9b0).
extern void (__cdecl *g_103fc9b0)(void *);
__forceinline void __cdecl operator delete(void *p) throw() { g_103fc9b0(p); }

namespace std {

class error_category {
public:
    virtual ~error_category() {}
};

} // namespace std

void destroy(std::error_category *p)
{
    delete p;
    delete new std::error_category;
}
