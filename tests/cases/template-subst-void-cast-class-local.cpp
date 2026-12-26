#include <cstdio>

struct Tag { int n; };
struct Loud {
    int id;
    explicit Loud(int i) : id(i) {}
    Loud(const Loud &o) : id(o.id + 100) {}
    ~Loud() { std::printf("~%d\n", id); }
};

template <class T> int ignored(T t, int k) { (void)t; return k + 1; }
template <class T> int byReference(const T &t, int k) { (void)t; return k + 2; }
template <class T> int ofLocal(const T &t, int k) { T made(t); (void)made; return k + static_cast<int>(sizeof(T)); }

template <class T> struct Keeper {
    int n;
    explicit Keeper(int k) : n(k) {}
    int drop(T t) { (void)t; return n; }
    template <class U> int both(T t, const U &u) { (void)t; (void)u; return n * 2; }
};

struct Plain {
    int v;
    template <class T> Plain(T t) : v(static_cast<int>(sizeof(T))) { (void)t; }
};

int main() {
    Tag tag = { 4 };
    Loud loud(1);
    std::printf("%d %d %d\n", ignored(tag, 1), byReference(tag, 1), ofLocal(tag, 1));
    const int a = ignored(loud, 5);
    const int b = byReference(loud, 5);
    std::printf("%d %d\n", a, b);
    Keeper<Tag> k(7);
    Keeper<Loud> l(9);
    const int c = k.drop(tag), d = k.both(tag, loud), e = l.drop(loud), f = l.both(loud, tag);
    std::printf("%d %d %d %d\n", c, d, e, f);
    Plain p(tag);
    std::printf("%d\n", p.v);
    return 0;
}
