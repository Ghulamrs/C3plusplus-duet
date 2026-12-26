// A class template under '#pragma pack', its members of the parameter, a bit-field among them, laid at the pack's alignment.
extern "C" int printf(const char *, ...);
#pragma pack(push, 1)
template <class T> struct Tight {
    char c;
    T v;
    short s;
    T bits : 3;
    T total() const { return c + v + s + bits; }
};
struct TightInt { char c; int v; short s; int bits : 3; };
#pragma pack(2)
template <class T> struct Pair { char tag; T one, two; };
#pragma pack(pop)
template <class T> struct Loose { char c; T v; };

int main() {
    Tight<int> t = { 1, 20, 300, 2 };
    Tight<long long> u = { 1, 5000000000LL, 3, 1 };
    Pair<int> p = { 'p', 4, 5 };
    printf("%d %d\n", t.total(), (int)(sizeof(t) == sizeof(TightInt)));
    printf("%lld %d\n", u.total(), (int)((char *)&u.s - (char *)&u));
    printf("%d %d %d\n", p.one + p.two, (int)sizeof(p), (int)sizeof(Loose<int>));
    return 0;
}
