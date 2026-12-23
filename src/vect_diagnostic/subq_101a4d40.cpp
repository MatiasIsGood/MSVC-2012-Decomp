// vect_diagnostic.obj: print the vectorizer's collected diagnostics.
struct tagFUNC {
    void *symbol;   // 0x00
};

// The list of queued messages, as the class constructor lays it out.
struct ListNode {
    ListNode *next;         // 0x00
    ListNode *prev;         // 0x04
    unsigned short *value;  // 0x08
};
struct MessageList {
    ListNode *head;         // 0x00
    unsigned size;          // 0x04
    ListNode *begin() const { return head->next; }
    ListNode *end() const { return head; }
};

class rwlock {
public:
    void Release();
};
class AutoWriteLock {
public:
    rwlock *lock;           // 0x00
    bool held;              // 0x04
    AutoWriteLock(rwlock *, char *, int);
    ~AutoWriteLock() { if (held) lock->Release(); }
};

class VectorizerDiagnosticManager {
public:
    MessageList messages;   // 0x00
    tagFUNC *fn;            // 0x08
    unsigned field_c;       // 0x0c
    unsigned enabled;       // 0x10

    void EmitAllDiagnostics();
};

extern rwlock *DbLogOutputLock;
extern unsigned short *g_1002d3ec;
unsigned short *__fastcall __NMSG_TEXT(unsigned);
int und_namew(void *, int);
int __cdecl dbprintw(unsigned short *const, ...);
void __fastcall dbprint_flush();

// @ 0x101a4d40 open 78%
void VectorizerDiagnosticManager::EmitAllDiagnostics()
{
    if (field_c == 0 && enabled == 0)
        return;
    AutoWriteLock guard(DbLogOutputLock, 0, 0);
    if (messages.size != 0)
        dbprintw(g_1002d3ec, __NMSG_TEXT(0x11d), und_namew(fn->symbol, 1));
    for (ListNode *n = messages.begin(); n != messages.end(); n = n->next)
        dbprintw(n->value);
    dbprint_flush();
}
