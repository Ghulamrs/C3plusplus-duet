// A member of a class returned by value is no lvalue: a write to it is refused where the template is made.
struct Point { int x; };
template <class T> struct Held {
    T v;
    Held(const T &a) : v(a) {}
    T value() const { return v; }
    T &self() { return v; }
};
template <class T> void bump(Held<T> &h) {
    h.value().x++;
    h.self().x = 3;
}
int main() { Point p = { 1 }; Held<Point> h(p); bump(h); return 0; }
