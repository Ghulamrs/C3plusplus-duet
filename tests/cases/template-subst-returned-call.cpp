// A function template returning by value what a call gives, or `T()`.
extern "C" int printf(const char *, ...);
struct Fresh { int a; Fresh() : a(5) {} Fresh(const Fresh &o) : a(o.a + 100) {} ~Fresh() { a = 0; } };
struct Out {
    int *at;
    int &operator*() const { return *at; }
    Out &operator++() { ++at; return *this; }
};
template <class I, class O> O copied(I first, I last, O out) { for (; first != last; ++first, ++out) *out = *first; return out; }
template <class O> O tail(const int *first, int n, O out) { return copied(first + 1, first + n, out); }
template <class T> T none() { return T(); }
int main() {
    const int from[4] = { 1, 2, 3, 4 };
    int to[4] = { 0, 0, 0, 0 };
    Out o = { to };
    const Out end = tail(from, 4, o);
    const Fresh z = none<Fresh>();
    printf("%d %d %d %d %d", to[0], to[1], to[2], to[3], static_cast<int>(end.at - to));
    printf(" %d %d %g\n", z.a, none<int>(), none<double>());
    return 0;
}
