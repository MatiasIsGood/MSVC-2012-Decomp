#include <intrin.h>
struct tagSYMBOL;
class NoValidation;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<volatile long, NoValidation> RtcInitEmitted;
extern tagSYMBOL *g_103e79bc, *g_103e79c0;
void RtcEmitSymb(const char *, char *, tagSYMBOL *);

// @ 0x1018de60 forced 0,2,4,1,3; shrinkwrap off; speed off
void RtcEmitInitialization()
{
    if (!(_InterlockedOr(&RtcInitEmitted.value, 1) & 1))
        RtcEmitSymb("_RTC_InitBase", ".rtc$IMZ", g_103e79bc);
    if (!(_InterlockedOr(&RtcInitEmitted.value, 16) & 16))
        RtcEmitSymb("_RTC_Shutdown", ".rtc$TMZ", g_103e79c0);
}
