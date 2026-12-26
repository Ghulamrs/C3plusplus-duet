#include <cstdio>
struct Cell {
    int x;
    static int built, gone;
    Cell() : x(++built) {}
    ~Cell() { gone++; }
};
int Cell::built = 0;
int Cell::gone = 0;
struct Step {
    int x;
    Step(const char *name = "ab", int n = 4) : x(name[1] + n) {}
};
template <class T> struct Few {
    T v[3];
    int tail;
    Few(int n) : tail(n) {}
    int sum() const { return v[0].x + v[2].x * 10 + tail * 100; }
};
template <class T, int N> struct Many {
    Cell own[2];
    T first, v[N], grid[2][3];
    Many() { first.x += N; }
    int sum() const { return own[1].x + first.x * 10 + v[N - 1].x * 100 + grid[1][2].x; }
};
struct Late {
    static int seen;
    int x;
    Late() : x(++seen) { if (seen == 3) throw seen; }
    ~Late() { seen += 10; }
};
int Late::seen = 0;
template <class T> int caught(int n) {
    try {
        Few<T> f(n);
        return f.sum();
    } catch (int k) { return -k; }
}
int main() {
    {
        Few<Cell> a(2);
        Few<Step> b(3);
        Many<Cell, 20> c;
        Many<Step, 70> d;
        printf("%d %d %d %d\n", a.sum(), b.sum(), c.sum(), d.sum());
    }
    printf("%d %d\n", Cell::built, Cell::gone);
    printf("%d", caught<Late>(1));
    printf(" %d\n", Late::seen);
    return 0;
}
