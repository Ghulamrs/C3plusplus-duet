#include <cstdio>
int live = 0;
struct Money {
    int c;
    Money(int k) : c(k) { live++; }
    Money(const Money &o) : c(o.c) { live++; }
    ~Money() { live--; }
    Money &operator=(const Money &o) {
        c = o.c;
        return *this;
    }
    Money operator-() const { return Money(-c); }
};
Money operator+(const Money &a, const Money &b) { return Money(a.c + b.c); }
Money operator*(const Money &a, int n) { return Money(a.c * n); }
struct Pair {
    int x, y;
};
Pair operator+(const Pair &a, const Pair &b) {
    Pair r = { a.x + b.x, a.y + b.y };
    return r;
}
int cents(const Money &m) { return m.c; }
int cents(const Pair &p) { return p.x * 100 + p.y; }
template <class T> T sum(const T &a, const T &b) { return a + b; }
template <class T> T total(const T *v, int n) {
    T r = v[0];
    for (int i = 1; i < n; i++) r = r + v[i];
    return r;
}
template <class T> int apart(const T &a, const T &b) {
    T once = a + b;
    const T &held = a + b + once;
    return cents(a + b) + cents(once + held);
}
template <class T> int scaled(const T &a, int n) {
    T k = -a;
    k = a * n + k;
    return (k + a).c + (a * 3).c;
}
int main() {
    {
        Money v[3] = { Money(1), Money(20), Money(300) };
        Pair p[3] = { { 1, 2 }, { 3, 4 }, { 5, 6 } };
        printf("%d %d\n", cents(sum(v[0], v[1])), cents(sum(p[0], p[1])));
        printf("%d %d\n", cents(total(v, 3)), cents(total(p, 3)));
        printf("%d %d\n", apart(v[0], v[2]), apart(p[0], p[2]));
        printf("%d\n", scaled(v[1], 4));
    }
    printf("%d\n", live);
    return 0;
}
