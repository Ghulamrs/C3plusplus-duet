// A data member of the class's own enumeration, declared after members the binding lays out.
extern "C" int printf(const char *, ...);
template <class T> struct Lamp {
    enum Color { Red, Amber, Green };
    T power;
    int count;
    Color now;
    Lamp() : power(), count(1), now(Amber) {}
    void turn() { now = now == Green ? Red : Color(now + 1); count++; }
    Color look() const { return now; }
};
template <class T> struct Plain {
    T first;
    int second;
    enum Mode { Off, On };
    Mode mode;
    int all() const { return second * 10 + mode; }
};
int main() {
    Lamp<int> a;
    Lamp<double> b;
    a.turn(), a.turn(), b.turn();
    Plain<char> p = { 'x', 4, Plain<char>::On };
    printf("%d %d %d %d %d\n", a.look(), a.count, b.look(), b.count, p.all());
    return 0;
}
