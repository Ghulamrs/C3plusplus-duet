// A class template whose second or virtual base has virtual functions, one or more of them over the parameters.
extern "C" int printf(const char *, ...);
struct V { int v; V() : v(1) {} virtual int w() { return v; } };
struct A { int a; A() : a(2) {} virtual ~A() { printf("~A "); } virtual int f() { return a; } virtual int g(int k) { return a + k; } };
struct B { int b; B() : b(3) {} virtual int h() { return b; } virtual int g(int k) { return b * k; } };
template <class T> struct H { T h; H() : h(5) {} T held() const { return h; } virtual T k() { return h; } };

template <class T> struct Two : A, B { T n; Two() : n(7) {} int h() { return n; } int g(int k) { return k + 100; } };
template <class T> struct Mixed : A, virtual V { T n; Mixed() : n(4) {} ~Mixed() { printf("~Mixed "); } T own() const { return n + v + a; } };
template <class T> struct Over : A, H<T> { T n; Over() : n(6) {} T k() { return n; } };
template <class T> struct Given : T, B { int n; Given() : n(11) {} int g(int k) { return n + k; } int h() { return n; } };

template <class C> int through(C &c) {
    A &a = c;
    return a.f() * 1000 + a.g(3);
}

int main() {
    Two<int> two;
    B &second = two;
    printf("%d %d %d\n", through(two), second.h(), second.g(1));
    Mixed<short> mixed;
    printf("%d %d\n", mixed.own(), through(mixed));
    Over<int> over;
    H<int> &held = over;
    printf("%d %d %d\n", through(over), held.k(), held.held());
    Given<A> given;
    B &beside = given;
    printf("%d %d\n", through(given), beside.h());
    A *p = new Mixed<int>;
    delete p;
    printf("\n");
    return 0;
}
