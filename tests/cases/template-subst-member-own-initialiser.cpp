// Members' own initialisers in a class template with constructors it writes: each of them an entry of every constructor's.
extern "C" int printf(const char *, ...);
struct Part {
    int v;
    Part() : v(1) {}
    Part(int a) : v(a) {}
    ~Part() { printf("~%d ", v); }
};
template <class T> struct Counter {
    Counter() {}
    Counter(T k) : at(k) {}
    int total() const { return at * 100 + next * 10 + size + (last == nullptr); }
    T at = 5;
    T next = at + 1;
    int size = sizeof(T);
    const T *last = nullptr;
};
template <class T> struct Table {
    T first{2};
    T second{first + 1};
    T zero{};
    T row[3] = {};
    T grid[2][2];
    Part part = 4;
    Part plain;
    unsigned flags : 3;
    T made = twice(second);
    Table() : flags(2) {}
    Table(T f) : first(f), grid(), flags(3) { row[1] = f; }
    static T twice(T k) { return T(k + k); }
    int total() const { return first + second * 10 + zero + row[1] * 100 + row[2] + part.v * 1000 + plain.v + flags + made; }
};
template <class T> struct Base {
    T b = T(3);
    Base() {}
    Base(T k) : b(k) {}
};
template <class T> struct Derived : Base<T> {
    T d = this->b + 1;
    Derived() {}
    Derived(T k) : Base<T>(k) {}
};
template <class T> struct Owner {
    T *p = new T(4);
    T seen = *p;
    Owner() {}
    Owner(T k) : seen(k) {}
    ~Owner() { delete p; }
};
int main() {
    Counter<int> a, b(7);
    Counter<short> c;
    printf("%d %d %d\n", a.total(), b.total(), c.total());
    {
        Table<int> t, u(6);
        printf("%d %d\n", t.total(), u.total());
    }
    Derived<int> d, e(8);
    printf("\n%d %d %d %d\n", d.b, d.d, e.b, e.d);
    Owner<int> o, q(9);
    printf("%d %d %d\n", o.seen, q.seen, *q.p);
}
