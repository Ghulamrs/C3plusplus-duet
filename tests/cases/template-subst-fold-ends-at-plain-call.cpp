// The replay's fold of a const local's initialiser ends at a call it cannot enter, so a held body called after one is made in
// its batch, not ahead of its caller: here `count` stays after `until` and before `twice`, whose fold does reach it.
#include <stdio.h>
long long seed = 40;
long long ticks() { return seed += 2; }
template <class T> struct Span {
    T n;
    Span(T v) : n(v) {}
    T count() const { return n; }
    T half() const { return n / 2; }
};
template <class T> struct Timer {
    T base;
    long long until(const Span<T> &d) const {
        const long long at = ticks() + d.count();
        return at + base;
    }
    long long twice(const Span<T> &d) const {
        const long long a = d.count() + ticks();
        return a * 2;
    }
    double scaled(const Span<T> &d) const {
        const double f = ticks() * 0.5 + d.half();
        return f + base;
    }
};
int main() {
    Timer<long> t = { 5 };
    Timer<int> u = { 7 };
    const Span<long> a(30);
    const Span<int> b(9);
    const long long x = t.until(a), y = t.twice(a), z = u.until(b), w = u.twice(b);
    printf("%lld %lld %lld %lld\n", x, y, z, w);
    const double p = t.scaled(a), q = u.scaled(b);
    printf("%d %d\n", static_cast<int>(p * 10), static_cast<int>(q * 10));
    return 0;
}
