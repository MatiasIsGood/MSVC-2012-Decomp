// build: ltcg
// @ 0x10240620 forced inline ??_G?$pair@QBEULocalSymInfo@@@std@@QAEPAXI@Z no
// std::_Tree<std::_Tmap_traits<const unsigned char *, LocalSymInfo, CompareUTFStrings,
//     UTCPoolAllocator<8, std::pair<const unsigned char *, LocalSymInfo> >, false> >
//     ::_Destroy_if_not_nil from dpcdbg.obj.
// The library pieces are declared here so the node's pair keeps an empty class
// operator delete: its deleting destructor is then only the member cleanup, and
// LTCG drops the flag argument nobody reads.

struct LocalSymInfo;

namespace std {

template <class T1, class T2>
struct pair {
    T1 first;
    T2 second;
    static void operator delete(void *) {}
};

template <class T, class A>
class vector {
    T *_Myfirst;
    T *_Mylast;
    T *_Myend;
protected:
    void _Tidy();
public:
    ~vector() { _Tidy(); }
};

template <class V, class N>
struct _Tree_node {
    N _Left;
    N _Parent;
    N _Right;
    char _Color;
    V _Myval;
};

template <class K, class T, class Pr, class A, bool M>
class _Tmap_traits {
public:
    typedef K key_type;
    typedef T mapped_type;
    typedef pair<const K, T> value_type;
};

template <class Tr>
class _Tree {
public:
    typedef typename Tr::value_type value_type;
    typedef _Tree_node<value_type, void *> _Node;
    typedef _Node *_Nodeptr;
    __forceinline value_type &_Myval(_Nodeptr _Node) { return _Node->_Myval; }
protected:
    void _Destroy_if_not_nil(_Nodeptr);
};

}

template <int Pool, class T>
class UTCPoolAllocator {
public:
    typedef T value_type;
    typedef T *pointer;
    template <class U> struct rebind { typedef UTCPoolAllocator<Pool, U> other; };
    void deallocate(pointer, unsigned) const {}
    __forceinline void destroy(pointer p) const
    {
        __assume(p != 0);       // the pair is a member of a tree node
        delete p;
    }
};

struct LocalSymInfo {
    unsigned field_0;
    std::vector<unsigned char, UTCPoolAllocator<8, unsigned char> > ranges;
};

class CompareUTFStrings {
public:
    bool operator()(const unsigned char *, const unsigned char *) const;
};

typedef std::_Tree<std::_Tmap_traits<const unsigned char *, LocalSymInfo, CompareUTFStrings,
    UTCPoolAllocator<8, std::pair<const unsigned char *, LocalSymInfo> >, false> > LocalSymTree;

void LocalSymTree::_Destroy_if_not_nil(LocalSymTree::_Nodeptr _Newnode)
{
    UTCPoolAllocator<8, LocalSymTree::value_type> _Alval;
    _Alval.destroy(&this->_Myval(_Newnode));
}

template <class T, class A>
__declspec(noinline) void std::vector<T, A>::_Tidy()
{
    _Myfirst = _Mylast = _Myend = 0;
}
