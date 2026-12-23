// @ 0x1011f0b0 open 1% partial: prologue and the first two symbol checks only
struct tagSYMBOL;

struct initil {
    char field_0[0x4c];
    unsigned char field_4c;             // 0x4c
    char field_4d[1];
    void *field_4e;                     // 0x4e
};

extern int g_103e6fdc;
extern void *global_symtab_lock;
extern "C" unsigned long __stdcall GetCurrentThreadId();
extern "C" void __stdcall AcquireSRWLockShared(void *);

long __fastcall coff_initrec(initil *rec, tagSYMBOL *a, tagSYMBOL *b, int flags)
{
    char done = 0;
    if (rec->field_4c != 0x1d) {
        void *p = rec->field_4e;
        if (p == 0)
            return 0;
        int *lock = (int *)global_symtab_lock;
        unsigned id = GetCurrentThreadId();
        if (lock[1] >= 0)
            AcquireSRWLockShared(lock);
        (void)id;
    }
    return done;
}
