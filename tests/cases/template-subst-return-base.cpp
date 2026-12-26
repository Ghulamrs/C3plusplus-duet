// `return *this;` and `return s;` by a reference to a base of the class under the binding: the first base, a second one
// at an offset, a base's base and an ordinary class.
extern "C" int printf(const char *, ...);

struct Plain { int p; };
template <class T> struct Root { T r; int root() const { return r; } };
template <class T> struct First : Root<T> { T f; First() : f(3) {} virtual ~First() {} int first() const { return f; } };
template <class T> struct Second { T s; Second() : s(5) {} T &second() { return s; } };
template <class T> struct Whole : First<T>, Second<T>, Plain {
    const First<T> &one() const { return *this; }
    Second<T> &two() { return *this; }
    Root<T> &deep() { return *this; }
    Plain &plain() { return *this; }
};

int main() {
    Whole<int> w;
    w.r = 7;
    w.p = 9;
    w.two().second() += 1;
    w.deep().r += 1;
    printf("%d %d %d %d\n", w.one().first(), w.s, w.deep().root(), w.plain().p);
    printf("%d\n", (void *)&w.two() == (void *)&w.s && (void *)&w.plain() == (void *)&w.p);
    return 0;
}
