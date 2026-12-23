// build: ltcg /EHs-c-
// Library template member from p2dpc.obj: std::vector<bool> fill ctor.
// The original is an LTCG constant-argument clone: the count was folded to 0,
// so the _Vb_val call gets a dead count/allocator slot and _Trim is called
// with 0. The std pieces are declared by hand so the clone can be written
// explicitly.
namespace std {

template<class _Ty>
class allocator { };

template<class _Alloc>
class _Vb_val {
public:
    __declspec(noinline) _Vb_val(unsigned _Count, const bool& _Val, const _Alloc& _Al = _Alloc());
};

template<class _Ty, class _Alloc = allocator<_Ty> >
class vector;

template<class _Alloc>
class vector<bool, _Alloc> : public _Vb_val<_Alloc> {
public:
    vector(unsigned _Count, const bool& _Val = false);
    __declspec(noinline) void _Trim(unsigned _Size);
};

}

extern volatile int g_sink;
extern void (*volatile g_fp)();

template<class _Alloc>
std::_Vb_val<_Alloc>::_Vb_val(unsigned _Count, const bool& _Val, const _Alloc& _Al) {
    if (_Val)
        g_fp();
}

template<class _Alloc>
void std::vector<bool, _Alloc>::_Trim(unsigned _Size) {
    g_sink = _Size;
}

template<>
std::vector<bool, std::allocator<bool> >::vector(unsigned _Count, const bool& _Val)
    : _Vb_val<std::allocator<bool> >(0, _Val)
{
    _Trim(0);
}

// Second call site with a runtime size, and a member pointer, keep LTCG from
// cloning/customizing _Trim for the constant-0 call above.
void trim_probe(std::vector<bool>& v, unsigned n) {
    v._Trim(n);
}
void (std::vector<bool>::*g_trim_ptr)(unsigned) = &std::vector<bool>::_Trim;

// @ 0x10229de0 exact
bool g_vb_fill_val = true;
bool g_vb_fill_val2 = false;
std::vector<bool>* g_pvb_fill = new std::vector<bool>(0, g_vb_fill_val);
std::vector<bool>* g_pvb_fill2 = new std::vector<bool>(0, g_vb_fill_val2);
