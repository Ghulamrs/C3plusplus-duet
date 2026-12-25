// `last = e.second;` and `e.second = last;` in a class template's member: a class-typed data member of a class over the
// parameters assigned to or from the class's own member by name - by its bytes, or by the operator= its class declares.
#include <cstdio>
int copies = 0;
struct Pt { int x, y; };
struct Op { int k; Op() : k(0) {} Op &operator=(const Op &o) { k = o.k + 100; copies++; return *this; } };
struct Big { long w[7]; };
template <class A, class B> struct Pair { A first; B second; };
template <class K, class V> struct Slot {
    typedef Pair<const K, V> value_type;
    V last;
    K key;
    int used;
    int put(const value_type &e) { last = e.second; return used++; }
    void take(value_type &e) { last = e.second; e.second = last; }
    void both(const Pair<K, V> &e) { key = e.first; last = e.second; }
    void ptr(const value_type *e) { last = e->second; }
    void self(const Slot &o) { last = o.last; key = o.key; }
    void chain(const value_type &e) { last = e.second; last = e.second; }
};
int main() {
    Slot<int, Pt> a = { { 0, 0 }, 0, 0 }; Pair<const int, Pt> pa = { 1, { 3, 4 } }; Pair<int, Pt> qa = { 2, { 5, 6 } };
    a.put(pa); std::printf("%d %d %d\n", a.last.x, a.last.y, a.used);
    a.both(qa); a.ptr(&pa); a.take(pa); a.chain(pa); std::printf("%d %d %d\n", a.last.x, a.key, pa.second.y);
    Slot<Pt, Op> b; b.used = 0; Pair<const Pt, Op> pb = { { 1, 2 }, Op() }; pb.second.k = 7; Pair<Pt, Op> qb; qb.first.x = 9; qb.first.y = 8; qb.second.k = 1;
    b.put(pb); b.both(qb); b.ptr(&pb); b.take(pb); b.chain(pb); Slot<Pt, Op> c; c.self(b);
    std::printf("%d %d %d %d %d\n", b.last.k, b.key.x, pb.second.k, c.last.k, copies);
    Slot<long, Big> g; Pair<const long, Big> pg = { 5, { { 0 } } }; for (int i = 0; i < 7; i++) pg.second.w[i] = i * 3; g.used = 0; g.put(pg); g.chain(pg);

    std::printf("%ld %d\n", g.last.w[6], copies);
    return 0;
}
