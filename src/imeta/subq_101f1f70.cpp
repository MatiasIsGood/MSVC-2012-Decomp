// std::deque<unsigned int>::_Tidy from imeta.obj.
// Hand-declared scaffolding: only the members _Tidy touches are declared,
// with the layout the original shows (_Map at +4, _Mapsize at +8).

namespace std {

template<class T> class allocator;

template<class T, class Alloc> class deque {
public:
    bool empty() const;
    void pop_back();
protected:
    void _Tidy();
    char _Alpad[4];	// empty allocator
    T **_Map;
    unsigned int _Mapsize;
    unsigned int _Myoff;
    unsigned int _Mysize;
};

}

// The global operator delete, called through its import.
#pragma warning(disable: 4483)
extern "C" __declspec(dllimport) void __cdecl __identifier("??3@YAXPAX@Z")(void *);

// @ 0x101f1f70 forced 0,1,6,2,4,5,10,3,7,8,9; counts entry=1000 bi@5.0=0:0:0 fill; speed off
void std::deque<unsigned int, std::allocator<unsigned int> >::_Tidy()
{	// free all storage
    while (!empty())
        pop_back();
    unsigned int _Block;
    for (_Block = _Mapsize; 0 < _Block; )
        {	// free storage for a block
        if (_Map[--_Block] != 0)
            __identifier("??3@YAXPAX@Z")(_Map[_Block]);
        }
    if ((unsigned int)_Map != _Block)	// _Block is 0 here; the original compares with its register
        __identifier("??3@YAXPAX@Z")(_Map);
    _Mapsize = 0;
    _Map = 0;
}
