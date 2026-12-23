// @ 0x10179940 open 0%
// Avoids store-forwarding stalls when scheduling a function's instructions (misc.obj).
struct tagFUNC;

bool __fastcall MscAvoidStoreForwardStalls(tagFUNC *f)
{
    return f != 0;
}
