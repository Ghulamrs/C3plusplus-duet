#include <cstdio>
struct Table {
    int row[4], cell[2][3];
    Table(int a) { for (int i = 0; i < 6; i++) row[i / 2] = a, cell[i / 3][i % 3] = a + i; }
};
static int grid[4][4];
static double rate[4];
template <class T> T fill(T n) {
    T s = 0;
    for (T i = 0; i < n; ++i)
        for (T j = 0; j < n; ++j) {
            grid[i][j] += i * n + j;
            rate[j] *= 2;
            rate[i] += grid[i][j];
            s += grid[i][j];
        }
    return s;
}
template <class T> T touch(T n) {
    Table t(n), *p = &t;
    t.row[1] += 10;
    t.cell[n][0] -= n;
    p->cell[0][n] <<= 2;
    p->row[n] += t.cell[n][0];
    return t.row[1] + t.cell[0][n] * 100;
}
int main() {
    printf("%d\n", fill<int>(3));
    printf("%ld\n", fill<long>(4));
    printf("%d %d %.1f\n", touch<int>(1), touch<short>(1), rate[2]);
    return 0;
}
