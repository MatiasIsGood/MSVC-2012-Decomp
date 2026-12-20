// build: /EHs-c-
struct tagSYMBOL;
class rwlock {
public:
    void Release();
};
extern rwlock *global_symtab_lock;
class AutoWriteLock {
    rwlock *lock;
    bool held;
public:
    AutoWriteLock(rwlock *, char *, int);
    ~AutoWriteLock() { if (held) lock->Release(); }
};

tagSYMBOL *MscCreateSpecialSSEConstant(char *const, int, int, unsigned char, unsigned char);

template<class T, rwlock *&Lock, class Init> class SingletonPtr {
    volatile T value;
public:
    operator T();

    // Fill each lane, then replace its high byte to set or clear the sign bit.
    __forceinline T mask(int size, int lane, unsigned char fill, unsigned char high)
    {
        if (!value) {
            AutoWriteLock guard(Lock, 0, 0);
            if (!value)
                value = MscCreateSpecialSSEConstant(0, size, lane, fill, high);
        }
        return value;
    }
};

class InitSSEConstantAbsDoubleMask256;
class InitSSEConstantAbsFloatMask256;
class InitSSEConstantAllOnesMask256;
class InitSSEConstantAllOnesMask;
class InitSSEConstantNegDoubleMask256;
class InitSSEConstantNegFloatMask256;

extern SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantAbsDoubleMask256> SSEAbsDoubleMask256;
extern SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantAbsFloatMask256> SSEAbsFloatMask256;
extern SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantAllOnesMask256> SSEAllOnesMask256;
extern SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantAllOnesMask> SSEAllOnesMask;
extern SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantNegDoubleMask256> MscSSENegDoubleMask256;
extern SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantNegFloatMask256> MscSSENegFloatMask256;

// @ 0x101d5320 forced conv ??0AutoWriteLock@@QAE@PAVrwlock@@PADH@Z dead=2,3; conv ?MscCreateSpecialSSEConstant@@YIPAUtagSYMBOL@@QADHHEE@Z dead=0
template<> SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantAbsDoubleMask256>::operator tagSYMBOL *()
{
    return SSEAbsDoubleMask256.mask(32, 8, 0xff, 0x7f);
}

// @ 0x101d5380 forced conv ??0AutoWriteLock@@QAE@PAVrwlock@@PADH@Z dead=2,3; conv ?MscCreateSpecialSSEConstant@@YIPAUtagSYMBOL@@QADHHEE@Z dead=0
template<> SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantAbsFloatMask256>::operator tagSYMBOL *()
{
    return SSEAbsFloatMask256.mask(32, 4, 0xff, 0x7f);
}

// @ 0x101d53e0 forced conv ??0AutoWriteLock@@QAE@PAVrwlock@@PADH@Z dead=2,3; conv ?MscCreateSpecialSSEConstant@@YIPAUtagSYMBOL@@QADHHEE@Z dead=0
template<> SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantAllOnesMask256>::operator tagSYMBOL *()
{
    return SSEAllOnesMask256.mask(32, 8, 0xff, 0xff);
}

// @ 0x101d5440 forced conv ??0AutoWriteLock@@QAE@PAVrwlock@@PADH@Z dead=2,3; conv ?MscCreateSpecialSSEConstant@@YIPAUtagSYMBOL@@QADHHEE@Z dead=0
template<> SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantAllOnesMask>::operator tagSYMBOL *()
{
    return SSEAllOnesMask.mask(16, 8, 0xff, 0xff);
}

// @ 0x101d54a0 forced conv ??0AutoWriteLock@@QAE@PAVrwlock@@PADH@Z dead=2,3; conv ?MscCreateSpecialSSEConstant@@YIPAUtagSYMBOL@@QADHHEE@Z dead=0
template<> SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantNegDoubleMask256>::operator tagSYMBOL *()
{
    return MscSSENegDoubleMask256.mask(32, 8, 0, 0x80);
}

// @ 0x101d5500 forced conv ??0AutoWriteLock@@QAE@PAVrwlock@@PADH@Z dead=2,3; conv ?MscCreateSpecialSSEConstant@@YIPAUtagSYMBOL@@QADHHEE@Z dead=0
template<> SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantNegFloatMask256>::operator tagSYMBOL *()
{
    return MscSSENegFloatMask256.mask(32, 4, 0, 0x80);
}
