// A static data member and a member function defined out of a class template with virtual bases, one of them virtual itself.
extern "C" int printf(const char *, ...);
struct V { int v; V() : v(1) {} V(int a) : v(a) {} };
template <class T> struct Own : virtual V { T n; static int count; Own() : n(2) { count++; } ~Own() { --count; } int all(); };
template <class T> int Own<T>::count = 0;
template <class T> int Own<T>::all() { return n + this->v + count; }
template <class T> struct Two : Own<T>, virtual V { static const T first; static T last; Two(T x) : V(x) { last = x; } virtual ~Two() {} virtual T get() { return first + last; } };
template <class T> const T Two<T>::first = 40;
template <class T> T Two<T>::last;
int main() {
    Own<int> a, b;
    printf("%d %d ", Own<int>::count, a.all());
    { Two<long> t(5); Two<long> *p = &t; printf("%d %d %d ", (int)p->get(), t.all(), Own<long>::count); }
    printf("%d %d\n", Own<long>::count, (int)Two<long>::first);
    return 0;
}
