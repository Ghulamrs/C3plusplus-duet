// A function with `...` called with values over the parameters: each past its own parameters promoted as it is passed.
extern "C" int printf(const char *, ...);
static int first(int k, ...) { return k; }
static int first(const char *, int) { return 40; }
template <class T> struct Box {
    T v;
    T get() const { return v; }
    const T &ref() const { return v; }
    int show(T by) const { return printf("%d,", (int)sizeof(T)) + printf("%s:%d,", "m", v == by) + first(2, v, get(), &v); }
};
enum Color { Red, Green };
template <class T> int each(const char *fmt, T v, const Box<T> &b, T *p) {
    printf(fmt, v);
    printf(fmt, b.get());
    printf(fmt, b.ref());
    printf(fmt, *p);
    printf(fmt, v + 1);
    printf("%d %d,", p == &v, p != nullptr);
    return first(1, v, "x") + first(fmt, v);
}
int main() {
    Box<int> i = { 3 };
    Box<char> c = { 'c' };
    Box<double> d = { 2.5 };
    Box<short> s = { 7 };
    Box<Color> g = { Green };
    float f = 1.5f;
    Box<float> h = { 0.5f };
    int n = each("%d ", 3, i, &i.v) + each("%c ", 'a', c, &c.v) + each("%g ", 1.5, d, &d.v) + each<short>("%d ", 4, s, &s.v) + each("%g ", f, h, &f);
    printf("\n%d\n", n);
    n = i.show(3) + c.show('d') + g.show(Green) + h.show(1);
    printf("\n%d\n", n);
    return 0;
}
