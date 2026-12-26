// `throw;` in the handlers of a template: out of one, through a nested one, and past an object of the function's.
extern "C" int printf(const char *, ...);
struct Noted { int n; Noted(int k) : n(k) {} ~Noted() { printf("end %d\n", n); } };
int raise(int k) { throw k; }
int raise(double d) { throw d; }
template <class T> int again(T v) {
    Noted outer(1);
    try { return raise(v); } catch (int) { Noted inner(2); throw; } catch (...) { return 5; }
}
template <class T> int inner(T v) {
    try {
        try { return raise(v); } catch (T x) { if (x > 1) throw; return 6; }
    } catch (T &x) { x += 1; throw; }
}
template <class T> struct Box { T v; int run() { try { return again(v); } catch (T x) { return x + 1; } } };
int main() {
    Box<int> b = { 7 };
    printf("%d %d %d\n", b.run(), again(2.5), inner(1));
    try { inner(4); } catch (int k) { printf("%d\n", k); }
    try { inner(4.5); } catch (double k) { printf("%g\n", k); }
    return 0;
}
