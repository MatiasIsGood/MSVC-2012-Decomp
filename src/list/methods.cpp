// Member functions of LISTER_BUFFER.
#include "fleet/list_s050.h"

// The append(const char *) overload is instantiated out of line in the original,
// so the call carries only the pointer (no strlen in this function).
template <> __declspec(noinline) ListerString &ListerString::append(const char *);
template <> __declspec(noinline) void ListerString::resize(size_t);
template <> __declspec(noinline) void ListerString::shrink_to_fit();

// @ 0x101ce410 exact
int LISTER_BUFFER::Append(char *s)
{
    size_t before = text.size();
    text.append(s);
    return text.size() - before;
}

// @ 0x101d0a50 exact
void LISTER_BUFFER::Print(_iobuf *f) const
{
    fputs(text.c_str(), f);
}

// Referencing the methods keeps them in the object with function-level linking.
void Print_use(LISTER_BUFFER *p, _iobuf *f) { p->Print(f); }
void Append_use(LISTER_BUFFER *p, char *s) { p->Append(s); }

// @ 0x101ce430 forced shrinkwrap off; conv ??0AutoWriteLock@@QAE@PAVrwlock@@PADH@Z dead=2,3
void LISTER_BUFFER::Close()
{
    AutoWriteLock lock(ListingBufferSpillLock, 0, 0);
    TotalListingBufferByteCount += text.size();
    field_1c = 1;
    if (lock.locked) lock.m_lock->Release();
}
void Close_use(LISTER_BUFFER *p) { p->Close(); }

// @ 0x101d0ac0 open frame: the original has one extra push ecx before the length is stored
void LISTER_BUFFER::Spill()
{
    if (spilled) return;
    Print((_iobuf *)ListingBufferSpillFile);
    length = text.size();
    filepos = ListingBufferSpillFileOffset;
    ListingBufferSpillFileOffset += length;
    text.resize(0);
    text.shrink_to_fit();
    spilled = 1;
}
void Spill_use(LISTER_BUFFER *p) { p->Spill(); }
