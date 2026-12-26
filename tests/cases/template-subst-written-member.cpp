// A class template whose members, base and nested class are ids with a value written in them: `Arr<T, 2>`, `Base<T, 4>`.
extern "C" int printf(const char *, ...);
template <class T, int N> struct Arr {
    T e[N];
    T &operator[](int i) { return e[i]; }
    int size() const { return N; }
};
template <class T, bool Up> struct Step { T v; Step() : v(1) {} ~Step() { v = 0; } int by() const { return Up ? 1 : -1; } };
template <class T, int N> struct Base { T b[N]; int room() const { return N; } };
template <class T> struct Holder : Base<T, 4> {
    typedef Arr<T, 5> Line;
    struct In { Arr<T, 2> two; int n; };
    Arr<T, 2> a;
    Arr<Arr<T, 2>, 3> grid;
    Step<T, true> up;
    Step<T, false> down;
    Line line;
    In in;
    int fill(T k) {
        a[1] = k;
        line[4] = a[1];
        in.two[0] = k;
        this->b[3] = in.two[0];
        return (int)line[4] + a.size() * 10 + grid.size() * 100 + this->room() * 1000 + up.by() + down.by() * 7;
    }
};
template <int N> struct Vec {
    int v[N + 1];
    Vec() { v[N] = N; }
    Vec same() const { return *this; }
    Vec<0> none() const { return Vec<0>(); }
};

int main() {
    Holder<int> i;
    Holder<char> c;
    printf("%d %d %d\n", i.fill(3), c.fill('b'), (int)sizeof(i.grid));
    Vec<3> t;
    Vec<0> z;
    printf("%d %d %d %d\n", t.same().v[3], (int)sizeof(t.same()), (int)sizeof(t.none()), z.same().v[0]);
    return 0;
}
