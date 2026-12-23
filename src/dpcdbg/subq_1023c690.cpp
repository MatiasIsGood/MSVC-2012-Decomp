// @ 0x1023c690 exact
// std::pair<const unsigned char *, LocalSymInfo>::pair<unsigned char (&)[0], LocalSymInfo &>:
// the converting constructor from moved values. Its third, defaulted enable_if parameter
// (void **) is part of the signature but unused in the body.
#include <utility>

struct LocalSymInfo {
    unsigned field_0;
    LocalSymInfo(const LocalSymInfo &);
};

typedef std::pair<const unsigned char *, LocalSymInfo> LocalSymPair;

struct NameBuf { unsigned char name[0]; };

void subq_1023c690_probe(NameBuf &buf, LocalSymInfo &info)
{
    LocalSymPair p(buf.name, info);
}
