// A function template called for a class, by value or by reference, in another template: copied, assigned, bound,
// dropped, passed on and thrown past, its temporary destroyed where the full expression or the reference's block ends.
extern "C" int printf(const char *, ...);

int alive = 0;
struct Own {
    int x;
    Own() : x(0) { alive++; }
    Own(int a) : x(a) { alive++; }
    Own(const Own &o) : x(o.x) { alive++; }
    Own &operator=(const Own &o) { x = o.x + 1000; return *this; }
    ~Own() { alive--; }
};
struct Agg { int x, y; };

int guard(int v) { if (v > 90) throw v; return v; }
template <class T> T next(const T &a) { T t = a; t.x++; return t; }
template <class T> const T &larger(const T &a, const T &b) { return a.x < b.x ? b : a; }
template <class T> T &chosen(T &a, T &b, bool c) { return c ? a : b; }

template <class T> int values(T &a, int n) {
    T b = next(a), c;
    c = next(b);
    next(a);
    const T &held = next(a);
    return guard(n) + b.x + c.x + held.x;
}
template <class T> int dropped(T &a, int n) {
    next(a);
    return guard(n);
}
template <class T> int references(T &a, T &b) {
    const T &r = larger(a, b);
    const T *p = &larger(a, b);
    T c = larger(a, b);
    c = chosen(a, b, true);
    return r.x + p->x + c.x;
}

template <class T> void all(T a, T b) {
    printf("%d %d\n", values(a, 1), dropped(b, 2));
    printf("%d\n", references(a, b));
    try { values(a, 91); } catch (int e) { printf("%d\n", e); }
    try { dropped(a, 92); } catch (int e) { printf("%d\n", e); }
}

int main() {
    {
        Agg a = { 3, 0 }, b = { 5, 0 };
        all(a, b);
        all(Own(3), Own(5));
    }
    printf("%d\n", alive);
    return 0;
}
