// @ 0x10237e50 exact
// std::_Builder<const char *, char, std::regex_traits<char> >::_Add_char_to_class from p2dpc.obj.
namespace std {

template <class _Elem> class regex_traits {};

template <class _FwdIt, class _Elem, class _RxTraits> class _Builder {
public:
    void _Add_char_to_class(_Elem _Ch);
private:
    void _Add_char_to_bitmap(_Elem _Ch);
    void _Add_char_to_array(_Elem _Ch);
};

template <class _FwdIt, class _Elem, class _RxTraits>
void _Builder<_FwdIt, _Elem, _RxTraits>::_Add_char_to_class(_Elem _Ch)
{   // add character to bracket expression
    const int _Max = 0x100;     // _Bmp_max
    const int _Min = 0;

    if (_Min <= _Ch && _Ch < _Max)
        _Add_char_to_bitmap(_Ch);
    else
        _Add_char_to_array(_Ch);
}

template class _Builder<const char *, char, regex_traits<char> >;

} // namespace std
