// An array or a pointer of a type the template does not name, subscripted by a value of a parameter's type.
extern "C" int printf(const char *, ...);
struct Point { int x, y; int sum() const { return x + y; } };
static Point grid[2][3] = { { { 1, 2 }, { 3, 4 }, { 5, 6 } }, { { 7, 8 }, { 9, 1 }, { 2, 3 } } };
static const char *const names[] = { "none", "one", "two" };
enum Row { Upper, Lower };
template <class T> struct Table {
    Point at[4];
    int plain[4];
    const Point &operator[](T i) const { return at[i]; }
    Point taken(T i) const { return at[i]; }
    int &slot(T i) { return plain[i]; }
};
template <class T> int read(T i, const Point *p) {
    static int calls[3];
    calls[i] += 1;
    grid[0][i].x += i;
    Point here = p[i], *q = &grid[1][i];
    return here.x * 100 + q->sum() * 10 + calls[i] + p[i + 1].y + (p + i)->sum() + (*(grid[0] + i)).sum();
}
template <class R, class T> int cell(R r, T i) { return grid[r][i].sum() + *names[i]; }
int main() {
    Table<int> t = { { { 1, 2 }, { 3, 4 }, { 5, 6 }, { 7, 8 } }, { 0, 0, 0, 0 } };
    Table<unsigned char> u = { { { 4, 3 }, { 2, 1 } }, { 5, 6, 7, 8 } };
    t.slot(2) = 6;
    u.slot(3) += 2;
    printf("%d %d %d %d %d %d\n", t[1].sum(), t.taken(3).y, t.plain[2], u[1].x, u.taken(0).x, u.plain[3]);
    int first = read(1, t.at), again = read(1, t.at), other = read<long long>(0, u.at);
    printf("%d %d %d %d %d\n", first, again, other, cell(Lower, 2), cell(0, (short)1));
    return 0;
}
