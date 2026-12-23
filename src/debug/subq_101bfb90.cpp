// build: /Ob0 /Zc:wchar_t- /EHs-c-
// Library ostream sentry constructor from debug.obj.
#include <ostream>

typedef std::basic_ostream<wchar_t, std::char_traits<wchar_t> > WOstream;

// @ 0x101bfb90 exact
void __fastcall touch_sentry(WOstream &os)
{
    WOstream::sentry sentry(os);
}
