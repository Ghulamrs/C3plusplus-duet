#include <cstdio>

struct Gauge {
    int base;
    template <int M> int scaled() noexcept { return base * M; }
    template <class T> T plus(T v) const throw() { return static_cast<T>(base) + v; }
    template <class T> int size() const { return static_cast<int>(sizeof(T)); }
};

template <class T> struct Cell {
    T held;
    template <class U> bool same(const Cell<U> &o) const noexcept { return held == static_cast<T>(o.held); }
    template <class U> void take(U v) noexcept { held = static_cast<T>(v); }
};

struct Noisy {
    const char *name;
    explicit Noisy(const char *n) : name(n) {}
    ~Noisy() { std::printf("~%s\n", name); }
};

int guarded(Gauge &g) {
    Noisy n("guarded");
    return g.scaled<3>() + g.plus(2);
}

int main() {
    Gauge g = { 5 };
    Cell<int> a = { 4 };
    Cell<long> b = { 9 };
    std::printf("%d %d\n", static_cast<int>(noexcept(g.scaled<2>())), static_cast<int>(noexcept(g.plus(1.5))));
    std::printf("%d %d\n", static_cast<int>(noexcept(a.same(b))), static_cast<int>(noexcept(a.take(1L))));
    std::printf("%d %.1f %d\n", g.scaled<7>(), g.plus(0.5), g.size<int>());
    a.take(9L);
    std::printf("%d %d\n", static_cast<int>(a.same(b)), static_cast<int>(b.same(a)));
    std::printf("%d\n", guarded(g));
    return 0;
}
