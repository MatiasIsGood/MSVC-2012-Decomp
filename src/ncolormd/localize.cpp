// Give every register class its private, per-function copy of the master bit vectors. The four integer classes are
// allocated afresh from pool 0 and copied; the wider classes keep a pointer to the shared, read-only master set.
struct tagBV { int field_0; unsigned char pool_kind; unsigned char field_5[3]; };
class ValidateNoWorkerWrite {};
template<class T, class V> class AccessControlled { public: T value; };
extern __declspec(thread) unsigned char tls_0[0x12000];

extern AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdIntQWordRegsMasterBv, NColMdIntDWordRegsMasterBv, NColMdIntWordRegsMasterBv, NColMdIntByteRegsMasterBv;
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdMMXRegsMasterBv, NColMdYMMX256RegsMasterBv, NColMdXMMX128RegsMasterBv, NColMdXMMX64RegsMasterBv;
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdXMMX32RegsMasterBv, NColMdXMMXI128RegsMasterBv, NColMdXMMXI64RegsMasterBv, NColMdXMMXI32RegsMasterBv;
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdXMMXD128RegsMasterBv, NColMdXMMXD64RegsMasterBv, NColMdXMMXD32RegsMasterBv;
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdDoubleFloatRegsMasterBv, NColMdSingleFloatRegsMasterBv;
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdExtQWordRegsMasterBv, NColMdExtDWordRegsMasterBv, NColMdExtWordRegsMasterBv, NColMdExtByteRegsMasterBv;
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdAntiPrefR12MasterBv, NColMdAntiPrefRBPR13MasterBv, NColMdAntiPrefR12RBPR13MasterBv;

enum tagMEMPOOL { MP_HEAP = 0 };
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall SbvCopy(tagBV *dst, tagBV *src);

#define TLV(off) (*(tagBV **)&tls_0[off])

// @ 0x100d43d0 forced frame align pad
void __fastcall LocalizeBVs() {
    unsigned char zero = 0;
    tagBV *bv = BvAllocPbv(MP_HEAP);
    bv->pool_kind = zero;
    TLV(0x11970) = bv;
    SbvCopy(bv, NColMdIntQWordRegsMasterBv.value);
    bv = BvAllocPbv(MP_HEAP);
    bv->pool_kind = zero;
    TLV(0x11974) = bv;
    SbvCopy(bv, NColMdIntDWordRegsMasterBv.value);
    bv = BvAllocPbv(MP_HEAP);
    bv->pool_kind = zero;
    TLV(0x11978) = bv;
    SbvCopy(bv, NColMdIntWordRegsMasterBv.value);
    bv = BvAllocPbv(MP_HEAP);
    bv->pool_kind = zero;
    TLV(0x1197c) = bv;
    SbvCopy(bv, NColMdIntByteRegsMasterBv.value);
    TLV(0x11980) = NColMdMMXRegsMasterBv.value;
    TLV(0x11984) = NColMdYMMX256RegsMasterBv.value;
    TLV(0x11988) = NColMdXMMX128RegsMasterBv.value;
    TLV(0x1198c) = NColMdXMMX64RegsMasterBv.value;
    TLV(0x11990) = NColMdXMMX32RegsMasterBv.value;
    TLV(0x11994) = NColMdXMMXI128RegsMasterBv.value;
    TLV(0x11998) = NColMdXMMXI64RegsMasterBv.value;
    TLV(0x1199c) = NColMdXMMXI32RegsMasterBv.value;
    TLV(0x119a0) = NColMdXMMXD128RegsMasterBv.value;
    TLV(0x119a4) = NColMdXMMXD64RegsMasterBv.value;
    TLV(0x119a8) = NColMdXMMXD32RegsMasterBv.value;
    TLV(0x119b0) = NColMdDoubleFloatRegsMasterBv.value;
    TLV(0x119ac) = NColMdSingleFloatRegsMasterBv.value;
    TLV(0x119b4) = NColMdExtQWordRegsMasterBv.value;
    TLV(0x119b8) = NColMdExtDWordRegsMasterBv.value;
    TLV(0x119bc) = NColMdExtWordRegsMasterBv.value;
    TLV(0x119c0) = NColMdExtByteRegsMasterBv.value;
    TLV(0x119c8) = NColMdAntiPrefR12MasterBv.value;
    TLV(0x119cc) = NColMdAntiPrefRBPR13MasterBv.value;
    TLV(0x119d0) = NColMdAntiPrefR12RBPR13MasterBv.value;
}
