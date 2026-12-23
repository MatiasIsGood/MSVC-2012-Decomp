// @ 0x10229cc0 exact
// std::collate<char>::collate(const _Locinfo &, size_t) from p2dpc.obj.
// The original is the LTCG-specialized ctor: reference count folded to 0 and
// _Locinfo::_Getcoll kept out of line (its _Collvec returned through a
// hidden pointer).
// build: /Ob0 /EHs-c-

struct _Collvec {
    unsigned int _Page;
    wchar_t *_LocaleName;
};

namespace std {

class locale {
public:
    class facet {
    protected:
        __declspec(dllimport) explicit facet(size_t _Refs = 0);
        virtual ~facet();

    private:
        size_t _Myrefs;
    };
};

class _Locinfo {
public:
    typedef ::_Collvec _Collvec;
    __declspec(dllimport) _Collvec _Getcoll() const;
};

template <class _Elem> class collate : public locale::facet {
public:
    collate(const _Locinfo &, size_t);
    virtual int do_compare(const _Elem *, const _Elem *, const _Elem *,
        const _Elem *) const;
    virtual ~collate();

private:
    _Locinfo::_Collvec _Coll;
};

template <> collate<char>::collate(const _Locinfo &_Lobj, size_t)
    : locale::facet(0)
{
    _Coll = _Lobj._Getcoll();
}

template <> collate<char>::~collate() {}

template <>
int collate<char>::do_compare(const char *, const char *, const char *,
    const char *) const
{
    return 0;
}

}
