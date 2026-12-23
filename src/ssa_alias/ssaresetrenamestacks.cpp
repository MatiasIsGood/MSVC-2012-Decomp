// Frees the rename entries and gives one class of values new, empty rename stacks.
enum SSACLASS { SSA_1 = 1, SSA_3 = 3 };
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    unsigned __int64 bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV {
    tagSBV *head;
    unsigned char pool;
};
struct MEMALLO;
struct pool_header {
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    int field_10;
};
struct tagOPTRENAME;
enum tagMEMPOOL { POOL_24 = 24 };
struct SSASTATE {
    char field_0[0x1e8];
    pool_header entries;        // 0x1e8
    char field_1fc[0x4b0 - 0x1fc];
    int field_4b0;
    char field_4b4[0x56c - 0x4b4];
    int field_56c;
    char field_570[0x628 - 0x570];
    int field_628;
    char field_62c[0x11460 - 0x62c];
    tagOPTRENAME **bySlot;      // 0x11460
    tagOPTRENAME **byName;      // 0x11464
    tagOPTRENAME **byIndirect;  // 0x11468
    char field_1146c[0x11474 - 0x1146c];
    tagBV *names;               // 0x11474
    tagBV *slots;               // 0x11478
    tagBV *indirects;           // 0x1147c
    int field_11480;
    void **field_11484;
    char field_11488[0x11498 - 0x11488];
    int slotCount;              // 0x11498
    char field_1149c[0x114a8 - 0x1149c];
    int field_114a8;
    int nameCount;              // 0x114ac
};
extern __declspec(thread) SSASTATE tls_0;
void freelst(MEMALLO *memory, pool_header *pool);
char *getmem(unsigned pool, unsigned size);
tagBV *BvAllocPbv(tagMEMPOOL pool);
static __forceinline tagBV *AllocBv(tagMEMPOOL pool)
{
    tagBV *bv = BvAllocPbv(pool);
    bv->pool = pool;
    return bv;
}
// @ 0x1005ff90 forced 0,1,4,6,7,10,12,2,3,8,9/5,11; conv ?freelst@@YIXPAUMEMALLO@@PAUpool_header@@@Z dead=0
void SsaResetRenameStacks(SSACLASS cls)
{
    pool_header *pool = &tls_0.entries;
    freelst(0, pool);
    pool->field_0 = 0;
    pool->field_8 = 0;
    pool->field_4 = 0;
    pool->field_10 = 0;
    pool->field_c = 0;
    tls_0.field_4b0 = 0;
    tls_0.field_56c = 0;
    tls_0.field_628 = 0;
    if (cls == SSA_3) {
        tls_0.byName = (tagOPTRENAME **)getmem(24, tls_0.nameCount * 4);
        tls_0.bySlot = 0;
        tls_0.byIndirect = 0;
    } else if (cls == SSA_1) {
        tls_0.byName = 0;
        tls_0.bySlot = (tagOPTRENAME **)getmem(24, tls_0.slotCount * 4);
        tls_0.byIndirect = 0;
    } else {
        tls_0.byName = (tagOPTRENAME **)getmem(24, tls_0.nameCount * 4);
        tls_0.bySlot = (tagOPTRENAME **)getmem(24, tls_0.slotCount * 4);
        tls_0.byIndirect = (tagOPTRENAME **)getmem(24, tls_0.slotCount * 4);
    }
    tls_0.field_11484 = (void **)getmem(24, tls_0.field_114a8 * 4);
    if (cls == SSA_3) {
        tls_0.names = AllocBv(POOL_24);
        tls_0.slots = 0;
        tls_0.indirects = 0;
    } else if (cls == SSA_1) {
        tls_0.names = 0;
        tls_0.slots = AllocBv(POOL_24);
        tls_0.indirects = 0;
    } else {
        tls_0.names = AllocBv(POOL_24);
        tls_0.slots = AllocBv(POOL_24);
        tls_0.indirects = AllocBv(POOL_24);
    }
}

