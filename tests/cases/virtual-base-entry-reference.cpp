// A virtual base built by a constructor taking a reference: an lvalue, a derived object, a converted value.
extern "C" int printf(const char *, ...);
struct V { int v; V(int a) : v(a) {} V(const V &o) : v(o.v + 1) {} V(int &r, const long &c) : v(r + (int)c) { r = 9; } };
struct A : virtual V { int a; A(const V &o) : V(o), a(1) {} A(int &r) : V(r, 5), a(2) {} };
struct B : virtual V { int b; B(const A &x) : V(x), b(x.a) {} };
struct C : A, B { C(const V &o, int &r) : V(r, r), A(o), B(static_cast<const A &>(*this)) {} };
int main() {
    V v(4);
    A a(v);
    int n = 6;
    A c(n);
    A t(v);
    B b(c);
    int m = 2;
    C e(v, m);
    printf("%d %d %d %d %d %d %d %d %d\n", a.v, c.v, n, t.v, b.v, b.b, e.v, m, e.b);
    return 0;
}
