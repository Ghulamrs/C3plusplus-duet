// A class template with virtual functions of its own over a base that holds data, made from its one read: the vptr leads,
// the base and the members follow, and the table is the class's own.
extern "C" int printf(const char *, ...);
template <class T> struct Held { T a; char c; Held() : a(2), c('h') {} T twice() const { return a + a; } };
template <class T> struct Tabled : Held<T> {
    T n;
    Tabled() : n(3) {}
    virtual int kind() const { return 40; }
    virtual T value(T by) { return n * by; }
    int both() { return kind() + this->value(2); }
};
template <class T> struct Further : Tabled<T> {
    T value(T by) { return this->n + by; }
};
template <class T> int ask(Tabled<T> &t) { return t.kind() + t.value(5); }
int main() {
    Tabled<int> t;
    Further<double> f;
    printf("%d %d %d %d\n", (int)((char *)&t.n - (char *)&t), (int)((char *)&t.a - (char *)&t), (int)sizeof t, (int)sizeof f);
    printf("%d %d %d %d %d\n", t.both(), f.both(), ask(t), ask(f), t.twice());
    return 0;
}
