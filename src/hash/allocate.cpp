// build: /EHs-c-
struct tagBV;
char *__fastcall getmem(unsigned int pool, unsigned int size);
inline void *__cdecl operator new(unsigned size) throw() { return getmem(13, size); }

namespace std {
template<class A, class B> struct pair {};
template<class T, class A> struct _Tree_base_types { typedef T value_type; };
template<class T, class P> struct _Tree_node { void *f0; void *f4; void *f8; };
template<int N, class T> struct _Tree_alloc {
    _Tree_node<typename T::value_type, void *> *_Buyheadnode();
};
}
template<int N, class T> class UTCPoolAllocator {};

typedef std::_Tree_alloc<0, std::_Tree_base_types<
    std::pair<const unsigned, tagBV *>,
    UTCPoolAllocator<13, std::pair<unsigned, tagBV *> > > > BVTreeAlloc;

class IndirMap {
public:
    void *head;
    int field_4;
    IndirMap() : head(0), field_4(0) { head = ((BVTreeAlloc *)this)->_Buyheadnode(); }
};

template <int Pool, class T> T *__fastcall Allocate();

// @ 0x100cea80 forced 0,1,3,2; conv ?_Buyheadnode@?$_Tree_alloc@$0A@U?$_Tree_base_types@U?$pair@$$CBIPAUtagBV@@@std@@V?$UTCPoolAllocator@$0N@U?$pair@IPAUtagBV@@@std@@@@@std@@@std@@QAEPAU?$_Tree_node@U?$pair@$$CBIPAUtagBV@@@std@@PAX@2@XZ dead=0
template <> IndirMap *__fastcall Allocate<13, IndirMap>()
{
    return new IndirMap();
}
