// `return T(...);` of a class with a copy constructor: moved from its temporary where the class has no destructor, else built in place.
extern "C" int printf(const char *, ...);
struct Moved {
    int v;
    Moved() : v(1) {}
    Moved(int a, int b) : v(a + b) {}
    Moved(const Moved &o) : v(o.v + 100) {}
};
struct Placed {
    int v;
    Placed() : v(1) {}
    Placed(int a, int b) : v(a + b) {}
    Placed(const Placed &o) : v(o.v + 100) {}
    ~Placed() { v = 0; }
};
template <class V> struct Pair {
    V a;
    int b;
    Pair(const V &x, int y) : a(x), b(y) {}
    Pair(const Pair &o) : a(o.a), b(o.b + 100) {}
};
template <class V> Pair<V> pairOf(const V &x, int y) { return Pair<V>(x, y); }
template <class T> T made() { return T(); }
int main() {
    printf("%d %d\n", made<Moved>().v % 100, made<Placed>().v);
    printf("%d %d\n", pairOf(3, 4).a, pairOf(3L, 4).b % 100);
}
