extern "C" int printf(const char *, ...);
template <class E> int show(E e) { return static_cast<int>(e) * 2; }
enum Shade { Zero };
template <class T> int pick(T v) {
    enum Colour { Red = 1, Green = 2, Blue = 4 };
    Colour c = v > 0 ? Blue : Red;
    const Colour kept = Green;
    Colour both[2] = { Red, Blue };
    Colour *p = &c;
    { enum Colour { Red = 40 }; Colour c = Red; v = static_cast<T>(v + c); }
    return static_cast<int>(v) + show(c) + kept + both[1] + *p + show(Green);
}
template <class T> int level(T v) {
    enum class Size : unsigned char { Small = 3, Large = 200 };
    Size s = Size::Large;
    if (v < 2) s = Size::Small;
    enum Shade { Dark = 6 };
    Shade d = Dark;
    switch (s) { case Size::Small: return 1 + d; case Size::Large: return sizeof(s) + show(s); }
    return 0;
}
namespace geo {
    template <class T> struct Box {
        T v;
        int kind() const { enum Kind { Even, Odd }; Kind k = v % 2 ? Odd : Even; return k == Odd ? 10 : 20; }
        int out(int n) const;
    };
    template <class T> int Box<T>::out(int n) const { enum Way { In = 5, Out }; Way w = n ? Out : In; return show(w); }
}
int main() {
    enum Colour { Mine = 9 }; Colour c = Mine;
    geo::Box<int> a = { 4 }; geo::Box<long> b = { 5 };
    printf("%d %d %d %d\n", pick(4), pick('\2'), pick(-1), show(c));
    printf("%d %d %d\n", level(2), level(0), level(3L));
    printf("%d %d %d %d\n", a.kind(), b.kind(), a.out(0), b.out(1));
    return 0;
}
