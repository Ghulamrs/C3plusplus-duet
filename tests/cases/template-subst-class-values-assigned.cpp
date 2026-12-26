// A temporary of the parameter's class assigned and returned, and an element of an array of it on either side of an assignment.
extern "C" int printf(const char *, ...);
struct Plain { int x; short y; };
struct Own {
    int x;
    Own() : x(1) {}
    Own(int k) : x(k) {}
    Own(const Own &o) : x(o.x + 100) {}
    Own &operator=(const Own &o) { x = o.x; printf("=%d ", x); return *this; }
    ~Own() { x = 0; }
};
Plain plain(int k) { Plain p = { k, 3 }; return p; }
Own own(int k) { return Own(k); }
template <class T> T copied(const T &c) { return T(c); }
template <class T> T zeroed(const T &) { return T(); }
template <class T> T given(T &a, const T &c, T (*make)(int), int n) {
    if (n > 3) return make(n);
    if (n > 2) return a = make(n);
    if (n > 1) return a = T(c);
    return a = c;
}
template <class T> int temporaries(T &a, const T &c) {
    a = T(c);
    int n = a.x;
    a = T();
    return n * 10 + a.x;
}
template <class T> struct Row {
    T e[4];
    void shift(const T &c) {
        for (int k = 3; k > 0; k--) e[k] = e[k - 1];
        e[0] = c;
    }
};
template <class T> int elements(const T &c, int n) {
    T e[3], g[2][2];
    *e = c;
    e[n] = e[n - 1];
    e[2] = *(e + 1);
    g[0][1] = e[2];
    g[1][0] = g[0][1];
    Row<T> r;
    r.shift(c);
    const T &first = *e;
    r.shift(first);
    return e[2].x + r.e[1].x * 10;
}
template <class T> int chained(T &a, const T &c, T (*make)(int), int n) {
    T x, y;
    x = y = c;
    int s = x.x + y.x;
    x = y = T(c);
    s = s * 10 + x.x;
    a = x = make(n);
    return s * 10 + a.x + x.x;
}
int main() {
    Plain p, q = { 5, 2 };
    Own o, u(7);
    int a = temporaries(p, q), b = temporaries(o, u);
    printf("%d %d\n", a, b);
    printf("%d %d\n", copied(q).x, zeroed(q).x);
    for (int k = 1; k < 5; k++) {
        a = given(p, q, plain, k).x, b = given(o, u, own, k).x;
        printf("%d %d ", a, b);
    }
    a = elements(q, 1), b = elements(u, 1);
    printf("%d %d\n", a, b);
    a = chained(p, q, plain, 1), b = chained(o, u, own, 2);
    printf("%d %d\n", a, b);
}
