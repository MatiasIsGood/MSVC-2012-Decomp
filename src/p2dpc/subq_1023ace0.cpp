// build: ltcg
// @ 0x1023ace0 open 100% layout: the original profiled build keeps the noreturn _Xlen call block inline without setting up ecx; without a profile FgCodeMotion moves it to the end and passes this
#include <string>

// The original keeps _Xlen out of line.
template <> __declspec(noinline) void std::basic_string<char>::_Xlen() const;

// The original's append fills with 0 instead of reading its _Ch argument.
template <> __declspec(noinline) std::basic_string<char>& std::basic_string<char>::append(unsigned _Count, char)
{
    if (npos - this->_Mysize <= _Count)
        _Xlen();
    size_type _Num;
    if (0 < _Count && _Grow(_Num = this->_Mysize + _Count))
        {
        _Chassign(this->_Mysize, _Count, 0);
        _Eos(_Num);
        }
    return *this;
}

// Keeps _Chassign's character argument live, as it is in the original.
void fill(std::basic_string<char>& s, unsigned _Off, unsigned _Count, char _Ch)
{
    s._Chassign(_Off, _Count, _Ch);
}

std::basic_string<char>& (std::basic_string<char>::*g_append)(unsigned, char) =
    &std::basic_string<char>::append;
