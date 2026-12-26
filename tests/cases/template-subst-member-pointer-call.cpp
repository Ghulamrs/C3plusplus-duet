// A call through a pointer to a member function, `(o.*m)(x)` and `(p->*m)(x)`, whose type holds the template's
// parameter or whose arguments do: a plain, a const and a virtual member, a second base's, a result of a class or by
// reference, and the pointer held in a local.
extern "C" int printf(const char *, ...);

struct Tail { int q; Tail() : q(3) {} int tail() { return q; } };
struct Head {
    int x;
    Head() : x(4) {}
    virtual ~Head() {}
    int plain() { return x; }
    int more(int k) const { return x + k; }
    virtual int times(int k) { return x * k; }
    Head &self() { return *this; }
    Head copy() { return *this; }
};
struct Whole : Head, Tail { int times(int k) { return x * k + 100; } };
typedef int (Head::*Getter)();

template <class T> T called(Head &h, T (Head::*m)()) { return (h.*m)(); }
template <class T> T through(const Head *h, T (Head::*m)(T) const, T k) { return (h->*m)(k) + (h->*m)(k + 1); }
template <class T> T dispatched(Head &h, T (Head::*m)(T), T k) { T (Head::*held)(T) = m; return (h.*held)(k); }
template <class T> T based(Whole &w, T (Tail::*m)()) { T r = (w.*m)(); return r * 2; }
template <class T> T fixed(Head &h, Getter g, T k) { if (k) return (h.*g)() + k; return 0; }
template <class T> T classes(Head &h, Head &(Head::*r)(), Head (Head::*c)(), T k) { (h.*r)().x = k; return (h.*c)().x + 1; }

int main() {
    Head h;
    Whole w;
    printf("%d %d\n", called<int>(h, &Head::plain), through<int>(&h, &Head::more, 5));
    printf("%d %d\n", dispatched<int>(h, &Head::times, 3), dispatched<int>(w, &Head::times, 3));
    printf("%d %d\n", based<int>(w, &Tail::tail), fixed<int>(h, &Head::plain, 2));
    const int last = classes<int>(h, &Head::self, &Head::copy, 8);
    printf("%d %d\n", last, h.x);
    return 0;
}
