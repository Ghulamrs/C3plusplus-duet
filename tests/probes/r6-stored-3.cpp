extern "C" int printf(const char *, ...);
struct D { int v; D() : v(1) { } D(int x) : v(x) { } D(const D &o) : v(o.v) {} ~D() {  } };
struct M { int v; M(int x) : v(x) {} M(M &&o) : v(o.v) { o.v = 0; } };
struct R { int v; R(); R(int x); };
R::R() : v(7) {}
R::R(int x) : v(x) {}
template <class T> struct Many { T v; Many() : v(3) { } Many(T x) : v(x) {} };
D gd(50);
template <class T> struct Box {
    static T plain, made, copied; static const T fixed;
    static Many<int> many;
    static R bytes, again;
    static M moved;
};
template <class T> T Box<T>::plain;
template <class T> T Box<T>::made = T();
template <class T> T Box<T>::copied = gd;
template <class T> const T Box<T>::fixed = T();
template <class T> Many<int> Box<T>::many;
template <class T> R Box<T>::bytes = R();
template <class T> R Box<T>::again = R(9);
template <class T> M Box<T>::moved = M(5);
int main() {
    typedef Box<D> B;
    printf("%d %d %d %d\n", B::plain.v, B::made.v, B::copied.v | 50, B::fixed.v);
    printf("%d %d %d %d\n", B::bytes.v, B::again.v, B::moved.v, B::many.v);
    return 0;
}
