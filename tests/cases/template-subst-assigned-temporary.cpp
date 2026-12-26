// A class's object over the parameters assigned a temporary: T(), T(x), C<T>(...), a call's result, and an rvalue or const reference cast.
extern "C" int printf(const char *, ...);
struct Traced {
    int id;
    Traced() : id(0) {}
    Traced(int i) : id(i) {}
    Traced(const Traced &o) : id(o.id) {}
    Traced &operator=(const Traced &o) { id = o.id + 100; return *this; }
    Traced &operator=(Traced &&o) { id = o.id + 1000; o.id = -1; return *this; }
    ~Traced() { id = -2; }
};
struct Copied {
    int id;
    Copied() : id(0) {}
    Copied(int i) : id(i) {}
    Copied &operator=(const Copied &o) { id = o.id + 10; return *this; }
};
inline int number(const Traced &t) { return t.id; }
inline int number(const Copied &t) { return t.id; }
inline int number(int t) { return t; }
template <class T> struct Pair {
    T a;
    int b;
    Pair() : a(), b(0) {}
    Pair(const T &x, int y) : a(x), b(y) {}
    explicit Pair(int y) : a(), b(y) {}
    Pair copy() const { return *this; }
    Pair &self() { return *this; }
};
template <class T> struct Plain { T a; int b; };
template <class T> int direct(const T &given, T *p) {
    T t(given);
    t = T();
    int n = number(t);
    t = T(given);
    n += number(t) * 3;
    *p = T(given);
    p[1] = T(*p);
    n += number(p[0]) * 5 + number(p[1]) * 7;
    t = static_cast<T &&>(p[0]);
    n += number(t) + number(p[0]);
    t = static_cast<const T &>(given);
    return n + number(t);
}
template <class T> int classes(const T &given) {
    Pair<T> a, b(given, 2), *q = &a;
    a = Pair<T>(given, 3);
    int n = number(a.a) + a.b;
    a = Pair<T>(5);
    n += number(a.a) + a.b;
    *q = (Pair<T>(6));
    n += a.b;
    a = b.copy();
    n += number(a.a) + a.b;
    a = b.self();
    n += number(a.a) + a.b;
    a = Pair<T>();
    return n + a.b;
}
template <class T> int plain(const T &given) {
    Plain<T> c;
    c.a = given;
    c = Plain<T>();
    return number(c.a);
}
template <class T> Pair<T> pairOf(const T &k) { return Pair<T>(k, 9); }
template <class T> int called(const T &k) {
    Pair<T> a;
    a = pairOf(k);
    return number(a.a) + a.b;
}
int main() {
    Traced t[2];
    Copied c[2];
    int i[2];
    printf("%d %d %d\n", direct(Traced(4), t), direct(Copied(4), c), direct(4, i));
    printf("%d %d %d\n", classes(Traced(4)), classes(Copied(4)), classes(4));
    printf("%d %d %d\n", plain(Traced(4)), plain(Copied(4)), plain(4));
    printf("%d %d\n", called(Copied(4)), called(4));
    return 0;
}
