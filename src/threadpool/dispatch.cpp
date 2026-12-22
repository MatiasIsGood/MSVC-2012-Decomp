// build: /GS
#include "worker_lifetime.h"
#include <excpt.h>

extern "C" {
__declspec(dllimport) int __stdcall SetEvent(void *);
__declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void *, unsigned long);
__declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
}
template<class T> class InterlockedCounter { public: volatile T value; };
extern InterlockedCounter<long> Nerrors;
__declspec(noreturn) void HardTerminate();
void WorkerThreadMain(ThreadPool::Thread *);

// @ 0x101aa700 open 80% other: layout 0,1,3,2/4,5,6,7,8 leaves the SEH table pointing at a local filter rather than the separate sub_102bde47
unsigned ThreadPool::Thread::Main()
{
    __try {
        for (;;) {
            if (WaitForSingleObject(ready, ~0ul))
                HardTerminate();
            work(this);
            SetEvent(finished);
        }
    } __except (owner->ExceptionFilter(*this, GetExceptionInformation())) {
        if (GetCurrentThreadId() == (unsigned long)owner->exceptionThread)
            exit(Nerrors.value);
        return Nerrors.value;
    }
}

// @ 0x100f2a30 forced 0,2,6,3,4,5,7,1; frame align pad; reg requested edi; reg p esi
void ThreadPool::CreateWorkers(void (__fastcall *)(Thread *), unsigned requested)
{
    if (requested >= 64)
        requested = 63;
    SetThreadCount(requested);
    typedef std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<Thread *> > > Iterator;
    Iterator end = { threads.last };
    for (Thread **p = threads.first; ; ++p) {
        Iterator it = { p };
        if (!(it != end))
            break;
        Thread *thread = *p;
        if (thread->index < requested) {
            thread->work = WorkerThreadMain;
            SetEvent(thread->ready);
        }
    }
}
