// Handlers over the caller's parameters: by value, by reference and unnamed, beside others, nested, and in a member.
extern "C" int printf(const char *, ...);
struct Traced {
    int id;
    Traced(int i) : id(i) {}
    Traced(const Traced &o) : id(o.id) { printf("copy %d\n", id); }
    ~Traced() { printf("end %d\n", id); }
};
struct Plain { int a, b; };
int unwound = 0;
struct Quiet { int id; Quiet(int i) : id(i) {} ~Quiet() { unwound += id; } };
struct Base { virtual int kind() const { return 1; } virtual ~Base() {} };
struct Derived : Base { int kind() const { return 2; } };
int raise(int k) { if (k > 1) throw k; return k; }
int raise(double d) { throw d; }
int raise(const char *s) { throw s; }
int raise(const Traced &t) { throw t; }
int raise(const Plain &p) { throw p; }
int raise(const Base &) { throw Derived(); }
template <class T> int unnamed(const T &v) {
    try { return raise(v); } catch (T) { return 10; } catch (...) { return 11; }
}
template <class T> int byReference(const T &v) {
    int n = 0;
    try { n = raise(v); } catch (const T &x) { printf("ref %d\n", &x != &v); n += 5; }
    return n;
}
template <class T> int byValue(const T &v) {
    int n = 1;
    try { Quiet outer(50); n = raise(v); } catch (T x) { Traced inner(60); n += sizeof(x) != 0; }
    return n;
}
template <class T, class U> int nested(const T &v, const U &u) {
    try {
        try { raise(v); } catch (U) { return 1; }
    } catch (const T &) {
        try { raise(u); } catch (U x) { return 2; }
        return 3;
    }
    return 4;
}
template <class T> struct Guard {
    T kept;
    int seen;
    explicit Guard(const T &k) : kept(k), seen(0) {}
    int run() {
        for (int i = 0; i < 3; i++) {
            try { seen += raise(kept); } catch (T &x) { if (i == 1) continue; seen += 100; if (i == 2) break; }
        }
        return seen;
    }
};
template <class T> int kinds(const T &v) { try { raise(v); } catch (const T &x) { return x.kind(); } return 0; }
int main() {
    Traced t(3);
    Plain p = { 1, 2 };
    printf("%d %d %d %d\n", unnamed(2), unnamed(1), unnamed(2.5), unnamed(p));
    printf("%d %d\n", unnamed<const char *>("s"), unnamed(Base()));
    printf("%d %d %d\n", byReference(2), byReference(p), byReference(t));
    printf("%d %d %d %d\n", byValue(2), byValue(2.5), byValue(p), byValue(t));
    printf("%d %d %d\n", nested(2, 2.5), nested(2, 3), nested(p, t));
    Guard<int> g(2), h(1);
    Guard<Traced> k(t);
    printf("%d %d %d %d\n", g.run(), h.run(), k.run(), kinds(Base()));
    printf("unwound %d\n", unwound);
    return 0;
}
