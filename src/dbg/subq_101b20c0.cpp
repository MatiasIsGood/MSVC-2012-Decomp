// build: ltcg /D_HAS_EXCEPTIONS=0
// @ 0x101b20c0 open 85% layout: profile moved the search loop to the cold area; the iterator operator== call keeps this tree's name instead of the folded _String_const_iterator one
// Library tree member from dbg.obj: std::_Tree<std::_Tmap_traits<_GUID, tagMOD *,
//     IdScopeManager::LessGuid, UTCPoolAllocator<4, std::pair<_GUID, tagMOD *> >, false>
//     >::_Insert_nohint(bool, std::pair<_GUID const, tagMOD *> &, node *)
// The original link folded some calls, so the declarations below carry the kept names:
//  - the iterator operator== with _String_const_iterator<_String_val<_Simple_types<char>>>'s,
//  - operator-- with _Tree_unchecked_const_iterator<_Tree_val<_Tree_simple_types<unsigned long> > >'s.
#include "pool.h"
#include <map>
#include <string>
#include <utility>
#include <string.h>

struct tagMOD;
struct _GUID { unsigned long data1; unsigned short data2, data3; unsigned char data4[8]; };
class IdScopeManager {
public:
    struct LessGuid {
        bool operator()(const _GUID &, const _GUID &) const;
    };
};

bool IdScopeManager::LessGuid::operator()(const _GUID &a, const _GUID &b) const
{
    return memcmp(&a, &b, sizeof(_GUID)) < 0;
}

typedef std::pair<_GUID, tagMOD *> GuidMod;
typedef std::pair<const _GUID, tagMOD *> GuidEntry;
typedef std::map<_GUID, tagMOD *, IdScopeManager::LessGuid, UTCPoolAllocator<4, GuidMod> > GuidMap;
typedef std::_Tree_val<std::_Tree_simple_types<GuidEntry> > GuidVal;
typedef std::_Tree<std::_Tmap_traits<_GUID, tagMOD *, IdScopeManager::LessGuid,
    UTCPoolAllocator<4, GuidMod>, false> > GuidTree;

template class std::_Tree_val<std::_Tree_simple_types<unsigned long> >;
template class std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<unsigned long> > >;
template class std::_String_const_iterator<std::_String_val<std::_Simple_types<char> > >;

// The comparator and the iterator steps are real calls in the original, so they stay out of line.
namespace std {
template <> __declspec(noinline) bool _Tree_const_iterator<GuidVal>::operator==(
    const _Tree_const_iterator<GuidVal> &) const;

template <> __declspec(noinline) _Tree_unchecked_const_iterator<GuidVal> &
_Tree_unchecked_const_iterator<GuidVal>::operator--();
}

template std::pair<GuidTree::iterator, bool> GuidTree::_Insert_nohint<GuidEntry &,
    GuidTree::_Nodeptr>(bool, GuidEntry &, GuidTree::_Nodeptr);
