// A static member function called by a dependent name, from the class's own functions and through a base.
extern "C" int printf(const char *, ...);
struct Base {
protected:
    static long twice(long v) { return v * 2; }
};
template <class T> struct Held : Base {
    static T scale(T v) { return v * 3; }
    static T pick(int, T b) { return b; }
    static int pick(double, T) { return 7; }
    static T both(T v) { return scale(v) + pick(v, v); }
    T run(T v) const { return hidden(v) + scale(v) + twice(v); }
private:
    static T hidden(T v) { return v + 100; }
};
int main() {
    Held<int> h;
    Held<double> d;
    printf("%d %g %d %g\n", h.run(5), d.run(1.5), h.both(4), d.both(.5));
}
