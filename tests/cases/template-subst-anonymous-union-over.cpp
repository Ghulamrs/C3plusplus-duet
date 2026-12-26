// An anonymous union over the parameters in a class template: laid for each binding, its members the class's own.
extern "C" int printf(const char *, ...);
template <class T> struct Value {
    int kind;
    union { T a; char raw[3]; T *p; };
    char tail;
    Value(T v) : kind(1), a(v), tail('t') {}
    T get() const { return a; }
    T *where() { return &a; }
};
template <class T> struct Two { union { T x; }; T own; union { long long wide; T y[3]; }; };
template <class T, class U> struct Mixed { char c; union { T t; U u; }; };
struct Plain { int a, b; };
template <class T> int use(T v) {
    Value<T> h(v);
    Value<T> k = h;
    *k.where() = T(v + 1);
    h = k;
    Two<T> two;
    two.x = v, two.own = T(v + 2), two.y[2] = T(v + 3), two.y[0] = v;
    return (int)(h.get() * 1000 + k.a * 100 + two.x + two.own + two.y[2]) + (h.raw == (char *)&h.a) + h.tail;
}
int main() {
    printf("%d %d %d\n", use(3), use((short)4), use(2.5));
    printf("%d %d %d\n", (int)sizeof(Value<char>), (int)sizeof(Value<double>), (int)sizeof(Two<short>));
    Mixed<char, Plain> m;
    m.u.a = 5, m.u.b = 6;
    Mixed<double, char> n;
    n.c = 'n', n.t = 1.5;
    printf("%d %d %d %g %d\n", (int)sizeof(m), (int)sizeof(n), m.u.b, n.t, n.c);
}
