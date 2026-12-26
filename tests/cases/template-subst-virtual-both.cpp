// Virtual functions of a class template beside those its base over the parameters hands down: overrides, new ones, overloads of
// one name, pure ones and destructors, each in the slot the class's own table gives it.
extern "C" int printf(const char *, ...);
template <class T> struct Shape {
    T w;
    Shape() : w(2) {}
    virtual T area() const = 0;
    virtual int id() const { return 1; }
    virtual int at(int k) { return k; }
};
template <class T> struct Sized : Shape<T> {
    virtual int size(int k) const { return k; }
    virtual int size(double) const { return 20; }
    virtual int name() const = 0;
    virtual int size(char, char) const { return 30; }
    int id() const { return 2; }
    virtual Sized *self() { return this; }
};
template <class T> struct Square : Sized<T> {
    T area() const { return this->w * this->w; }
    int name() const { return 7; }
    virtual int at(int k) { return k + 1; }
    virtual int size(int k) const { return k + 40; }
    Square *self() { return this; }
    virtual int last() const { return 9; }
};
struct Plain {
    virtual int kind() const { return 3; }
    virtual int more() const { return 4; }
};
template <class T> struct Beside : Plain {
    T t;
    Beside() : t(5) {}
    int more() const { return t; }
    virtual T other(T by) const { return t * by; }
};
template <class T> int ask(Shape<T> &s) { return s.area() * 100 + s.id() * 10 + s.at(3); }
template <class T> int askSized(Sized<T> *s) {
    return s->size(1) + s->size(1.5) + s->size('a', 'b') + s->name() * 100 + s->self()->id();
}
int main() {
    Square<int> a;
    Square<double> d;
    Beside<int> b;
    Beside<long> g;
    const Plain &p = b, &q = g;
    printf("%d %d %d %d %d\n", ask(a), ask(d), askSized(&a), askSized(&d), a.last());
    printf("%d %d %d %d\n", p.kind(), p.more(), q.more(), (int)g.other(6));
    return 0;
}
