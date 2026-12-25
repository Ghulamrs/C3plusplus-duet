// `override` and `final` over a base the binding gives and over a plain base by the parameters' types.
extern "C" int printf(const char *, ...);
template <class T> struct Source {
    virtual ~Source() { printf("~Source\n"); }
    virtual T next() = 0;
    virtual T peek(const T &by) const { return by; }
    virtual Source *self() { return this; }
};
template <class T> struct Counter : public Source<T> {
    T at;
    explicit Counter(T from) : at(from) {}
    ~Counter() override { printf("~Counter\n"); }
    T next() override { return at++; }
    T peek(const T &by) const override { return at + by; }
    Counter *self() override { return this; }
};
template <class T> struct Twice : Counter<T> {
    Twice(T from) : Counter<T>(from) {}
    T next() final { return Counter<T>::next() * 2; }
    virtual int own() final { return 7; }
};
struct Shape { virtual int area(int by) const { return by; } virtual Shape *grown() { return this; } virtual ~Shape() {} };
template <class T> struct Square : Shape {
    T side;
    Square(T s) : side(s) {}
    int area(T by) const override { return side * side * by; }
    Square *grown() override { side += 1; return this; }
};
int main() {
    Source<int> *s = new Counter<int>(3);
    int a = s->next();
    printf("%d %d %d\n", a, s->peek(10), s->self()->next());
    delete s;
    Twice<double> t(1.5);
    Source<double> &r = t;
    double b = r.next();
    printf("%g %g %d\n", b, r.next(), t.own());
    Square<int> q(2);
    Shape *p = q.grown();
    printf("%d\n", p->area(2));
    return 0;
}
