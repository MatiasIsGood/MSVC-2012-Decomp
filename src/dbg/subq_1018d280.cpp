// @ 0x1018d280 open 79%
// CPPCollectionClasses::HashedArray<...>::Find from dbg.obj.
// Open addressing over rows of 0x18 bytes; the row state tells used (0x55555555) from deleted
// (0x5a5a5a5a). The 2005 compiler has the same function by name (MSVC-2005-Decomp/c2/dbg.c).
#include <new>

extern "C" __declspec(dllimport) unsigned int __cdecl SigForPbCb(const void *_Pb, unsigned int _Cb, unsigned int _Seed);

namespace CPPCollectionClasses {

template <int _Pool> class PooledMemoryAllocator {
public:
    typedef unsigned int size_type;
    PooledMemoryAllocator() { }
};

template <class _Key, class _Value, int _Rows, class _Alloc> class Map {
public:
    struct Pair {
        _Key key;
        _Value value;

        __declspec(noinline) bool operator==(const Pair &_Right) const
        {
            return key == _Right.key && value == _Right.value;
        }
    };

    struct PairHash {
        unsigned int operator()(const Pair &_Pair) const
        {
            return SigForPbCb(&_Pair, sizeof(_Pair.key), 0);
        }
    };
};

template <class _Ty, int _Rows, class _Hash, class _Alloc> class HashedArray {
public:
    struct Row {
        unsigned int state;
        unsigned int field_4;
        _Ty pair;
    };

    bool Find(const _Ty &_Key, _Ty *_Out, unsigned int *_Idx) const;

    unsigned char *b_ptr;
    unsigned int b_len;
    unsigned int b_cap;
    unsigned int b_owned;
    unsigned char inl[0x1800];
    unsigned int nrows;
    unsigned int used;
};

typedef Map<unsigned __int64, unsigned long, 256, PooledMemoryAllocator<4> > IndexMap;
typedef HashedArray<IndexMap::Pair, 256, IndexMap::PairHash, PooledMemoryAllocator<4> > IndexArray;

template <class _Ty, int _Rows, class _Hash, class _Alloc>
bool HashedArray<_Ty, _Rows, _Hash, _Alloc>::Find(const _Ty &_Key, _Ty *_Out, unsigned int *_Idx) const
{
    unsigned int _Start, _I, _N;
    if (_Idx)
        *_Idx = 0x80000000;
    _Start = _Hash()(_Key) % nrows;
    _N = nrows;
    for (_I = _Start; _I < _N + _Start; ++_I)
    {
        unsigned int _J = _I % _N;
        const Row *_Row = (const Row *)b_ptr + _J;
        if (_Row->state == 0x55555555)
        {
            if (_Row->pair == _Key)
            {
                if (_Out)
                    *_Out = _Row->pair;
                if (_Idx)
                    *_Idx = _J;
                return true;
            }
        }
        else
        {
            if (_Idx && *_Idx == 0x80000000)
                *_Idx = _J;
            if (_Row->state != 0x5a5a5a5a)
                return false;
        }
        _N = nrows;
    }
    return false;
}

}

bool UseFind(const CPPCollectionClasses::IndexArray *a, const CPPCollectionClasses::IndexMap::Pair &_Key,
    CPPCollectionClasses::IndexMap::Pair *_Out, unsigned int *_Idx)
{   // odr-use the Find instantiation so the COMDAT is emitted
    return a->Find(_Key, _Out, _Idx);
}
