// A switch over a member or a parameter's value, and labels the binding gives.
extern "C" int printf(const char *, ...);
template <class T> int width(int n) {
    switch (n) {
    case 0: return 1;
    case sizeof(T): return 2;
    case sizeof(T) * 2: return 3;
    default: return 4;
    }
}
template <class T> int digit(T c) { switch (c) { case 1: return 10; case 'x': return 20; } return 0; }
template <class T> struct Lamp {
    enum Color { Red, Amber, Green };
    T power;
    Color now;
    int next() const { switch (now) { case Red: return 1; case Amber: return 2; case Green: break; } return 3; }
    int size() { switch (sizeof(power)) { case 1: return 1; case sizeof(int): return 2; } return 3; }
};
int main() {
    printf("%d %d %d %d %d", width<int>(0), width<int>(4), width<short>(4), width<short>(2), width<char>(9));
    printf(" %d %d %d", digit(1), digit('x'), digit(3L));
    Lamp<int> a = { 1, Lamp<int>::Amber };
    Lamp<char> b = { 2, Lamp<char>::Green };
    printf(" %d %d %d %d\n", a.next(), b.next(), a.size(), b.size());
    return 0;
}
