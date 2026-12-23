// @ 0x101be660 open
// std::make_pair for a symbol and its line ranges from dbg.obj. The std pieces are
// declared here so that the pair constructors and _Tidy stay calls, as in the original.
#include <new>

struct tagSYMBOL;

namespace std {

template <class T> class allocator {
public:
    typedef T value_type;
    typedef T *pointer;
    typedef const T *const_pointer;
    typedef T &reference;
    typedef const T &const_reference;
    typedef unsigned int size_type;
    typedef int difference_type;
    template <class U> struct rebind { typedef allocator<U> other; };
    allocator() {}
    template <class U> allocator(const allocator<U> &) {}
};

template <class T, class A = allocator<T> > class vector {
public:
    vector() {}
    vector(const vector &) {}
    vector(vector &&);
    ~vector() { _Tidy(); }
    vector &operator=(const vector &) { return *this; }
protected:
    void _Tidy();
    T *_Myfirst;
    T *_Mylast;
    T *_Myend;
};

template <class T1, class T2> struct pair {
    T1 first;
    T2 second;
    pair() : first(), second() {}
    ~pair();
    pair(pair &&);                              // no plain copy: the converting ctor is used
    template <class O1, class O2>
    __declspec(noinline)
    pair(O1 &&_Arg1, O2 &&_Arg2) : first(_Arg1), second(_Arg2) {}
    template <class O1, class O2>
    __declspec(noinline)
    pair(const pair<O1, O2> &_Right);
};

template <class T> struct _Unref { typedef T type; };
template <class T> struct _Unref<T &> { typedef T type; };
template <class T> struct _Unref<T &&> { typedef T type; };

template <class _Ty1, class _Ty2>
pair<typename _Unref<_Ty1>::type, typename _Unref<_Ty2>::type>
make_pair(_Ty1 &&_Val1, _Ty2 &&_Val2)
{
    pair<typename _Unref<_Ty1>::type, typename _Unref<_Ty2>::type> _Pair(
        static_cast<_Ty1 &&>(_Val1), static_cast<_Ty2 &&>(_Val2));
    return _Pair;
}

} // namespace std

template std::pair<tagSYMBOL *, std::vector<unsigned long> >
    std::make_pair<tagSYMBOL *&, std::vector<unsigned long> >(
        tagSYMBOL *&, std::vector<unsigned long> &&);
