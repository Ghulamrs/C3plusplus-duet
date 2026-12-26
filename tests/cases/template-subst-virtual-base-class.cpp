// A class template derived from a polymorphic one over its parameters: overrides, overloads, two levels.
extern "C" int printf(const char *, ...);
void say(double v) { printf("%g ", v); }
template <class T> struct Shape {
    T w;
    Shape(T a) : w(a) {}
    virtual ~Shape() { say(-1); }
    virtual T area() const { return w; }
    virtual int sides() const = 0;
};
template <class T> struct Square : Shape<T> {
    Square(T a) : Shape<T>(a) {}
    T area() const { return this->w * this->w; }
    int sides() const { return 4; }
};
template <class T, int N> struct Poly : Square<T> {
    int extra[N];
    Poly(T a) : Square<T>(a) { for (int i = 0; i < N; i++) extra[i] = i; }
    int sides() const { return N; }
    int total() const { int s = 0; for (int i = 0; i < N; i++) s += extra[i]; return s; }
};
template <class T> struct Other : Shape<T> {
    Other(T a) : Shape<T>(a) {}
    int sides() const { return 1; }
    T area(int k) const { return this->w + k; }
};
int main() {
    Square<int> s(3);
    Poly<int, 5> p(4);
    Other<int> o(6);
    const Shape<int> *all[3] = { &s, &p, &o };
    for (int i = 0; i < 3; i++) say(all[i]->area()), say(all[i]->sides());
    say(p.total()), say(o.area(2)), say(sizeof(s) / sizeof(void *));
    Shape<double> *h = new Poly<double, 3>(1.5);
    say(h->area()), say(h->sides());
    delete h;
    printf("\n");
    return 0;
}
