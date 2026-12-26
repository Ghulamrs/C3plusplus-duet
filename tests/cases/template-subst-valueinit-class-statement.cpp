// `T();` as a statement of its own: the class value is built and never read, made from the read
// with the replay's temporary in its frame. A destructor's guard and a constructor's defaults replay.
#include <cstdio>

struct Plain { int a; double b; };
struct Wide { long a[5]; int n; };
struct Counter { int n; Counter() : n(7) { std::printf("C\n"); } };
struct Holder { Counter c; int extra; };
struct Derived : Plain { int extra; };
struct Empty {};

template <class T> void discard() { T(); }
template <class T> int loop(int n) { int s = 0; for (int i = 0; i < n; i++) { T(); s += i; } return s; }
template <class T> int nested(int n) { if (n > 0) { T(); { T(); } } T(); return n; }
template <class T> int paren(int n) { (T()); return n; }
template <class T, class U> int both(int n) { T(); U(); T t = T(); U(); return n + static_cast<int>(sizeof t); }

template <class T> struct Box {
    void drop() const { T(); }
    int twice(int k) const { T(); int r = k * 2; T(); return r; }
    template <class X> int other(X) const { X(); T(); return 1; }
};

int main() {
    discard<Plain>(); discard<Wide>(); discard<Counter>(); discard<Holder>(); discard<Derived>(); discard<Empty>();
    std::printf("%d %d %d %d\n", loop<Plain>(3), loop<Counter>(2), nested<Wide>(1), nested<Counter>(0));
    std::printf("%d %d\n", paren<Plain>(1), paren<Counter>(2));
    std::printf("%d %d\n", both<Plain, Counter>(1), both<Holder, Wide>(2));
    Box<Plain> a; Box<Counter> b; Box<Holder> c;
    a.drop(); b.drop(); c.drop();
    std::printf("%d %d %d %d\n", a.twice(1), b.twice(2), a.other(Counter()), b.other(Wide()));
    return 0;
}
