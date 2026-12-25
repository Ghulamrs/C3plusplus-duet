#include <cstdio>

struct Link { Link *next; int weight; };
template <class T> struct Item : Link { T v; T *spare; };

template <class T> struct Chain {
    Item<T> head, tail;
    static T &value(Link *n) { return static_cast<Item<T> *>(n)->v; }
    static const T &seen(const Link *n) { return static_cast<const Item<T> *>(n)->v; }
    static T *&spare(Link *n) { return static_cast<Item<T> *>(n)->spare; }
    static int &weight(Link *n) { return n->weight; }
    static void link(Link *a, Link *b) { a->next = b; weight(a) = 1; weight(b) = 2; }
    static T twice(Link *n) { return value(n) + value(n); }
    void set(T a, T b) {
        link(&head, &tail);
        value(&head) = a;
        value(&tail) = b;
        spare(&head) = &value(&tail);
    }
    T total() {
        value(&head) += 1;
        ++value(&tail);
        return value(&head) + seen(&tail) + *spare(&head) + static_cast<T>(weight(head.next));
    }
    T through() const { return seen(&head) * seen(&tail); }
};

int main() {
    Chain<int> c;
    Chain<long> d;
    c.set(3, 4);
    d.set(30L, 40L);
    const int ct = c.total();
    const long dt = d.total();
    std::printf("%d %ld\n", ct, dt);
    std::printf("%d %ld %d %ld\n", c.through(), d.through(), Chain<int>::twice(&c.head), Chain<long>::twice(&d.tail));
    return 0;
}
