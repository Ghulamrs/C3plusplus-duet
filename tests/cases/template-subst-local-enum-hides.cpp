// [basic.scope.hiding]/1: an enumeration a template's body declares hides one of its name outside, in its own block alone.
extern "C" int printf(const char *, ...);
enum Colour : unsigned char { Red = 1, Green = 2 };
template <class T> T inBlock(T by) {
    T sum = Red;
    {
        enum Colour { Red = 300, Blue };
        Colour c = Blue;
        sum += c * 10 + sizeof(Colour) + sizeof c + Red;
        { enum class Colour : long long { Red = 5 }; Colour d = Colour::Red; sum += (T)d + sizeof d; }
        c = Red;
        sum += c;
    }
    Colour o = Green;
    return sum + o + sizeof(Colour) + by;
}
template <class T> struct Mixer {
    int whole(T by) {
        enum Colour { Dark = 70000 };
        const Colour c = Dark;
        Colour all[2] = { Dark, c };
        return all[1] + (int)sizeof all + by;
    }
    int outer(T by) { Colour c = Green; return c + sizeof c + by; }
};
int main() {
    Mixer<int> m;
    Mixer<short> s;
    printf("%d %d\n", inBlock(4), (int)inBlock<long>(5));
    printf("%d %d %d %d\n", m.whole(1), s.whole(2), m.outer(1), s.outer(2));
    return 0;
}
