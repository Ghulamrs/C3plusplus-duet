// A class template-id over a type parameter and a value written in it, `Arr<T, 3>`, in a function template's body and its types.
extern "C" int printf(const char *, ...);
enum Color { Red = 2, Blue = 5 };
template <class T, int N> struct Arr {
    T e[N];
    T &operator[](int i) { return e[i]; }
    int size() const { return N; }
};
template <class T, bool B> struct Flag { T v; int f() const { return B ? 10 : 20; } };
template <class T, Color C> struct Shade { T v; int f() const { return C; } };

template <class T> T third(const T &c) {
    Arr<T, 3> r;
    for (int i = 0; i < r.size(); i++) r[i] = c;
    r[1] = r[2];
    return r[1];
}
template <class T> int flags(T k) {
    Flag<T, true> a = { k };
    Flag<T, false> b = { k };
    Shade<T, Blue> c = { k };
    return a.f() * 100 + b.f() + c.f();
}
template <class T> T nested(T k) {
    Arr<Arr<T, 2>, 0x3> grid;
    Arr<T, 2> *row = &grid[1];
    (*row)[1] = k;
    return grid[1][1];
}

int main() {
    printf("%d %g %c\n", third(4), third(2.5), third('x'));
    printf("%d %d\n", flags(1), flags('a'));
    printf("%d %g\n", nested(7), nested(0.5));
    return 0;
}
