// A function template called with its arguments written over the caller's parameters and nothing else to deduce them from.
extern "C" int printf(const char *, ...);
template <class T> struct Pair { T a, b; };
struct Plain { int n; };
template <class T> T zero() { return T(); }
template <class T> int sized() { return sizeof(T); }
template <> int sized<char>() { return 100; }
template <class T> Pair<T> pairOf(int k) { Pair<T> p = { T(k), T(k + 1) }; return p; }
template <class T> Plain plainOf() { Plain p = { sized<T>() + 1 }; return p; }
template <class To, class From> To cast(From f) { return static_cast<To>(f); }
namespace ns { template <class T> T six() { return 6; } }
int doubled(int k) { return k * 2; }
template <class T> T each(T k) {
    T sum = zero<T>() + ns::six<T>();
    sum += sized<T *>();
    zero<T>();
    Pair<T> p = pairOf<T>(k);
    const Plain q = plainOf<T>();
    return sum + p.b + cast<T>(2.5) + doubled(sized<T>()) + q.n;
}
template <class T> struct Holder {
    T v;
    Holder() : v(zero<T>()) {}
    int bytes() const { return sized<T>() + sized<Holder>() + (int)v; }
    T made() const { return ns::six<T>() + zero<T>(); }
};
int main() {
    Holder<char> c;
    Holder<int> i;
    printf("%d %d %g\n", each(3), each<short>(4), each(1.5));
    printf("%d %d %d %d\n", c.bytes(), i.bytes(), c.made(), i.made());
    return 0;
}
