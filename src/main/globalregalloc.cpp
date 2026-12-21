struct tagFUNC;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };

extern volatile long AbortInProgress;
extern "C" void __fastcall ExitPass(unsigned long);
extern __declspec(thread) int tls_dcbc;
extern AccessControlled<int, ValidateNoWorkerWrite> UseNewColor;
extern __declspec(thread) int tls_dd08, tls_1073c;
extern __declspec(thread) unsigned char tls_f6d8;

void __fastcall FgEarlyTailDup(tagFUNC *);
void __fastcall Globregs(tagFUNC *);
void __fastcall NColor(tagFUNC *);
void __fastcall Color(tagFUNC *);

// @ 0x1016a620 forced 0,1,2,4,5,6,8,9,10,12,16,17,3,7,11/13,14,15
void __fastcall dop2_GlobalRegAlloc(tagFUNC *func)
{
    if (tls_dd08 && tls_1073c != 1) {
        if (AbortInProgress)
            ExitPass(0x80);
        tls_dcbc = 0;
        FgEarlyTailDup(func);
        tls_dcbc = 0;
    }
    if (!tls_f6d8) {
        if (AbortInProgress)
            ExitPass(0x80);
        tls_dcbc = 0;
        Globregs(func);
        tls_dcbc = 0;
    }
    if (!tls_f6d8) {
        if (UseNewColor.value) {
            if (AbortInProgress)
                ExitPass(0x80);
            tls_dcbc = 0;
            NColor(func);
            tls_dcbc = 0;
        } else {
            if (AbortInProgress)
                ExitPass(0x80);
            tls_dcbc = 0;
            Color(func);
            tls_dcbc = 0;
        }
    }
}
