// An id in a template's body whose omitted argument has a default over an earlier one that the body's own parameters give:
// `Two<K + 1>` with `int M = N + 1`. The default is over K, not over the read's stand-in for it: a value, a chain of values,
// one beside a written argument.
extern "C" int printf(const char *, ...);
template <int N, int M = N + 1> struct Two { static const int s = N * 100 + M; };
template <int N, int M = N, int L = M * 2 + N> struct Three { static const int s = N * 10000 + M * 100 + L; int get() const { return s; } };

template <class T, int K> struct C {
    int one() const { return Two<K + 1>::s; }
    int bare() const { return Two<K>::s; }
    int chain() const { return Three<K>::s; }
    int written() const { return Three<K, 7>::s; }
    int object() const { Three<K + 1> t; return t.get(); }
};
template <int K> int f() { return Two<K>::s + Two<K * 2>::s; }

int main() {
    C<int, 3> c;
    printf("%d %d\n", c.one(), c.bare());
    printf("%d %d %d\n", c.chain(), c.written(), c.object());
    C<char, 5> d;
    printf("%d %d %d\n", d.one(), d.bare(), d.chain());
    printf("%d\n", f<4>());
    return 0;
}
