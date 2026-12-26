#include <cstdio>
#include <string>
struct Text {
    const char *p;
    int n;
    Text(const char *s) : p(s), n(0) { while (s[n] != 0) n++; }
    ~Text() { n = 0; }
};
int length(const std::string &s) { return static_cast<int>(s.size()); }
int span(const Text &a, const Text &b) { return a.n * 10 + b.n; }
char at(const Text &t, int i) { return t.p[i]; }
template <class T> T sum(T n) { return n + length("three") + length("a string long enough for the heap"); }
template <class T> int spans(T n) { return span("ab", "cde") + span("wxyz", "x") * static_cast<int>(n); }
template <class T> struct Named {
    T v;
    char first(int i) const { return at("hello", i); }
    int tries() const {
        try {
            return length("ab") + static_cast<int>(sizeof(T));
        } catch (...) {
            return length("caught");
        }
    }
};
int main() {
    printf("%d %ld\n", sum(1), sum(2L));
    printf("%d %d\n", spans(1), spans(2L));
    Named<char> n = { 'a' };
    Named<short> m = { 2 };
    printf("%c %c %d %d\n", n.first(0), m.first(4), n.tries(), m.tries());
    return 0;
}
