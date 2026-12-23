// build: ltcg
// @ 0x1022aaa0 exact
// std::_Buf<char>::scalar deleting destructor, from <regex>. The destructor
// frees the character buffer (_Chrs at +8); LTCG specializes the deleting
// dtor for flag 1, so the delete-flag test is gone. The class is declared here
// with its real mangled name; its class-specific operator delete forwards to
// the CRT's imported operator delete so the deleting dtor calls the IAT slot.
#pragma warning(disable: 4483)
#include <cstdlib>

extern "C" __declspec(dllimport) void __cdecl __identifier("??3@YAXPAX@Z")(void *);

namespace std {

template<class _Elem>
struct _Buf
{	// character buffer
	_Buf()
		: _Sz(0), _Nchrs(0), _Chrs(0)
		{	// construct
		}

	~_Buf() _NOEXCEPT
		{	// destroy
		free(_Chrs);
		}

	__forceinline static void __cdecl operator delete(void *_Ptr)
		{
		__identifier("??3@YAXPAX@Z")(_Ptr);
		}

	unsigned int _Sz;
	unsigned int _Nchrs;
	_Elem *_Chrs;
};

}

void subq_1022aaa0_probe(std::_Buf<char> *_Ptr)
{
	delete _Ptr;
}
