// A friend function defined in a class template: its body made from the read under the class's binding, with no `this` and
// no member's name - a function, operators, one over a static member, one returning the class. (Its class replays: "a friend".)
extern "C" int printf(const char *, ...);
struct Out { int n; Out() : n(0) {} };
template <class T> class Box {
    T a, b;
    static int made;
public:
    Box(T x, T y) : a(x), b(y) { made++; }
    friend T sum(const Box &x) { return x.a + x.b; }
    friend bool operator==(const Box &x, const Box &y) { return x.a == y.a && x.b == y.b; }
    friend bool operator<(const Box &x, const Box &y) { return x.a < y.a; }
    friend Out &operator<<(Out &o, const Box &x) { o.n += (int)x.a * 10 + (int)x.b; return o; }
    friend void swapEnds(Box &x) { T t = x.a; x.a = x.b; x.b = t; }
    friend int count(const Box &) { return made; }
    friend T scaled(const Box &x, int k) { T r = 0; for (int i = 0; i < k; i++) r += x.a; return r; }
    friend Box twice(const Box &x) { return Box(x.a * 2, x.b * 2); }
    friend int size(const Box &x) { return (int)sizeof(x.a) + (int)sizeof(T); }
};
template <class T> int Box<T>::made = 0;
int main() {
    Box<int> i(3, 4), j(3, 4), k(1, 9); Box<long> l(5, 6), m(7, 6);
    Out o; o << i << k << l; swapEnds(k); swapEnds(m);
    int e = (int)(i == j) * 10 + (int)(i == k), lt = (int)(k < i) * 10 + (int)(i < k), le = (int)(l == m) * 10 + (int)(l < m);
    Box<int> t = twice(i); Box<long> u = twice(l);
    printf("%d %ld %d %d %d %d %d %ld\n", sum(i), sum(l), e, lt, le, o.n, sum(k), sum(m));
    printf("%d %d %d %ld %d %ld %d %d\n", count(i), count(l), scaled(i, 3), scaled(l, 2), sum(t), sum(u), size(i), size(l) == 2 * (int)sizeof(long));
    return 0;
}
