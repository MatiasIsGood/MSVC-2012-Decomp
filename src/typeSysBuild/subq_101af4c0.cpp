// build: ltcg /D_HAS_EXCEPTIONS=0
// @ 0x101af4c0 open 76%
// std::_Hash<_Umap_traits<unsigned short *, TypeSystem::PdbTRP *, ...> >::_Insert(
//     pair<unsigned short *, TypeSystem::PdbTRP *> &&, _Nil) from typeSysBuild.obj.
#include "pool.h"
#include <unordered_map>
#include <utility>

namespace TypeSystem { class PdbTRP; }

typedef std::pair<unsigned short *, TypeSystem::PdbTRP *> PdbPair;

typedef std::_Umap_traits<unsigned short *, TypeSystem::PdbTRP *,
    std::_Uhash_compare<unsigned short *, std::hash<unsigned short *>, std::equal_to<unsigned short *> >,
    UTCPoolAllocator<37, PdbPair>, false> Updb37;

typedef std::_Hash<Updb37> Hash37;

// The original keeps these out of line.
template <>
__declspec(noinline) bool std::_Uhash_compare<unsigned short *, std::hash<unsigned short *>,
    std::equal_to<unsigned short *> >::operator()(
    unsigned short *const &_Keyval1, unsigned short *const &_Keyval2) const
{
    return (!this->_Getkeyeq()(_Keyval1, _Keyval2));
}

template <>
__declspec(noinline) Hash37::_Unchecked_iterator Hash37::_End(Hash37::size_type _Bucket)
{
    if (_Vec_lo(_Bucket) == _Unchecked_end())
        return (_Unchecked_end());
    _Unchecked_iterator _Ans = _Vec_hi(_Bucket);
    return (++_Ans);
}

template <>
__forceinline void Hash37::_Mylist::_Unchecked_splice(
    Hash37::_Mylist::_Unchecked_const_iterator _Where,
    Hash37::_Mylist::_Unchecked_const_iterator _First,
    Hash37::_Mylist::_Unchecked_const_iterator _Last)
{
    this->_Nextnode(this->_Prevnode(_First._Mynode())) = _Last._Mynode();
    this->_Nextnode(this->_Prevnode(_Last._Mynode())) = _Where._Mynode();
    this->_Nextnode(this->_Prevnode(_Where._Mynode())) = _First._Mynode();

    Hash37::_Mylist::_Nodeptr _Pnode = this->_Prevnode(_Where._Mynode());
    this->_Prevnode(_Where._Mynode()) = this->_Prevnode(_Last._Mynode());
    this->_Prevnode(_Last._Mynode()) = this->_Prevnode(_First._Mynode());
    this->_Prevnode(_First._Mynode()) = _Pnode;
}

template class std::_Hash<Updb37>;

void UseInsert(std::_Hash<Updb37> *h, PdbPair p)
    {   // instantiate _Insert through the public insert
    h->insert(std::move(p));
    }
