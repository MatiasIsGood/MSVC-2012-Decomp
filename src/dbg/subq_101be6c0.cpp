// @ 0x101be6c0 open 88% inline: _Tidy, operator!=, assign and _Assign_rv stay out of line in the original; its allocator temporaries are free (no lea) and one 4-byte local is zeroed
// Library vector move assignment from dbg.obj. The callees are kept out of line
// by hand: the original link did not inline _Tidy, the allocator test or _Assign_rv.
#include "pool.h"
#include <vector>

typedef std::vector<unsigned long, UTCPoolAllocator<4, unsigned long> > PoolVector;

namespace std {
template <> __declspec(noinline) bool operator!=<UTCPoolAllocator<4, unsigned long>,
    UTCPoolAllocator<4, unsigned long> >(const _Wrap_alloc<UTCPoolAllocator<4, unsigned long> > &,
    const _Wrap_alloc<UTCPoolAllocator<4, unsigned long> > &);
}

template <> __declspec(noinline) void PoolVector::_Tidy();
template <> __declspec(noinline) void PoolVector::_Assign_rv(PoolVector &&);

template <> PoolVector &PoolVector::operator=(PoolVector &&_Right)
{
    if (this != &_Right) {
        _Tidy();
        if (_Right._Getal() != this->_Getal())
            assign(std::make_move_iterator(_Right.begin()),
                std::make_move_iterator(_Right.end()));
        else
            _Assign_rv(static_cast<PoolVector &&>(_Right));
    }
    return *this;
}

// Keeps the specialization in the object under function-level linking.
PoolVector &(PoolVector::*g_move_assign)(PoolVector &&) = &PoolVector::operator=;
