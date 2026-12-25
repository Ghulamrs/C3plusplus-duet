// `friend class N;` in a class template: a plain class, one declared later, and one whose member template reaches in.
extern "C" int printf(const char *, ...);
struct Early;
template <class T> class Cell {
    T v;
    friend struct Early;
    friend class Late;
protected:
    T w;
public:
    explicit Cell(T x) : v(x), w(x + 1) {}
    T sum() const { return v + w; }
};
class Shared { int k; friend class Late; public: Shared() : k(4) {} };
struct Early { int run() { Cell<int> c(3); c.v = 10; return c.v + c.w; } };
class Late {
public:
    template <class T> T look(const Cell<T> &c) const { return c.v * 100 + c.w; }
    template <class T> T beside(const Shared &s, T by) const { return s.k + by; }
};
template <class T> struct Sub : Cell<T> { Sub(T x) : Cell<T>(x) {} T get() const { return this->w; } };
int main() {
    printf("%d %d %g\n", Early().run(), Late().look(Cell<int>(2)), Late().beside(Shared(), 1.5));
    printf("%d %d\n", Sub<int>(5).get(), Cell<int>(6).sum());
    return 0;
}
