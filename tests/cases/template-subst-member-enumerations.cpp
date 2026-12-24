// Named member enumerations of a class template: in members, signatures and from outside.
extern "C" int printf(const char *, ...);
void say(double v) { printf("%g ", v); }
template <class T> struct Light {
    enum Color { Red, Green = sizeof(T), Blue };
    enum Mode { Off, On };
    Color c;
    Mode m;
    T weight;
    Color color() const { return c; }
    void set(Color a) { Color old = c; c = a; if (old == Red) m = Off; else m = On; }
    bool is(Color a) const { return c == a; }
    int next() const { return m == Off ? 7 : 8; }
    static int rank(Mode m) { return m == On ? 1 : 2; }
};
template <class T> int name(typename Light<T>::Color c, T w) { return c == 0 ? 3 : static_cast<int>(w); }
int main() {
    Light<int> i = { Light<int>::Red, Light<int>::On, 5 };
    say(i.color()), say(i.is(Light<int>::Red)), say(i.next()), say(Light<int>::rank(i.m));
    i.set(Light<int>::Blue);
    say(i.color()), say(i.next()), say(name(i.color(), 4)), say(sizeof(i));
    Light<double> d = { Light<double>::Green, Light<double>::Off, 2.5 };
    d.set(Light<double>::Red);
    say(d.color()), say(d.next()), say(name(d.color(), 2.5)), say(sizeof(d));
    printf("\n");
    return 0;
}
