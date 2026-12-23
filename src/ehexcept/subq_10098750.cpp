// @ 0x10098750 open 77% layout: profile-moved cold blocks (0x102d2d2f) and the pass-2 list surgery differ; pass-1 merge walk matches; TLS state pointer still folds
// Exception destructor list analysis (ehexcept.obj): filters the destructor-state list down to the entries
// that are really on the exception state stack and returns the re-linked list, innermost state first.
struct _eh_info {
    _eh_info *hashNext;
    _eh_info *next;
    _eh_info *stackNext;
    _eh_info *original;
};

struct _eh_list {
    _eh_list *next;
    _eh_list *prev;
    _eh_list *tail;
    _eh_info *info;
};

// The thread's compiler state starts at TLS offset 8; EH_Stack is at +0xdb38 in it.
struct EhTlsState {
    char field_0[0xdb38];
    _eh_info *stack;
};
extern __declspec(thread) char tls_0[8];
extern __declspec(thread) EhTlsState tls_8;

static __forceinline _eh_info *Canonical(_eh_info *info)
{
    return info->original ? info->original : info;
}

_eh_list *__fastcall analyze_dtorlist(_eh_list *list, int count)
{
    _eh_list *head = list;
    _eh_list *n;
    _eh_info *s;

    // pass 1: drop the entries whose state is not on the stack at all
    {
        EhTlsState *state = &tls_8;
        __assume(state != 0);
        s = 0;
        for (n = list; n; n = n->next) {
            if (!s)
                s = state->stack;
            while (s && n->info != Canonical(s))
                s = s->stackNext;
            if (!s) {
                if (n->prev)
                    n->prev->next = n->next;
                else
                    head = n->next;
                if (n->next)
                    n->next->prev = n->prev;
                else if (head)
                    head->tail = n->prev;
                count--;
            }
        }
    }
    // pass 2: re-order the survivors by stack order, innermost state first
    if (head) {
        EhTlsState *state = &tls_8;
        __assume(state != 0);
        _eh_list *out = 0;
        _eh_list *tail = 0;
        for (s = state->stack; s && count; s = s->stackNext) {
            for (n = head; n; n = n->next) {
                if (n->info == Canonical(s)) {
                    if (n->prev)
                        n->prev->next = n->next;
                    else
                        head = n->next;
                    if (n->next)
                        n->next->prev = n->prev;
                    else if (head)
                        head->tail = n->prev;
                    if (out) {
                        tail->next = n;
                        n->prev = tail;
                    } else
                        out = n;
                    out->tail = n;
                    tail = n;
                    count--;
                    break;
                }
            }
        }
        tail->next = 0;
        out->prev = 0;
        return out;
    }
    return 0;
}

