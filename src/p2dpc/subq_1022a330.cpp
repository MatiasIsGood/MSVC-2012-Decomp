// build: /Ob0 /EHs-c-
// @ 0x1022a330 exact
// basic_ostream<char>::sentry constructor, emitted out of line.
#include <ostream>

void lockStream(std::ostream& os)
{
    std::ostream::sentry s(os);
}
