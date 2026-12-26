extern "C" int printf(const char *, ...);

template <class T, int N> struct Ring {
    enum { Size = N + 1, Fixed = 7 };
    static const int K = N * 2;
    static const int F = 5;
    static int hits;
    T slots[N + 1];
    static T twice(T v) { return v + v; }
    struct Cursor {
        T held;
        int at;
        Cursor(T v) : held(v), at(0) {}
        int size() const { return Size; }
        int fixed() const { return Fixed + F; }
        int folded() const { return K + at; }
        int bounded() const { int a[K]; a[0] = K; return static_cast<int>(sizeof a / sizeof a[0]) + a[0]; }
        int cased(int v) const { switch (v) { case K: return 1; case Size: return 2; default: return 0; } }
        T doubled() const { return Ring::twice(held); }
        int noted() { Ring::hits += 1; return Ring::hits; }
        T from(const Ring &r) const { return r.slots[at] + held; }
        T through(const Ring *r) const { return r->slots[N]; }
        Cursor &step() { ++at; return *this; }
        Cursor next() const { Cursor c(*this); c.step(); return c; }
        bool same(const Cursor &o) const { return at == o.at && held == o.held; }
        struct Deep {
            T low;
            T sum(const Cursor &c) const { return low + c.held + Ring::twice(low); }
            int many() const { return K + Size; }
        };
    };
    struct Pair { Cursor a; T b; Pair(T x, T y) : a(x), b(y) {} T both() const { return a.held + b; } };
};
template <class T, int N> int Ring<T, N>::hits = 0;

template <class T, int N> void show(T v) {
    typedef Ring<T, N> R;
    R r;
    for (int i = 0; i <= N; i++) r.slots[i] = static_cast<T>(i + 1);
    typename R::Cursor c(v);
    printf("%d %d %d %d %d%d%d %g %d", c.size(), c.fixed(), c.folded(), c.bounded(), c.cased(N * 2), c.cased(N + 1), c.cased(99), (double)c.doubled(), c.noted());
    printf(" %g %g %d %d", (double)c.next().from(r), (double)c.through(&r), c.next().at, c.same(c.next()) ? 1 : 0);
    typename R::Cursor::Deep d;
    d.low = v;
    printf(" %g %d", (double)d.sum(c), d.many());
    typename R::Pair p(v, v);
    printf(" %g\n", (double)p.both());
}

int main() {
    show<int, 3>(4);
    show<double, 5>(1.5);
    show<char, 2>(7);
    return 0;
}
