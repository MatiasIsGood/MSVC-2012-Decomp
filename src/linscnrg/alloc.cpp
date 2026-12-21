// Each queue endpoint has a packed position and an eight-bit reference kind.
// Copies include the trailing padding of the endpoint.
struct tagSYM;
struct Point {
    unsigned position;
    unsigned char kind;
    Point() : position(0), kind(0) {}
};
struct tagLSRAINTERVAL {
    tagSYM *sym;
    Point start;
    Point end;
    char pad_14[0x1c];
};
char *getmem(unsigned pool, unsigned size);

// @ 0x1008fbc0 exact
tagLSRAINTERVAL *LsraAllocInterval(tagSYM *sym)
{
    tagLSRAINTERVAL *iv = (tagLSRAINTERVAL *)getmem(8, sizeof(tagLSRAINTERVAL));
    iv->sym = sym;
    iv->start = Point();
    iv->end = Point();
    return iv;
}
