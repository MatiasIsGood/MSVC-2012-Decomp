// build: /Ob0 /EHs-c-
// basic_ostream<char>::_Sentry_base destructor, emitted out of line.
#include <ostream>

void unlockStream(std::ostream& os)
{
    std::ostream::sentry s(os);
}

// @ 0x1022a530 exact
