// Local arrays of a class over the parameters, each element built by its `C()` and destroyed last first.
extern "C" int printf(const char *, ...);
int alive = 0, made = 0;
template <class T> struct Counted {
    T v;
    Counted() : v(T(++made)) { alive++; if (made == 77) throw 5; }
    ~Counted() { alive--; }
    int get() const { return (int)v; }
};
template <class T> struct Plain { T v; Plain() : v(T(4)) {} };
template <class T> struct Ended { T v; ~Ended() { alive += (int)v; } };
template <class T> int sum(T n) {
    Counted<T> a[3];
    a[1].v = n;
    Counted<T> grid[2][2];
    if (n == T(9)) return a[1].get() + alive;
    int s = 0;
    for (int i = 0; i < 2; i++) {
        Counted<T> row[2];
        if (i == 1) break;
        s += row[i].get() + alive;
    }
    return s + a[0].get() + grid[1][1].get() + alive;
}
template <class T> int many(T n) {
    Counted<T> big[20];
    Plain<T> p[2];
    Plain<T> q[70];
    return big[19].get() + (int)p[1].v + (int)q[69].v + alive + (int)n;
}
template <class T> int thrown(T n) {
    made = 70;
    try {
        Counted<T> a[4];
        Counted<T> b[8];
        return b[0].get() + (int)n;
    } catch (int k) {
        return k * 100 + alive;
    }
}
template <class T> int ended(T n) {
    { Ended<T> e[2]; e[0].v = n; e[1].v = T(n + 1); }
    const int was = alive;
    alive = 0;
    return was;
}
template <class T> struct Holder { int run(T n) { Counted<T> two[2]; two[0].v = n; return two[0].get() + alive; } };
template <class T> void show(T n) {
    const int s = sum(n);
    const int m = many(n);
    const int t = thrown(n);
    const int e = ended(n);
    Holder<T> h;
    const int r = h.run(n);
    printf("%d %d %d %d %d\n", s, m, t, e, r);
}
int main() {
    show(3);
    show('a');
    show(9.0);
    return alive;
}
