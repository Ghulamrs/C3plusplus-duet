// A value of a parameter's type thrown: a parameter, a member, an expression, a pointer and an enumerator.
extern "C" int printf(const char *, ...);
enum Level { Low = 1, High = 2 };
struct Noisy { int n; Noisy(int k) : n(k) {} ~Noisy() { printf("~%d ", n); } };
template <class T> void thrower(T x) { throw x; }
template <class T> T checked(T x, T top) {
    Noisy guard((int)x);
    if (x > top) throw x + top;
    if (x == top) throw x != top;
    return x;
}
template <class T> struct Box {
    T v;
    T get() const { return v; }
    T must(bool ok) const { if (!ok) throw get(); return v; }
    void leave(const T *p) const { if (p) throw p; throw v; }
};
int main() {
    try { thrower<int>(3); } catch (long) { printf("long "); } catch (int e) { printf("int %d ", e); }
    try { thrower<double>(2.5); } catch (int) { printf("int "); } catch (double e) { printf("double %g ", e); }
    try { thrower<Level>(High); } catch (int) { printf("int "); } catch (Level e) { printf("Level %d ", e); }
    try { checked(1, 2), checked(5, 2); } catch (int e) { printf("sum %d ", e); }
    try { checked('b', 'b'); } catch (bool e) { printf("bool %d ", e); }
    const Box<short> b = { 7 };
    try { b.must(true), b.must(false); } catch (short e) { printf("short %d ", e); }
    try { b.leave(&b.v); } catch (const short *e) { printf("pointer %d ", *e); }
    try { b.leave(nullptr); } catch (short e) { printf("short %d\n", e); }
    return 0;
}
