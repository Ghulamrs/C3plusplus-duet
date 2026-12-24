// A scalar member of a class a call returns by value, in an operator.
extern "C" int printf(const char *, ...);
struct Span { int from, to; double w; };
template <class T> struct Range {
    T a, b;
    Span span() const { Span s = { static_cast<int>(a), static_cast<int>(b), 0.5 }; return s; }
    int width() const { return span().to - span().from; }
};
template <class R> int length(const R &r) { return r.span().to - r.span().from; }
template <class R> bool wide(const R &r) { return r.span().w * r.span().to > 3; }
int main() {
    Range<int> i = { 3, 9 };
    Range<double> d = { 1.5, 4.5 };
    printf("%d %d %d %d %d %d\n", length(i), length(d), wide(i), wide(d), i.width(), d.width());
    return 0;
}
