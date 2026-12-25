// A function template's casts of a class's element or member, and `sizeof` of a class over its parameter, both known at the instance.
extern "C" int printf(const char *, ...);
template <class T> struct Row {
    T e[4];
    T &operator[](int i) { return e[i]; }
    const T &operator*() const { return e[0]; }
};
template <class T> struct Pair { T first; char second; };

template <class T> int element(T k) {
    Row<T> r, *p = &r;
    r[1] = k;
    r[0] = k + k;
    p->e[2] = 3;
    return (int)r[1] + int(*r) * 10 + static_cast<int>(p->e[2] * 100) + (int)-r[1] * 1000;
}
template <class T> int sized(T k) {
    Pair<T> p = { k, 'a' };
    return (int)sizeof(Row<T>) * 10000 + (int)sizeof(Pair<T>) * 100 + (int)sizeof(p) + (int)(alignof(Pair<T>) > 1) + p.second;
}

int main() {
    printf("%d %d %d\n", element(5), element(2.5), element((short)7));
    printf("%d %d\n", sized('b'), sized(1.5f));
    return 0;
}
