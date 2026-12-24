// A class's or a body's constant over sizeof(T), as an array bound, a template argument and a value.
extern "C" int printf(const char *, ...);
template <int N> struct Tag { enum { v = N }; };
template <class T> struct Named {
    enum { N = sizeof(T) * 2 };
    int tag() const { return Tag<N>::v; }
    int buffer() const { char b[N + 1]; return static_cast<int>(sizeof(b)); }
    int local() const { const int n = sizeof(T); char b[n]; return static_cast<int>(sizeof(b)); }
    int plain() const { const int n = sizeof(T); return n * N + (n > 4 ? 1 : 0); }
};
template <class T> struct Held {
    static const int S = sizeof(T) + 1;
    int buffer() const { char b[S]; return static_cast<int>(sizeof(b)) * 100 + S; }
};
int main() {
    Named<char> c;
    printf("%d %d %d %d\n", c.tag(), c.buffer(), c.local(), c.plain());
    Named<double> d;
    printf("%d %d %d %d\n", d.tag(), d.buffer(), d.local(), d.plain());
    Held<char> h;
    Held<double> k;
    printf("%d %d\n", h.buffer(), k.buffer());
    return 0;
}
