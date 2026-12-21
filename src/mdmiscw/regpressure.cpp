// Register pressure driver (mdmiscw.obj).
#include "fleet/mdmiscw_s046.h"

struct tagBLOCK;
struct tagBLK_REGPRES_DATA;
typedef void (__fastcall *RpCallback)(tagBLOCK *, Tuple *, unsigned char);

extern __declspec(thread) char tls_8[];
void WvmRPComputeLocalLiveness(tagFUNC *f, tagBLK_REGPRES_DATA *buf);
unsigned char WvmRPComputeHighWaterMarks(tagFUNC *f, tagBLK_REGPRES_DATA *buf, RpCallback cb, unsigned char n);

// @ 0x101f6db0 forced conv ?WvmRPComputeHighWaterMarks@@YIEPAUtagFUNC@@PAUtagBLK_REGPRES_DATA@@P6IXPAUtagBLOCK@@PAVTuple@@E@ZE@Z dead=3
unsigned char WvmComputeRegisterPressure(tagFUNC *func, RpCallback cb, unsigned char n, int m)
{
    (void)m;
    char *state = tls_8;
    __assume(state != 0);
    if (!*(int *)(state + 0xdcec))
        return 0;
    char *p = *(char **)((char *)func + 8);
    char *end = *(char **)(p + 4);
    char *start = *(char **)p;
    unsigned count = (*(unsigned *)(end + 0xb8) - *(unsigned *)(start + 0xb8) + 1) * 0x1c;
    tagBLK_REGPRES_DATA *buf = (tagBLK_REGPRES_DATA *)getmem(0x1d, count);
    WvmRPComputeLocalLiveness(func, buf);
    unsigned char result = WvmRPComputeHighWaterMarks(func, buf, cb, n);
    freemem((tagMEMPOOL)0x1d);
    return result;
}
