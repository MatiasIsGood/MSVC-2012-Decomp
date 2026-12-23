
// @ 0x101a4d40 open 73%
// VectorizerDiagnosticManager::EmitAllDiagnostics(): dumps the vectorizer diagnostic
// list under the debug-output lock (see the listing).
struct rwlock;
struct tagSYM;
extern rwlock *DbLogOutputLock;
extern wchar_t *g_1002d3ec;

class AutoWriteLock {
public:
    AutoWriteLock(rwlock *, char *, int);
    ~AutoWriteLock();
};
wchar_t *__NMSG_TEXT(int);
wchar_t *und_namew(tagSYM *, int);
void dbprintw(const wchar_t *, ...);
void dbprint_flush();
void Release(rwlock *);

struct DiagNode {
    DiagNode *next;     // +0
    int field_4;        // +4
    wchar_t *text;      // +8
};
class VectorizerDiagnosticManager {
    DiagNode *head;     // +0
    int field_4;        // +4
    tagSYM **field_8;   // +8
    int field_c;        // +0xc
    int field_10;       // +0x10
public:
    void EmitAllDiagnostics();
};

void VectorizerDiagnosticManager::EmitAllDiagnostics()
{
    if (field_c == 0 && field_10 == 0)
        return;
    AutoWriteLock lock(DbLogOutputLock, 0, 0);
    if (field_4 != 0) {
        wchar_t *msg = __NMSG_TEXT(0x11d);
        dbprintw(g_1002d3ec, msg, und_namew(*field_8, 1));
    }
    for (DiagNode *n = head->next; n != head; n = n->next)
        dbprintw(n->text);
    dbprint_flush();
}
