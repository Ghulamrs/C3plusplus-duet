// `this->f()`: a base's function found at the instantiation, a virtual one, one of a private base.
extern "C" int printf(const char *, ...);
void say(double v) { printf("%g ", v); }
template <class T> struct Store {
    T kept;
    T get() const { return kept; }
    void put(T v) { kept = v; }
    virtual int rank() const { return 1; }
    int score() const { return rank() * 100; }
    virtual ~Store() {}
};
template <class T> struct Loud : Store<T> {
    int rank() const { return 2; }
    T twice() const { return this->get() + this->get(); }
    void bump(T v) { this->put(this->get() + v); }
};
template <class T> struct Louder : Loud<T> { int rank() const { return 3; } };
template <class T> struct Count { int n; int size() const { return n; } void more() { n++; } };
template <class T> class Bag : private Count<T> {
public:
    Bag() { this->n = 4; }
    int grow() { this->more(); return this->size(); }
};
int main() {
    Louder<int> i;
    i.put(3), i.bump(4);
    say(i.twice()), say(i.score());
    Louder<double> d;
    d.put(1.25), d.bump(1);
    say(d.twice()), say(d.score());
    Bag<int> b;
    say(b.grow());
    printf("\n");
    return 0;
}
