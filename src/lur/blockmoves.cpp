// Checks whether any queued block-move candidate is valid for the given loop.
struct tagLOOP;
class Tuple;

struct BlockMoveCandidate {
    Tuple *tuple;             // 0x00
    int pad_04;               // 0x04
    BlockMoveCandidate *next; // 0x08
};

int __fastcall LurBlockCandidateValid(Tuple *t, tagLOOP *loop);
extern __declspec(thread) BlockMoveCandidate *tls_efc4;

// @ 0x10178380 forced 0,1,4,6,2,3,5; reg t170 eax; frame align pad
int __fastcall LurGenerateBlockMoves(tagLOOP *loop)
{
    while (tls_efc4) {
        if (LurBlockCandidateValid(tls_efc4->tuple, loop))
            return 1;
        tls_efc4 = tls_efc4->next;
    }
    return 0;
}
