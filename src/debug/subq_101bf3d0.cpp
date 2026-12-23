// @ 0x101bf3d0 open 89% inline: the sentry destructor stays a call to ??1sentry; the original's LTCG expands it into _Osfx + ~_Sentry_base
// build: ltcg /Ob0 /Zc:wchar_t- /EHs-c-
// std::operator<<(basic_ostream<unsigned short>&, unsigned short const*) from <ostream>.
// /Zc:wchar_t- makes wchar_t the same type as unsigned short, so the STL DLL's
// instantiations are the dllimport ones. The original has no EH prolog and expands
// only a few of the inline functions (LTCG), so basic_ostream/sentry are declared
// here by hand (with the real ios/streambuf types) and the few expansions the
// original has are written out: the sentry bool test, the eof constant and the
// eq call (eq_int_type goes through eq in the original).
#define _HAS_EXCEPTIONS 0
#include <ios>
#include <streambuf>

namespace std {

int _Sentry_unlocks;

template<class _Elem, class _Traits>
class basic_ostream : virtual public basic_ios<_Elem, _Traits> {
public:
    typedef basic_ostream<_Elem, _Traits> _Myos;
    typedef basic_ios<_Elem, _Traits> _Myios;

    class _Sentry_base {
    public:
        _Myos &_Myostr;                   // layout of the real _Sentry_base
        _Sentry_base(_Myos &_Ostr) : _Myostr(_Ostr) {}
        __declspec(noinline) ~_Sentry_base();
    };

    class sentry : public _Sentry_base {
    public:
        bool _Ok;
        __declspec(noinline) sentry(_Myos &_Ostr) : _Sentry_base(_Ostr), _Ok(true) {}
    };

    __declspec(dllimport) void _Osfx();
};

template<class _Elem, class _Traits>
__declspec(noinline) basic_ostream<_Elem, _Traits>::_Sentry_base::~_Sentry_base()
{
    ++_Sentry_unlocks;   // stands in for the rdbuf unlock; keeps the call
}

template<class _Elem, class _Traits>
basic_ostream<_Elem, _Traits>& operator<<(
    basic_ostream<_Elem, _Traits>& _Ostr, const _Elem *_Val)
{
    typedef basic_ostream<_Elem, _Traits> _Myos;

    ios_base::iostate _State = ios_base::goodbit;
    streamsize _Count = (streamsize)_Traits::length(_Val);
    streamsize _Pad = _Ostr.width() <= 0 || _Ostr.width() <= _Count
        ? 0 : _Ostr.width() - _Count;
    const typename _Myos::sentry _Ok(_Ostr);

    if (!_Ok._Ok)
        _State |= ios_base::badbit;
    else
    {
        if ((_Ostr.flags() & ios_base::adjustfield) != ios_base::left)
            for (; 0 < _Pad; --_Pad)
            {
                _Elem _Meta = (_Elem)_Ostr.rdbuf()->sputc(_Ostr.fill());
                if (_Traits::eq((const _Elem &)(_Elem)0xffff, _Meta))
                {
                    _State |= ios_base::badbit;
                    break;
                }
            }

        if (_State == ios_base::goodbit
            && _Ostr.rdbuf()->sputn(_Val, _Count) != _Count)
            _State |= ios_base::badbit;

        if (_State == ios_base::goodbit)
            for (; 0 < _Pad; --_Pad)
            {
                _Elem _Meta = (_Elem)_Ostr.rdbuf()->sputc(_Ostr.fill());
                if (_Traits::eq((const _Elem &)(_Elem)0xffff, _Meta))
                {
                    _State |= ios_base::badbit;
                    break;
                }
            }
        _Ostr.width(0);
    }

    _Ostr.setstate(_State);
    _Ok._Myostr._Osfx();                  // the inlined ~sentry, _HAS_EXCEPTIONS == 0
    return (_Ostr);
}

}

template std::basic_ostream<unsigned short, std::char_traits<unsigned short> >&
std::operator<<(std::basic_ostream<unsigned short, std::char_traits<unsigned short> >&,
    const unsigned short *);
