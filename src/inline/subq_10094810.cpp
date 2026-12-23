// std::_Iterator_base12::_Adopt from <xutility>, inline.obj.
// At _ITERATOR_DEBUG_LEVEL == 1: the parent branch is a bare _Myproxy assignment,
// and the null-parent branch keeps only the _Lockit (std::_Orphan_me body is empty).
namespace std {

struct _Container_base12;
struct _Iterator_base12;

struct _Container_proxy {
    _Container_base12 *_Mycont;
    _Iterator_base12 *_Myfirstiter;
};

struct _Container_base12 {
    _Container_proxy *_Myproxy;
};

class _Iterator_base12 {
public:
    _Container_proxy *_Myproxy;
    _Iterator_base12 *_Mynextiter;
    void _Adopt(const _Container_base12 *_Parent);
    void _Orphan_me() {}
};

class _Lockit {
public:
    __declspec(dllimport) _Lockit(int);
    __declspec(dllimport) ~_Lockit();
private:
    int _Locktype;
};

// @ 0x10094810 forced 0,1,3/2
void _Iterator_base12::_Adopt(const _Container_base12 *_Parent)
{
    if (_Parent != 0) {
        _Myproxy = _Parent->_Myproxy;
    } else {
        _Lockit _Lock(3); // _LOCK_DEBUG
        _Orphan_me();
    }
}

}
