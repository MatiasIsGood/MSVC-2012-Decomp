// Adds a definition with an empty use list and gives its number, growing the table when it is full.
class Tuple;
struct SsaUse {
    Tuple **link;
    Tuple *user;
};
struct SsaDefUses {
    int count;
    int capacity;
    SsaUse *uses;
};
struct ThreadState {
    char field_0[0x114cc];
    SsaDefUses *defs;
    int field_114d0[3];
    unsigned defCount;
    unsigned defCapacity;
};
extern __declspec(thread) ThreadState tls_0;
char *getmem(unsigned pool, unsigned size);
extern "C" void *__cdecl memcpy(void *, const void *, unsigned);
// @ 0x1008f680 forced 0,4,1,3,2
unsigned SsaAddForwardEdge()
{
    if (tls_0.defCount + 2 == tls_0.defCapacity) {
        unsigned capacity = tls_0.defCapacity * 6 / 5;
        if (capacity < tls_0.defCount + 12)
            capacity = tls_0.defCount + 12;
        SsaDefUses *defs = (SsaDefUses *)getmem(0x1a, capacity * sizeof(SsaDefUses));
        memcpy(defs, tls_0.defs, (tls_0.defCount + 2) * sizeof(SsaDefUses));
        tls_0.defCapacity = capacity;
        tls_0.defs = defs;
    }
    unsigned number = ++tls_0.defCount;
    tls_0.defs[number].capacity = 2;
    tls_0.defs[number].count = 0;
    tls_0.defs[number].uses = (SsaUse *)getmem(0x1a, 2 * sizeof(SsaUse));
    return number;
}
