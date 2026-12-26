// A class template with virtual bases, its own and those behind its bases, one of them over the parameters.
extern "C" int printf(const char *, ...);
struct V { int v; V() : v(1) {} };
struct A { int a; A() : a(2) {} virtual ~A() { printf("~A "); } virtual int f() { return a; } };
template <class T> struct Held { T h; Held() : h(5) {} };

template <class T> struct Shared : virtual V { T n; Shared() : n(8) {} T sum() const { return n + v; } };
template <class T> struct Both : Shared<T>, virtual V { T m; Both() : m(9) {} T all() const { return this->n + m + v; } };
template <class T> struct Mixed : A, virtual V { T n; Mixed() : n(4) {} ~Mixed() { printf("~Mixed "); } int f() { return n + v + a; } };
template <class T> struct Over : virtual Held<T>, V { T n; Over() : n(6) {} T own() const { return n + this->h + v; } };
template <class T> struct Given : virtual T { int n; Given() : n(11) {} int own() const { return n + this->v; } };

int main() {
    Shared<long long> shared;
    Both<int> both;
    V &one = both;
    one.v = 3;
    printf("%d %d %d\n", (int)shared.sum(), both.all(), both.sum());
    Mixed<short> mixed;
    A &a = mixed;
    printf("%d %d\n", a.f(), (int)sizeof(mixed));
    Over<int> over;
    Given<V> given;
    printf("%d %d %d\n", over.own(), given.own(), (int)sizeof(given));
    A *p = new Mixed<int>;
    delete p;
    printf("\n");
    return 0;
}
