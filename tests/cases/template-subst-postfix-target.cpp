// `*o++ = *i++` and its kin over classes of their own operators: each operator over the result of the one inside it.
extern "C" int printf(const char *, ...);
struct Pair { int a, b; };
struct Counted { int n; Counted(int k = 0) : n(k) {} Counted &operator=(const Counted &o) { n = o.n + 1; return *this; } };
template <class T> struct Walk {
    T *p;
    T &operator*() const { return *p; }
    Walk &operator++() { ++p; return *this; }
    Walk operator++(int) { Walk was = *this; ++p; return was; }
    Walk &operator--() { --p; return *this; }
    bool operator!=(const Walk &o) const { return p != o.p; }
};
template <class I, class O> O copied(I i, I e, O o) {
    while (i != e) *o++ = *i++;
    return o;
}
template <class I> int summed(I i, int n) {
    int sum = *i++;
    while (--n) sum = sum * 10 + *i++;
    return sum + *--i;
}
template <class T> void filled(Walk<T> w, T v, int n) {
    *w = v;
    while (--n) *++w = v;
}
template <class T> int members(Walk<T> w) { return (*w++).a * 100 + (*w).b * 10 + (*++w).a; }
int main() {
    int a[4] = { 1, 2, 3, 4 }, b[4];
    Pair p[3] = { { 1, 2 }, { 3, 4 }, { 5, 6 } }, q[3];
    Counted c[2] = { 7, 8 }, d[2];
    Walk<int> wa = { a }, ea = { a + 4 }, wb = { b };
    Walk<Pair> wp = { p }, ep = { p + 3 }, wq = { q };
    Walk<Counted> wc = { c }, ec = { c + 2 }, wd = { d };
    printf("%d ", (int)(copied(wa, ea, wb).p - b));
    copied(wp, ep, wq), copied(wc, ec, wd);
    printf("%d %d %d %d ", summed(wb, 4), summed(a, 4), members(wq), d[1].n);
    filled(wb, 9, 3);
    printf("%d%d%d%d\n", b[0], b[1], b[2], b[3]);
    return 0;
}
