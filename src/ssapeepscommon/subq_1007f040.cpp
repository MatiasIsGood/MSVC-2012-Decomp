// SSA peephole for add-immediate patterns: retargets or hoists an immediate add.

class Tuple;
struct tagInterf;

extern __declspec(thread) int tls_index;
extern __declspec(thread) char tls_0[];

struct tagInterf {
    char field_0[4];
};

tagInterf *__fastcall FindDstRegInterf(Tuple *t, tagInterf *interf);

// @ 0x1007f040 open 1% partial: only the FindDstRegInterf probe at the entry is reconstructed; the 3235-byte peephole body is not 1%
int __fastcall PpSsaAddImmed(Tuple *t, Tuple **out)
{
    tagInterf *found = FindDstRegInterf(t, (tagInterf *)(tls_0 + 0x113f4 + 0x89e4));

    if (found == 0)
        return 0;
    *out = t;
    return 1;
}
