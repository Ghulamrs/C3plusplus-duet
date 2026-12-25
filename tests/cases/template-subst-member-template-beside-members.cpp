#include <cstdio>

template <class U> int twice(U u) { return static_cast<int>(u) * 2; }

template <class T> struct Bag {
    T items[16];
    int n;
    Bag() : n(0) {}
    template <class It> Bag(It first, It last) : n(0) { add(first, last); }
    Bag(const T *a, int k, T last) : n(0) { add(a, a + k); add(last); }
    void add(const T &v) { items[n++] = v; }
    void add(int at, const T &v) { items[at] = v; }
    template <class It> void add(It first, It last) { for (; first != last; ++first) add(*first); }
    int count(const T &v) const { int c = 0; for (int i = 0; i < n; i++) c += items[i] == v; return c; }
    template <class It> int count(It first, It last) const { int c = 0; for (; first != last; ++first) c += count(*first); return c; }
    void fill(const T *a, int k) { add(a, a + k); }
    void put(int at, const T &v) { add(at, v); }
    int both(const T *a, int k) { int r = twice(a[0]); add(a, a + k); return r + twice(a[1]) + count(a, a + 1); }
    int after(const T *a, int k) { add(a, a + k); return twice(a[k - 1]); }
    int among(const T *a, int k) const { return count(a, a + k) + count(a[0]); }
    T sum() const { T s = T(); for (int i = 0; i < n; i++) s += items[i]; return s; }
};

struct Log {
    int seen;
    Log() : seen(0) {}
    int note(int v) { seen += v; return 1; }
    template <class It> int note(It first, It last) { int c = 0; for (; first != last; ++first) c += note(*first); return c; }
    template <class It> int twiceNoted(It first, It last) { return note(first, last) + note(first, last); }
    void tally() {}
    template <class U, class... Us> void tally(U u, Us... more) { seen += static_cast<int>(u); tally(more...); }
};

int main() {
    const int a[4] = { 3, 5, 3, 9 };
    const long b[3] = { 100, 200, 100 };
    Bag<int> x(a, a + 4);
    x.fill(a, 2);
    x.put(1, 40);
    const int xb = x.both(a, 3), xa = x.among(a, 4), xf = x.after(a, 1);
    std::printf("%d %d %d %d %d\n", x.n, x.sum(), xb, xa, xf);
    Bag<long> y;
    y.fill(b, 3);
    y.put(0, 7);
    const int yb = y.both(b, 2), ya = y.among(b, 3), yf = y.after(b, 2);
    std::printf("%d %ld %d %d %d\n", y.n, y.sum(), yb, ya, yf);
    Bag<long> z(b, b + 2);
    std::printf("%d %ld\n", z.n, z.sum());
    const short c[3] = { 7, 8, 9 };
    Bag<short> w(c, 3, 30);
    w.put(0, 1);
    std::printf("%d %d\n", w.n, static_cast<int>(w.sum()));
    Log g;
    const int noted = g.twiceNoted(a, a + 4);
    g.tally(1, 2L, 'c');
    std::printf("%d %d\n", noted, g.seen);
    return 0;
}
