#include <cstdio>
struct Plain { int x; };
struct Own {
    int x;
    static int live;
    Own(int v = 0) : x(v) { live++; }
    Own(const Own &o) : x(o.x) { live++; }
    ~Own() { live--; }
};
int Own::live = 0;
template <class T> struct Shelf {
    T v;
    T by(T k) const { return k; }
    T over(const T &k) const { return v.x > k.x ? v : k; }
    const T &held() const { return v; }
};
template <class T> int member(const T &c, int n) {
    Shelf<T> s;
    s.v.x = n;
    s.over(c);
    T a = s.over(c), b(s.by(s.over(c))), d = s.held();
    const T &r = s.over(b), &q = s.held();
    if (s.by(a).x != b.x) return -1;
    return a.x + b.x * 10 + d.x * 100 + r.x * 1000 + q.x * 10000 + s.over(d).x;
}
int main() {
    Plain p = { 3 };
    printf("%d %d\n", member(p, 2), member(p, 5));
    {
        Own o(4);
        printf("%d %d\n", member(o, 2), member(o, 7));
    }
    printf("%d\n", Own::live);
    return 0;
}
