// `T::e` with T bound to an enumeration, scoped or not: its own enumerator, cast, compared, returned and passed to an overload.
#include <cstdio>
enum class Colour { Red, Green = 5, Blue };
enum class Small : unsigned char { A = 200, B };
enum Plain { P0, P1 = 7 };
enum Wide : long long { W0 = 1, W1 = 5000000000LL };
int show(Colour c) { return 100 + static_cast<int>(c); }
int show(Small s) { return 200 + static_cast<int>(s); }
int show(int k) { return 300 + k; }
int show(long long k) { return (int)(k / 1000000); }
template <class T> int first() { return static_cast<int>(T::Green); }
template <class T> int last() { return (int)T::B + int(T::A); }
template <class T> T pick() { return T::B; }
template <class T> bool same(T t) { return t == T::Green; }
template <class T> int plain() { return T::P1 + static_cast<int>(T::P0); }
template <class T> int call() { return show(T::Green); }
template <class T> int callSmall() { return show(T::A); }
template <class T> int callPlain() { return show(T::P1); }
template <class T> long long wide() { return static_cast<long long>(T::W1) + T::W0; }
template <class T> int callWide() { return show(T::W1); }
template <class T> int local() { T t = T::Blue; return static_cast<int>(t) * 2; }
template <class T> bool truth() { return static_cast<bool>(T::Red) || static_cast<unsigned char>(T::Green) > 4; }
int main() {
    std::printf("%d %d %d %d %d\n", first<Colour>(), last<Small>(), (int)pick<Small>(), (int)same(Colour::Green), (int)same(Colour::Blue));
    std::printf("%d\n", plain<Plain>());
    std::printf("%d %d %d %lld %d\n", call<Colour>(), callSmall<Small>(), callPlain<Plain>(), wide<Wide>(), callWide<Wide>());
    std::printf("%d %d\n", local<Colour>(), (int)truth<Colour>());
    return 0;
}
