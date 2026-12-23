// build: ltcg /Ob1 /GS /Zc:wchar_t- /EHs-c-
// Stand-ins for the rest of the program: a callee with doubles in a loop and callers that are all aligned make the link
// keep the stack 8-byte aligned at the nested insertion, the original's `push ecx` (src/emit/text_variants.cpp).
#include "pool.h"
#include <sstream>

struct callStubInfo {
    unsigned fields[2];
    unsigned long line;
    wchar_t *callSite;
    wchar_t *GetModuleName();
};
callStubInfo *sub_102342d0();
template<int Pool, class T> T *AllocateArray(unsigned);
typedef UTCPoolAllocator<8, wchar_t> WidePool;
typedef std::basic_stringstream<wchar_t, std::char_traits<wchar_t>, WidePool> WideStream;
template<> __declspec(noinline) void std::basic_string<wchar_t, std::char_traits<wchar_t>, WidePool>::_Tidy(bool, unsigned);

extern double Weight, Total;
typedef std::basic_ostream<wchar_t, std::char_traits<wchar_t> > WideOut;
WideOut &Insert(WideOut &, const wchar_t *);

namespace std {
template<> __declspec(noinline) WideOut &__fastcall operator<<(WideOut &out, const wchar_t *text)
{
    volatile double total = 0;
    for (const wchar_t *p = text; *p; ++p)
        total += Weight;
    Total = total;
    return Insert(out, text);
}
}

// @ 0x10233cc0 forced inline ??_D?$basic_stringstream@GU?$char_traits@G@std@@V?$UTCPoolAllocator@$07G@@@std@@QAEXXZ no; frame align on
wchar_t *GetDPCallSiteInfoStr()
{
    if (!sub_102342d0()->callSite) {
        WideStream stream;
        stream << sub_102342d0()->GetModuleName() << L"(" << sub_102342d0()->line << L")";
        wchar_t *result = AllocateArray<0, wchar_t>(stream.str().size() + 1);
        wcscpy_s(result, stream.str().size() + 1, stream.str().c_str());
        sub_102342d0()->callSite = result;
    }
    return sub_102342d0()->callSite;
}

void DescribeAll(wchar_t **texts)
{
    volatile double weight = Weight, total = Total;
    Total = weight + total;
    for (; *texts; ++texts)
        *texts = GetDPCallSiteInfoStr();
}
extern void (*const DescribeAllPointer)(wchar_t **) = DescribeAll;
