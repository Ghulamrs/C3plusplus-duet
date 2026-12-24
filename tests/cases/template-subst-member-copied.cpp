// A data member, and an element of one, of a class with its own copy, returned by value.
extern "C" int printf(const char *, ...);
struct Told {
    int v;
    Told() : v(6) {}
    explicit Told(int a) : v(a) {}
    Told(const Told &o) : v(o.v + 1) {}
    ~Told() { printf("~%d ", v); }
};
template <class T> struct Keep {
    T one;
    T *many;
    Keep(int a, T *m) : one(a), many(m) {}
    Keep(const Keep &o) : one(o.one), many(o.many) {}
    T first() const { return one; }
    T at(int i) const { return many[i]; }
    Keep self() const { return *this; }
};
int main() {
    Told all[2];
    all[1].v = 30;
    Keep<Told> k(20, all);
    Keep<Told> c = k.self();
    printf("%d ", k.first().v);
    printf("%d ", k.at(1).v);
    printf("%d ", c.first().v);
    printf("%d\n", c.at(0).v);
    return 0;
}
