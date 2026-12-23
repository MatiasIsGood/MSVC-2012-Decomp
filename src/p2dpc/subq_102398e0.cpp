// build: ltcg /Ob0 /EHs-c-
// @ 0x102398e0 exact
// _Regex_traits<char>::_Getcoll from p2dpc.obj: caches the collate facet on first use.
#include <locale>

namespace std {

template<class _Elem> class _Regex_traits;

template<> class _Regex_traits<char> {
public:
    typedef locale locale_type;
    const collate<char> *_Getcoll() const;

    const collate<char> *_Pcoll;
    const ctype<char> *_Pctype;
    locale _Loc;
};

const collate<char> *_Regex_traits<char>::_Getcoll() const
{
    if (_Pcoll == 0)
        {
        locale _Tmp = _Loc;
        *((const collate<char> **)&_Pcoll) = &use_facet<collate<char> >(_Tmp);
        }
    return _Pcoll;
}

}
