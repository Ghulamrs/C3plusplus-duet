// A class over the parameters thrown: a parameter, a local, what a pointer reaches, a member, *this and a temporary.
extern "C" int printf(const char *, ...);
struct Traced {
    int id;
    Traced(int i) : id(i) {}
    Traced(const Traced &o) : id(o.id) {}
    ~Traced() { id = 0; }
    int code() const { return id; }
};
struct Plain { int a, b; int code() const { return a + b; } };
template <class T> struct Failure { T v; Failure(const T &x) : v(x) {} int code() const { return v.code() + 1; } };
template <class T> void lvalue(const T &v, int k) {
    if (k == 0) throw v;
    if (k == 1) { T local(v); throw local; }
    if (k == 2) { const T *p = &v; throw *p; }
    if (k == 3) { const T *p = &v; throw p[0]; }
    if (k == 4) throw Failure<T>(v);
    if (k == 5) throw (v);
    try { throw v; } catch (T &) { throw; }
}
template <class T> struct Holder {
    T kept;
    Holder(const T &k) : kept(k) {}
    int code() const { return kept.code() + 2; }
    void fail(int k) const { if (k == 0) throw kept; if (k == 1) throw *this; throw Failure<Holder>(*this); }
};
template <class T> int caught(const T &v, int k) {
    try { lvalue(v, k); } catch (const T &x) { return x.code(); } catch (const Failure<T> &x) { return x.code(); }
    return -1;
}
template <class T> int held(const T &v, int k) {
    const Holder<T> h(v);
    try { h.fail(k); } catch (const T &x) { return x.code(); } catch (const Holder<T> &x) { return x.code(); } catch (const Failure<Holder<T> > &x) { return x.code(); }
    return -1;
}
int main() {
    const Traced t(3);
    const Plain p = { 1, 2 };
    for (int k = 0; k < 7; k++) { int a = caught(t, k); printf("%d %d\n", a, caught(p, k)); }
    for (int k = 0; k < 3; k++) { int a = held(t, k); printf("%d %d\n", a, held(p, k)); }
    return 0;
}
