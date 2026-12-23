// @ 0x10189cf0 open 47%
// WvmMdInitEntry from mdmiscw.obj: initialises the managed-debug entry state in the
// compiler's TLS block. Offsets from the 2012 listing.
#include "pool.h"

extern __declspec(thread) int tls_123f4;
extern __declspec(thread) int tls_123f8;
extern __declspec(thread) int tls_123fc;
extern __declspec(thread) int tls_12400;
extern __declspec(thread) int tls_12418;
extern __declspec(thread) void *tls_dd24;
extern __declspec(thread) int tls_dcd4;
extern __declspec(thread) int tls_dcd8;
extern __declspec(thread) int tls_dcdc;
extern __declspec(thread) int tls_dce0;
extern __declspec(thread) void *tls_850;

extern int FWvmAmbientManaged;
extern int NoCodeGenPass;
extern int RTC_GZFlag;

void __fastcall WvmMdInitEntry()
{
    if (tls_123f4 != 0) {
        if (tls_123f8 == 0)
            tls_123f4 = 0;
        else {
            tls_123f4 = 1;
            tls_123fc = 0;
        }
        return;
    }
    tls_12400 = FWvmAmbientManaged;
    unsigned *state = (unsigned *)tls_dd24;
    if (state[8] & 0x1000000) {
        if (tls_123f8 == 0) {
            tls_123f4 = 0;
            tls_123fc = 1;
        } else {
            tls_123f4 = 1;
            tls_123fc = 0;
        }
        state = (unsigned *)tls_dd24;
        state[8] &= ~0x1000000u;
        state = (unsigned *)tls_dd24;
        state[8] |= 0x800000;
    } else if (state[8] & 0x800000) {
        if (tls_123f8 == 0) {
            tls_123f4 = 0;
            tls_123fc = 1;
        } else {
            tls_123f4 = 1;
            tls_123fc = 0;
        }
        state = (unsigned *)tls_dd24;
        state[8] &= ~0x1000000u;
        state = (unsigned *)tls_dd24;
        state[8] |= 0x800000;
        if (NoCodeGenPass == 0) {
            state = (unsigned *)tls_dd24;
            state[8] |= 0x1000000;
        }
    } else if (((unsigned char *)tls_850)[0x398] & 2) {
        if (((unsigned char *)tls_850)[0x398] & 1)
            if (tls_123f8 == 0) {
                tls_123f4 = 0;
                tls_123fc = 1;
            } else {
                tls_123f4 = 1;
                tls_123fc = 0;
            }
    }
    tls_dce0 = 0;
    tls_dcdc = 0;
    tls_dcd8 = 0;
    RTC_GZFlag = 0;
    tls_dcd4 = 0;
}
