// A scalar member read off the result of a deduced call, `f(x).m` and `f(x)->m`, or written where the result is an
// lvalue: under an operator, a condition, a cast, an argument and a loop; the temporary dies with the full expression.
extern "C" int printf(const char *, ...);

int alive = 0;
struct Own {
    int x;
    Own() : x(0) { alive++; }
    Own(int a) : x(a) { alive++; }
    Own(const Own &o) : x(o.x) { alive++; }
    ~Own() { alive--; }
};
struct Agg { int x; double y; };

template <class T> T next(const T &a) { T t = a; t.x++; return t; }
template <class T> T &chosen(T &a, T &b, bool c) { return c ? a : b; }
template <class T> const T &larger(const T &a, const T &b) { return a.x < b.x ? b : a; }
template <class T> T *address(T &a) { return &a; }

template <class T> int reads(T &a, T &b) {
    int sum = next(a).x * 10 + larger(a, b).x;
    if (next(b).x > 5 && address(a)->x) sum += 1000;
    for (int i = next(a).x; i < next(b).x; i++) sum += (int)larger(larger(a, b), a).x;
    const int &kept = chosen(a, b, false).x;
    return sum + kept + -next(a).x;
}
template <class T> int writes(T &a, T &b) {
    chosen(a, b, true).x += 2;
    chosen(a, b, false).x++;
    address(b)->x = address(b)->x * 2;
    int *p = &chosen(a, b, true).x;
    *p += 1;
    return a.x * 100 + b.x;
}

template <class T> void all(T a, T b) {
    const int r = reads(a, b), w = writes(a, b);
    printf("%d %d %d\n", r, w, alive);
}

int main() {
    Agg a = { 3, 0.5 }, b = { 5, 1.5 };
    all(a, b);
    { Own c(3), d(5); all(c, d); }
    printf("%d\n", alive);
    return 0;
}
