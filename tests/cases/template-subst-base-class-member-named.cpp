#include <cstdio>
int copies = 0;
struct Rate {
    int v;
    Rate(int n) : v(n) {}
    Rate(const Rate &o) : v(o.v) { copies++; }
    ~Rate() { v = 0; }
};
struct Size {
    short w, h;
};
template <class T> struct Base {
    T kept;
    Base(const T &a) : kept(a) {}
    virtual int id() const { return 1; }
    virtual ~Base() {}
};
template <class T> struct Shelf : Base<T> {
    int n;
    Shelf(const T &a) : Base<T>(a), n(2) {}
    T taken() const { return Base<T>::kept; }
    const T &seen() const { return Base<T>::kept; }
    T swapped(const T &a) {
        T t = Base<T>::kept;
        Base<T>::kept = a;
        return t;
    }
};
int main() {
    Shelf<Rate> r(Rate(5));
    Shelf<Size> s(Size{ 3, 4 });
    printf("%d %d", r.taken().v, r.seen().v);
    printf(" %d\n", r.swapped(Rate(8)).v);
    printf("%d", r.taken().v);
    printf(" %d\n", copies > 0);
    Size z = { 7, 9 };
    printf("%d %d", s.taken().h, s.seen().w);
    printf(" %d", s.swapped(z).w);
    printf(" %d\n", s.taken().h);
    return 0;
}
