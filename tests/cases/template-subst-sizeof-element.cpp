// sizeof of an element: of a local array, a pointer, a member array or an array in another object.
extern "C" int printf(const char *, ...);
struct Flat { int v; short w; };
template <class T, int N> struct Row {
    T e[N];
    T *p;
    int count() const { return sizeof(e) / sizeof(e[0]); }
    int bytes(const Row &o) const { return sizeof(p[1]) + sizeof(*o.e) + sizeof o.e[2]; }
};
template <class T> int count(const T &c) { T t[4]; t[0] = c; return sizeof(t) / sizeof(t[0]) + sizeof(*t) * 10; }
template <class T> int sum(T &a, T *p) { return sizeof(a) + sizeof(*p) * 10 + sizeof p[0] * 100 + sizeof(&p[1]); }
int main() {
    Row<int, 3> a = { { 1, 2, 3 }, 0 };
    Row<Flat, 5> b = { { { 1, 2 } }, 0 };
    double d = 1;
    char c = 2;
    printf("%d %d %d %d ", a.count(), b.count(), a.bytes(a), b.bytes(b));
    printf("%d %d %d %d\n", count(d), count(c), count(Flat()), sum(c, &c) - (int)sizeof(char *));
    return 0;
}
