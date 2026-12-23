// build: ltcg
// Scalar deleting destructors of CEnumExternalFilenames and CLinkData (utccom.obj),
// made by these `delete` expressions.
extern "C" __declspec(dllimport) void __cdecl free(void *);

struct CEnumExternalFilenames {
    void *buffer;
    char field_4[12];
    ~CEnumExternalFilenames() { free(buffer); }
    static void operator delete(void *);
};

struct CLinkData {
    char field_0[16];
    ~CLinkData();
    static void operator delete(void *);
};

// @ 0x101946e0 exact
void DeleteEnumExternalFilenames(CEnumExternalFilenames *p) { delete p; }

// @ 0x101b1f60 exact
void DeleteLinkData(CLinkData *p) { delete p; }
