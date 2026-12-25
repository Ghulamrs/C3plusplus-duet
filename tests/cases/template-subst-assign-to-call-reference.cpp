// `slot(k) = v;` in a class template's member: the lvalue a member call through `this` returns, of a class over the
// parameters, assigned from a reference, a local, `*p` or the class's own member - by its bytes, or by its class's operator=.
#include <cstdio>
static int copies = 0;
struct Pt { int x, y; };
struct Op { int k; Op() : k(0) {} Op &operator=(const Op &o) { k = o.k + 100; copies++; return *this; } };
struct Big { long w[7]; };
template <class T> struct Ring {
    T items[4];
    T spare;
    int at;
    T &slot(int k) { return items[k & 3]; }
    const T &peek(int k) const { return items[k & 3]; }
    T &other() { return spare; }
    void put(int k, const T &v) { slot(k) = v; }
    T &push(const T &v) { slot(at) = v; at++; return slot(at - 1); }
    void keep(int k) { T t = spare; slot(k) = t; other() = t; }
    void from(T *p) { slot(0) = *p; other() = *p; }
    int twice(const T &v) { slot(1) = v; slot(2) = v; return at; }
};
int main() {
    Ring<Pt> a; a.at = 0; Pt p = { 3, 4 };
    a.put(1, p); a.push(p).x = 7; a.from(&p); a.keep(1); a.twice(p);
    std::printf("%d %d %d %d %d\n", a.items[1].y, a.items[0].x, a.spare.x, a.items[2].y, a.at);
    Ring<Op> b; b.at = 2; Op o; o.k = 5;
    b.put(1, o); b.push(o).k += 1; b.from(&o); b.keep(1); b.twice(o);
    std::printf("%d %d %d %d %d\n", b.items[1].k, b.items[2].k, b.spare.k, b.items[0].k, copies);
    Ring<Big> g; g.at = 3; Big big; for (int i = 0; i < 7; i++) big.w[i] = 10 * i;
    g.put(0, big); g.push(big).w[2] = 21; g.from(&big); g.keep(3); g.twice(big);
    std::printf("%ld %ld %ld %ld\n", g.items[0].w[6], g.items[3].w[2], g.spare.w[5], g.items[2].w[1]);
    return 0;
}
