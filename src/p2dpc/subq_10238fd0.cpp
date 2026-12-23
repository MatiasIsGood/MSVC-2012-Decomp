// build: ltcg /Ob0
// Stand-ins for the rest of the program: a callee with doubles in a loop and callers that are all aligned make the link
// keep the stack 8-byte aligned at the nested operator[], the original's `push ecx` (src/emit/text_variants.cpp).
#include <regex>

typedef std::vector<bool, std::allocator<bool> > Flags;
typedef std::_Parser<const char *, char, std::regex_traits<char> > Parser;
extern double Weight, Total;
Flags::reference FindFlag(Flags *, unsigned);

template<> __declspec(noinline) Flags::reference Flags::operator[](Flags::size_type index)
{
    volatile double total = 0;
    for (unsigned i = 0; i < index; ++i)
        total += Weight;
    Total = total;
    return FindFlag(this, index);
}

// @ 0x10238fd0 exact
template void Parser::_Do_capture_group();

void CompileAll(Parser **parsers)
{
    volatile double weight = Weight, total = Total;
    Total = weight + total;
    for (; *parsers; ++parsers)
        (*parsers)->_Compile();
}
extern void (*const CompileAllPointer)(Parser **) = CompileAll;
