// `T get() const` called in its class template's own members, T bound to a class: the replay lays a slot for the call's
// result - discarded, in a loop's body, kept in a local, returned - and the frame made from the read
// lays the same; bound to a scalar there is no slot.
#include <cstdio>
struct Pt { int x, y; };
struct Big { long w[5]; int n; };
int see(const Pt &p) { return p.x + p.y; }
int see(const Big &b) { return b.n; }
int see(int k) { return k; }
template <class T> struct Box {
    T v;
    T get() const { return v; }
    int drop() const { get(); return 1; }
    int twice() const { get(); get(); return 2; }
    int loop(int n) const { int k = 0; while (k < n) { get(); k++; } return k; }
    int init() const { T t = get(); return see(t); }
    T back() const { return get(); }
};
int main() {
    Box<Pt> p = { { 3, 4 } };
    Box<Big> g = { { { 0 }, 9 } };
    Box<int> i = { 5 };
    std::printf("%d %d %d %d %d\n", p.drop(), p.twice(), p.loop(3), p.init(), see(p.back()));
    std::printf("%d %d %d %d %d\n", g.drop(), g.twice(), g.loop(2), g.init(), see(g.back()));
    std::printf("%d %d %d %d %d\n", i.drop(), i.twice(), i.loop(4), i.init(), i.back());
    return 0;
}
