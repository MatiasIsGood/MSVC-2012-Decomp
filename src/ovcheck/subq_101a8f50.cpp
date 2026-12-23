// @ 0x101a8f50 open 92%
// Did a constant-folded 64-bit multiply overflow its type? From ovcheck.obj (see the 2005
// reference ovcheck.c and the matched sibling addoverflowed.cpp for TupleType and the mask).

class TupleType {
public:
    unsigned value;
    unsigned Size() const { return value & 0xfff; }
    unsigned Kind() const { return value & 0x1f000; }
};

extern const unsigned __int64 g_10001920[];

int OvMultiplyOverflowed(__int64 a, __int64 b, TupleType type)
{
    unsigned size = type.Size();
    int overflow = 0;
    if (a != 0 && b != 0) {
        if (type.Kind() != 0x2000) {
            unsigned sh = (8 - size) * 8;
            if ((((a * b) << sh >> sh) / a) != b)
                overflow = 1;
        } else {
            if (((((unsigned __int64)a * (unsigned __int64)b) & g_10001920[size]) / (unsigned __int64)a) != (unsigned __int64)b)
                overflow = 1;
        }
    }
    return overflow;
}
