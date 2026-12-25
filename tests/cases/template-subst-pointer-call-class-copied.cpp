// A call through a pointer to function under a binding whose parameter is a class by value no bytes copy: an lvalue copied by
// its copy constructor, a forwarded one moved by its move constructor, each destroyed after the call.
#include <cstdio>
#include <utility>

static int live = 0, copies = 0, moves = 0;
struct Counted {
    int v;
    explicit Counted(int x) : v(x) { live++; }
    Counted(const Counted &o) : v(o.v) { live++; copies++; }
    Counted(Counted &&o) : v(o.v) { o.v = -1; live++; moves++; }
    ~Counted() { live--; }
};
struct CopyOnly {
    int v;
    explicit CopyOnly(int x) : v(x) {}
    CopyOnly(const CopyOnly &o) : v(o.v + 1000) {}
    ~CopyOnly() { live += 0; }
};
struct Shape {
    int sides;
    virtual int area() const { return sides * 10; }
};
struct Square : Shape {
    int area() const { return sides * 100; }
};

static int take(Counted c) { return c.v + (live >= 2) * 100; }
static int two(Counted a, int k, Counted b) { return a.v * k + b.v; }
static int only(CopyOnly c) { return c.v; }
static int sliced(Shape s) { return s.area(); }
static void sink(Counted c) { copies += c.v * 0; }
static void duo(Counted c, int k) { copies += (c.v + k) * 0; }

template <class T> struct Slot {
    int (*f)(T);
    int run(const T &t) const { return f(t); }
    int twice(T &t) const { return f(t) + (*f)(t); }
    int local(T &t) const { int (*g)(T) = f; return g(t); }
};
template <class... A> struct Fwd {
    int (*f)(A...);
    int call(A... a) const { return f(std::forward<A>(a)...); }
    int plain(A... a) const { return f(a...); }
};
template <class T> struct Quiet {
    void (*f)(T);
    void (*g)(T, int);
    void run(T &t) const { f(t); }
    void pair(T &t, int k) const { g(t, k); g(t, k + 1); }
};

int main() {
    Counted c(7);
    CopyOnly o(3);
    Square q;
    q.sides = 4;
    Slot<Counted> sc = { take };
    Slot<CopyOnly> so = { only };
    Slot<Shape> ss = { sliced };
    std::printf("%d %d %d\n", sc.run(c), sc.twice(c), sc.local(c));
    std::printf("%d %d %d %d\n", so.run(o), so.twice(o), ss.run(q), ss.local(q));
    Fwd<Counted> fc = { take };
    Fwd<Counted, int, Counted> f3 = { two };
    Fwd<CopyOnly> fo = { only };
    const int a = fc.call(c), b = fc.plain(c), d = f3.call(c, 3, c), e = f3.plain(c, 2, c), g = fo.call(o);
    std::printf("%d %d %d %d %d\n", a, b, d, e, g);
    Quiet<Counted> qc = { sink, duo };
    qc.run(c);
    qc.pair(c, 2);
    std::printf("%d %d %d %d\n", live, copies, moves, c.v);
    return 0;
}
