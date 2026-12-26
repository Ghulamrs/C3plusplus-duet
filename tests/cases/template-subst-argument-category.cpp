#include <cstdio>
struct Cell { int id; int part[3]; };
template <class V> V same(const V &v) { return v; }
template <class V> int which(V &) { return 1; }
template <class V> int which(const V &) { return 2; }
template <class T> T walk(T n) {
    Cell row[3], grid[2][2];
    row[1].id = n;
    row[n].part[1] = n + 1;
    grid[n][0] = row[1];
    T s = same(row[1].id) + which(grid[n][0].id) * 10 + which(row[n].part[1]) * 100;
    s += which(++row[1].id) * 1000;
    s += same(row[1].id++) * 10000;
    s += which(--n) * 100000 + same(n) * 1000000;
    printf("%d %d %d\n", row[1].id, grid[1][0].part[1], n);
    return s;
}
int main() {
    int a = walk<int>(1);
    long b = walk<long>(1);
    printf("%d %ld\n", a, b);
    return 0;
}
