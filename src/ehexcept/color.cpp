// Which register-colouring pass to run; the new one keeps a per-thread snapshot.
class ValidateNoWorkerWrite { };

template <class T, class V> class AccessControlled {
    T value;
public:
    operator T() const { return value; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> UseNewColor;

struct tagFUNC;

struct ColorState {
    void *snapshot;
    int field_4[2];
    int noSnapshot;
};
extern __declspec(thread) int tls_da24;
extern __declspec(thread) ColorState tls_dcf4;

void __fastcall RegSimpleAssignBody(tagFUNC *);
void __fastcall NColor(tagFUNC *);

// @ 0x10225010 forced shrinkwrap off
void __fastcall EhgColor(tagFUNC *func)
{
    if (!UseNewColor) {
        RegSimpleAssignBody(func);
    } else {
        void *saved = tls_dcf4.snapshot;
        tls_dcf4.noSnapshot = 1;
        tls_dcf4.snapshot = 0;
        NColor(func);
        tls_dcf4.noSnapshot = (saved == 0);
        tls_dcf4.snapshot = saved;
    }
    tls_da24 = 1;
}
