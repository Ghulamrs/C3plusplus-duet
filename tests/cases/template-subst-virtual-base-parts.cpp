// Constructors and destructors of class templates with virtual bases: a table handed on to a base's, out of the class, throwing members.
extern "C" int printf(const char *, ...);
struct Loud { const char *n; Loud(const char *s) : n(s) { printf("+%s ", n); } ~Loud() { printf("-%s ", n); } };
struct V { int v; V() : v(1) { printf("V "); } ~V() { printf("~V "); } };
bool stops = false;
struct K { int k; K() : k(3) {} ~K() { printf("~K "); } };
template <class T> struct A : virtual V { T a; A() : a(2) { printf("A "); } ~A() { printf("~A "); } T sum() const { return a + v; } };
template <class T> struct B : virtual V, virtual K { T b; B() : b(4) {} };
template <class T> struct Both : A<T>, B<T> { Loud l; T d; Both() : l("l"), d(9) { this->v += 10; if (stops) throw 1; } ~Both() { printf("~Both "); } int all() const { return d + this->a + this->b + this->v + this->k; } };
template <class T> struct Out : Both<T> { int e; Out(); ~Out(); };
template <class T> Out<T>::Out() : e(5) { printf("Out "); }
template <class T> Out<T>::~Out() { printf("~Out%d ", e); }
template <class T> struct Shown : virtual A<T> { T s; Shown() : s(8) {} virtual ~Shown() { printf("~Shown "); } virtual int show() { return s + this->a + this->v; } };
template <class T> struct Quiet : Shown<T> { Quiet() noexcept { this->s = 6; } ~Quiet() {} int show() { return -this->s; } };
int main() {
    { Both<int> d; V &v = d; printf("[%d %d] ", v.v, d.all()); }
    { Out<long> o; printf("[%d] ", (int)o.all()); }
    stops = true;
    try { Both<int> d; } catch (int k) { printf("caught%d ", k); }
    Shown<int> *q = new Quiet<int>;
    Shown<int> s;
    printf("[%d %d] ", q->show(), s.show());
    delete q;
    A<short> *h = new A<short>;
    delete h;
    printf("\n");
    return 0;
}
