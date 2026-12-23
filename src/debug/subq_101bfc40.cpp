// build: /EHs-c- /Zc:wchar_t-
// @ 0x101bfc40 open 65%
// std::map<_iobuf *, std::basic_stringstream<unsigned short,
//     std::char_traits<unsigned short>, UTCPoolAllocator<48, unsigned short> > >::operator[]
// from debug.obj.
#include <map>
#include <sstream>
#include <cstdio>
#include "pool.h"

typedef std::basic_stringstream<unsigned short, std::char_traits<unsigned short>,
    UTCPoolAllocator<48, unsigned short> > Stream;
typedef std::pair<_iobuf *, Stream> IobufPair;
typedef std::map<_iobuf *, Stream, std::less<_iobuf *>,
    UTCPoolAllocator<48, IobufPair> > IobufMap;

template Stream &IobufMap::operator[](_iobuf *const &);

