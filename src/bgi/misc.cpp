// Other bgi.obj helpers.
// @ 0x101c3ab0 exact
#include "fleet/bgi_s028.h"

class ValidateNoWorkerWrite;

template <class T, class V> class AccessControlledBase {
public:
    operator const T() const;
};

template <class T, class V>
AccessControlledBase<T, V>::operator const T() const
{
    return g_103e7954;
}

template class AccessControlledBase<_tag_NSYMLIST, ValidateNoWorkerWrite>;
