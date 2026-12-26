#include <cstdio>

struct Box { int w, h; };
struct Wide { long a, b, c, d; };

template <class T> struct Acc {
    T total;
    Box kept;
    Acc() : total(0) { kept.w = 5; kept.h = 6; }
    void byValue(Box b) { total = total + b.w * 10 + b.h; }
    void wide(Wide w, int k) { total = total + static_cast<T>(w.a + w.d) * k; }
    int area(Box b) const { return b.w * b.h; }
    T held(T v, Box b) const { return v + b.w; }
    int copied() { Box b; b.w = 2; b.h = 1; byValue(b); return static_cast<int>(total); }
    int member() { byValue(kept); return static_cast<int>(total); }
    int param(Box p, const Box &q) { byValue(p); byValue(q); return area(p) + area(q); }
    int large(T v) { Wide w = { 1, 2, 3, 4 }; wide(w, 2); return static_cast<int>(total + held(v, kept)); }
};

int main() {
    Acc<int> a;
    Acc<long> b;
    Box p = { 3, 4 }, q = { 7, 8 };
    const int a1 = a.copied(), a2 = a.member(), a3 = a.param(p, q), a4 = a.large(9);
    const int b1 = b.copied(), b2 = b.member(), b3 = b.param(q, p), b4 = b.large(11L);
    std::printf("%d %d %d %d\n", a1, a2, a3, a4);
    std::printf("%d %d %d %d\n", b1, b2, b3, b4);
    return 0;
}
