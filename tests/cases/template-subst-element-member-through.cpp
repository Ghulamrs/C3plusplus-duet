#include <cstdio>
struct Shape {
    int side;
    Shape *next;
    Shape(int s) : side(s), next(this) {}
    virtual ~Shape() {}
    virtual int area(int scale) const { return side * scale; }
    int twice() { return side * 2; }
    Shape *after() { return next; }
};
struct Square : Shape {
    Square(int s) : Shape(s) {}
    int area(int scale) const { return side * side * scale; }
};
Shape *pick(Shape **from, int n) { return from[n]; }
template <class T> T total(T n) {
    Square a(3);
    Shape b(5);
    Shape *all[2] = { &a, &b }, *row[2][2] = { { &a, &a }, { &b, &a } };
    a.next = &b;
    T s = 0;
    for (T i = 0; i < n; ++i) s += all[i & 1]->area(10) + row[1][i & 1]->twice() + all[0]->area(i);
    return s + all[0]->next->area(n) + all[0]->after()->twice() + (*all)->twice() + pick(all, 1)->area(1);
}
int main() {
    printf("%d %ld\n", total<int>(3), total<long>(2));
    return 0;
}
