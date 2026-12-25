// new with no initialiser, of a class its default constructor builds or nothing does.
extern "C" int printf(const char *, ...);
struct Told { int v; Told() : v(5) {} ~Told() { printf("~%d ", v); } };
struct Flat { int v; short w; };
template <class T> struct Box { T v; int n; Box() : n(2) {} };
template <class T> struct Pair { T a, *b; };
template <class T> T *one() { return new T; }
template <class T> int both(const T &c) {
    Box<T> *b = new Box<T>;
    Pair<T> *p = new Pair<T>;
    p->b = &b->v;
    b->v = c;
    int k = b->n + (p->b == &b->v);
    delete p;
    delete b;
    return k;
}
int main() {
    Told *t = one<Told>();
    Flat *f = one<Flat>(), g = { 1, 2 };
    f->w = 3;
    printf("%d %d ", t->v, f->w);
    delete t;
    delete f;
    printf("%d %d %d\n", both(4), both(g), both(Told()));
    return 0;
}
