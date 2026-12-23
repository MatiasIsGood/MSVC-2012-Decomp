// Gives an exception-handling state record its number, enters it in the hash table and pushes it on the state stack.
struct _eh_info {
    _eh_info *hashNext;
    int field_4;
    _eh_info *stackNext;
    int field_c;
    unsigned flags;
    int state, previous;
};
struct ThreadState {
    char field_0[0xdb2c];
    int depth;
    char field_db30[0x10];
    _eh_info *top;
    char field_db44[0xc];
    _eh_info *buckets[32];
};
extern __declspec(thread) ThreadState tls_0;

// @ 0x10098370 forced counts entry=1000 fill; speed off
void ehstate_push(_eh_info *info)
{
    int state = tls_0.depth++;
    info->state = state;
    info->previous = tls_0.top ? tls_0.top->state : -1;
    // Spell out the remainder to retain the sign extension before division.
    _eh_info **bucket = &tls_0.buckets[state % 32];
    info->hashNext = *bucket;
    *bucket = info;
    info->stackNext = tls_0.top;
    tls_0.top = info;
}
