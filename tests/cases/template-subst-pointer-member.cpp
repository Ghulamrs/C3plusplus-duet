// A class template's data member that points at another class template's class, named nowhere else in it.
extern "C" int printf(const char *, ...);
template <class T> struct Row { T cell[2]; };
template <class T, int N> struct Pair { T one; int two[N]; };
template <class T> struct View {
    Row<T> *row;
    const Pair<T, 3> *pairs[2];
};
int main() {
    Row<int> r = { { 4, 5 } };
    Pair<int, 3> p = { 6, { 7, 8, 9 } };
    View<int> v = { &r, { &p, 0 } };
    v.row->cell[1] += 10;
    printf("%d %d %d\n", r.cell[1], v.pairs[0]->two[2], v.pairs[1] == 0);
    return 0;
}
