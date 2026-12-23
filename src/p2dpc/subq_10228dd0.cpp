// @ 0x10228dd0 exact
// std::_Move for _Loop_vals_t * (8-byte structs, non-scalar tag) from p2dpc.obj.
// The same code is ICF-aliased with _Tgt_state_t's _Grp_t * and CodeViewInfo's
// tagLocalIdAndGlobalIdPair *.
#include <regex>

namespace std {

template _Loop_vals_t *_Move<_Loop_vals_t *, _Loop_vals_t *>(
    _Loop_vals_t *, _Loop_vals_t *, _Loop_vals_t *, _Nonscalar_ptr_iterator_tag);

}
