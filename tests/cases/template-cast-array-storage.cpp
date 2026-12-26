// R6: `reinterpret_cast<T *>(buf)` from an array member or local, decayed ([conv.array]), T a scalar or a class.
#include <cstdio>

struct Point {
    int x;
    short y;
};

template <class T> struct Store {
    long long lead;
    unsigned char buf[sizeof(T) * 2];
    T *at(int i) { return reinterpret_cast<T *>(buf) + i; }
    const T *cat() const { return reinterpret_cast<const T *>(buf); }
    int from() { return static_cast<int>(reinterpret_cast<char *>(buf) - (char *)&lead); }
    int first(T v) {
        T held[2];
        held[0] = held[1] = v;
        const unsigned char *b = reinterpret_cast<const unsigned char *>(held);
        return b[0] + b[sizeof(int)];
    }
};

int main() {
    Store<int> i;
    Store<Point> p;
    *i.at(0) = 7;
    *i.at(1) = 8;
    p.at(1)->x = 3;
    p.at(0)->y = 4;
    std::printf("%d %d %d\n", *i.cat(), *i.at(1), i.from());
    std::printf("%d %d %d %d\n", p.at(1)->x, p.cat()->y, p.from(), i.first(5 * 0x01010101));
    return 0;
}
