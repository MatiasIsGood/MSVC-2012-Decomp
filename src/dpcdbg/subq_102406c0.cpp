// @ 0x102406c0 exact
// build: ltcg
// _Tree::_Lbound of the tagSYM symbol table from dpcdbg.obj: first node not less than the key.
#include "pool.h"
#include <map>

struct tagSYM;

extern "C" __declspec(dllimport) int __cdecl _mbscmp(const unsigned char *, const unsigned char *);

class CompareUTFStrings {
public:
    bool operator()(const unsigned char *left, const unsigned char *right);
};

__declspec(noinline) bool CompareUTFStrings::operator()(const unsigned char *left, const unsigned char *right)
{
    return _mbscmp(left, right) < 0;
}

typedef std::_Tree<std::_Tmap_traits<const unsigned char *, tagSYM *, CompareUTFStrings,
    UTCPoolAllocator<0, std::pair<const unsigned char *, tagSYM *> >, false> > SymTree;

template <>
SymTree::_Nodeptr SymTree::_Lbound(const unsigned char *const &_Keyval)
{
    _Nodeptr _Pnode = _Root();
    _Nodeptr _Wherenode = this->_Myhead;
    while (!this->_Isnil(_Pnode))
        if (CompareUTFStrings()(this->_Key(_Pnode), _Keyval))
            _Pnode = this->_Right(_Pnode);
        else {
            _Wherenode = _Pnode;
            _Pnode = this->_Left(_Pnode);
        }
    return _Wherenode;
}

template class std::map<const unsigned char *, tagSYM *, CompareUTFStrings,
    UTCPoolAllocator<0, std::pair<const unsigned char *, tagSYM *> > >;
