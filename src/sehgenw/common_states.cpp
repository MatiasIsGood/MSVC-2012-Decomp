#include <string.h>

struct tagFUNC {
    char field_0[0xe4];
    unsigned flags;
};
struct CommonState {
    CommonState *next;
    int state, last;
};
extern __declspec(thread) CommonState *tls_12988, *tls_1298c;
extern __declspec(thread) int tls_12990;
// Volatile on the last reset and following load keeps each TLS group in order.
extern __declspec(thread) int tls_12424, tls_12420, tls_12998;
extern __declspec(thread) volatile int tls_1241c, tls_dd48, tls_db2c;
extern __declspec(thread) void *tls_1299c, *volatile tls_129a0;
extern __declspec(thread) int *volatile tls_12994;
extern __declspec(thread) tagFUNC *volatile tls_dccc;
char *getmem(unsigned, unsigned);

static __forceinline int NewState()
{
    ++tls_12990;
    return tls_12990;
}

// @ 0x10183de0 forced 0,1,3,4,5,2; copyprop L11#1 off; order 2 3 < 4
int ComEHStatePush()
{
    CommonState *entry = tls_12988;
    if (entry)
        tls_12988 = entry->next;
    else
        entry = (CommonState *)getmem(8, sizeof(CommonState));
    entry->next = tls_1298c;
    tls_1298c = entry;
    int state = NewState();
    CommonState *top = tls_1298c;
    top->state = state;
    for (; entry; entry = entry->next)
        entry->last = tls_12990;
    return tls_12990;
}

// @ 0x100f1050 forced 0,2,1
void WvmEHLoInit()
{
    tls_12424 = 0;
    tls_12420 = 0;
    tls_1241c = 0;
    tls_12998 = tls_dd48;
    tls_1299c = 0;
    tls_129a0 = 0;
    if (tls_dccc->flags & 0xa00000) {
        int *table = (int *)getmem(0, tls_db2c * sizeof(int));
        tls_12994 = table;
        memset(table, 0, tls_db2c * sizeof(int));
    }
}
