// `= default` on each special member of a class template: with others written, protected, virtual and in a nested class.
extern "C" int printf(const char *, ...);
struct Traced {
    int id;
    Traced() : id(1) {}
    Traced(const Traced &o) : id(o.id + 1) {}
    Traced(Traced &&o) : id(o.id + 10) {}
    Traced &operator=(const Traced &o) { id = o.id + 2; return *this; }
    Traced &operator=(Traced &&o) { id = o.id + 20; return *this; }
    ~Traced() { printf("end\n"); }
};
template <class T> struct All {
    T v;
    All() = default;
    All(const All &) = default;
    All(All &&) = default;
    All &operator=(const All &) = default;
    All &operator=(All &&) = default;
    ~All() = default;
};
template <class T> struct Base {
    T v;
    Base() = default;
    explicit Base(const T &x) : v(x) {}
    Base(const Base &) = default;
    virtual ~Base() = default;
    virtual int kind() const { return 1; }
};
template <class T> struct Derived : Base<T> {
    T w;
    Derived() = default;
    ~Derived() override = default;
    int kind() const override { return 2; }
};
template <class T> struct Moves {
    T *p;
    Moves(T *q) : p(q) {}
    Moves(Moves &&) = default;
    Moves &operator=(Moves &&) = default;
};
template <class T> class Guarded {
protected:
    Guarded() = default;
public:
    T v;
};
template <class T> struct Open : Guarded<T> {};
template <class T> struct List {
    struct Node { T v; Node *next; Node() = default; Node(const Node &) = delete; };
    Node *head;
    List() : head(new Node()) { head->next = nullptr; }
    ~List() { delete head; }
};
template <class T> int all() {
    All<T> a, b(a), c;
    c = b;
    a = b;
    return a.v.id + b.v.id * 100 + c.v.id * 10000;
}
template <class T> int kinds() {
    Base<T> one, two(one);
    Base<T> *p = new Derived<T>();
    int n = p->kind() * 10 + one.kind() + two.v.id * 100;
    delete p;
    return n;
}
int main() {
    printf("%d\n", all<Traced>());
    printf("%d\n", kinds<Traced>());
    int x = 4;
    Moves<int> m(&x), n(nullptr);
    n = Moves<int>(&x);
    Open<Traced> o;
    List<Traced> l;
    printf("%d %d %d %d\n", *m.p, *n.p, o.v.id, l.head->next == nullptr);
    return 0;
}
