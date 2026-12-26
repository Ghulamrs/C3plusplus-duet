// Class templates marked `final`, alone and over a base.
extern "C" int printf(const char *, ...);
struct Sized { virtual int size() const = 0; virtual ~Sized() {} };
template <class T> struct Box final : public Sized {
    T v;
    explicit Box(const T &x) : v(x) {}
    int size() const override { return sizeof(T); }
};
template <class T> class Counter final {
    T n;
public:
    Counter() : n(0) {}
    T next() { return ++n; }
};
int main() {
    Box<short> s(3);
    const Sized *b = new Box<double>(2.5);
    Counter<int> c;
    c.next();
    printf("%d %d %d\n", s.size(), b->size(), c.next());
    delete b;
    return 0;
}
