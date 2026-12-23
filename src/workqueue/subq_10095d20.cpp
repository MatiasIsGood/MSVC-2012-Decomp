// @ 0x10095d20 forced 0,1,3,4,2
// std::deque<tagSYMBOL *, UTCPoolAllocator<48, tagSYMBOL *> >::pop_front from workqueue.obj.
// Only the parts of std::deque this member reaches are declared (as in dequeue.cpp);
// the pool allocator's destroy is a no-op, so only the size/offset bookkeeping remains.
struct tagSYMBOL;

template<int N, class T> class UTCPoolAllocator {
    };

namespace std {

struct _Container_base12 {
    void *proxy;
    };

template<class T, class A> class deque : public _Container_base12 {
public:
    void *map;
    unsigned mapSize, offset, size;
    void pop_front();
    };

template<class T, class A>
void deque<T, A>::pop_front()
{
    if (size != 0)
        {
        if (--size == 0)
            offset = 0;
        else
            ++offset;
        }
    }

template void deque<tagSYMBOL *, UTCPoolAllocator<48, tagSYMBOL *> >::pop_front();

}
