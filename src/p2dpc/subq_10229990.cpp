// @ 0x10229990 exact
// Library template member from p2dpc.obj: std::_Vb_val<allocator<bool>>'s fill
// ctor with allocator. The original is an LTCG constant-argument clone: the
// count was folded to 0 at the only call site, and the (empty) allocator is a
// dead argument of the _Myvec constructor, so c2 passes a spare register.
// build: ltcg
namespace std {

template<class _Ty>
class allocator { };

template<class _Ty, class _Alloc>
class vector {
public:
    __declspec(noinline) vector(unsigned _Count, const _Ty& _Val, const _Alloc& _Al);
    _Ty* _Myfirst;
    _Ty* _Mylast;
    _Ty* _Myend;
};

template<class _Alloc>
class _Vb_val {
public:
    __declspec(noinline) _Vb_val(unsigned _Count, const bool& _Val, const _Alloc& _Al = _Alloc());
    vector<unsigned int, allocator<bool> > _Myvec;
    unsigned _Mysize;
};

}

extern volatile int g_sink;

template<class _Ty, class _Alloc>
std::vector<_Ty, _Alloc>::vector(unsigned _Count, const _Ty& _Val, const _Alloc& _Al) {
    _Myfirst = _Mylast = _Myend = 0;
    g_sink = (int)_Count + (int)_Val;
}

template<class _Alloc>
std::_Vb_val<_Alloc>::_Vb_val(unsigned _Count, const bool& _Val, const _Alloc& _Al)
    : _Myvec(0, _Val ? -1 : 0, _Al), _Mysize(0) {
}

volatile int g_sink;
bool g_vb_arr[2] = { false, true };
volatile int g_vb_idx;
std::allocator<bool> g_vb_alloc;

std::_Vb_val<std::allocator<bool> >* g_pvb_val;
std::vector<unsigned int, std::allocator<bool> >* g_pvu;

void make_vb_val() {
    g_pvb_val = new std::_Vb_val<std::allocator<bool> >(0, g_vb_arr[g_vb_idx], g_vb_alloc);
}

void make_vec(unsigned n, const unsigned& v) {
    g_pvu = new std::vector<unsigned int, std::allocator<bool> >(n, v, g_vb_alloc);
}
