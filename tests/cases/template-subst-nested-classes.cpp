// Classes nested in a class template: under any access, by `class` or `struct`, named by members, statics and typedefs.
extern "C" int printf(const char *, ...);
void say(double v) { printf("%g ", v); }
template <class T> struct Hold { T v; T get() const { return v; } };
template <class T> class List {
    class Node {
    public:
        T value;
        Node *next;
        T twice() const { return value + value; }
    };
    struct Tail { Node *at; int count; };
    Node a_, b_, c_;
    Node *head_;
    Tail tail_;
public:
    typedef Node *link;
    class iterator {
        Node *at_;
    public:
        explicit iterator(Node *n) : at_(n) {}
        T &operator*() const { return at_->value; }
        iterator &operator++() { at_ = at_->next; return *this; }
        bool operator!=(const iterator &o) const { return at_ != o.at_; }
    };
    List() : head_(0) { tail_.at = 0; tail_.count = 0; }
    void add(const T &v) {
        Node *n = tail_.count == 0 ? &a_ : tail_.count == 1 ? &b_ : &c_;
        n->value = v, n->next = head_, head_ = n;
        if (tail_.count++ == 0) tail_.at = n;
    }
    iterator begin() { return iterator(head_); }
    iterator end() { return iterator(0); }
    T last() const { return tail_.at->twice(); }
    link raw() { return head_; }
    static int count(iterator a, const iterator &b) { int n = 0; for (; a != b; ++a) n++; return n; }
};
template <class T, int N> struct Grid {
private:
    struct Row { T cell[N]; Hold<T> held; T sum() const { T t = held.get(); for (int i = 0; i < N; i++) t += cell[i]; return t; } };
    Row a_, b_;
public:
    Grid() { a_.held.v = b_.held.v = T(); for (int i = 0; i < N; i++) a_.cell[i] = b_.cell[i] = static_cast<T>(i + 1); }
    T sum(int r) const { return r == 0 ? a_.sum() : b_.sum() + b_.cell[0]; }
};
int main() {
    List<int> l;
    l.add(3), l.add(4), l.add(5);
    int t = 0;
    for (List<int>::iterator i = l.begin(); i != l.end(); ++i) t = t * 10 + *i;
    say(t), say(l.last()), say(l.raw()->twice()), say(List<int>::count(l.begin(), l.end()));
    List<double> d;
    d.add(1.5), d.add(2.25);
    say(d.last()), say(*d.begin()), say(List<double>::count(d.begin(), d.end()));
    Grid<int, 3> g;
    Grid<char, 5> c;
    say(g.sum(0)), say(g.sum(1)), say(c.sum(0)), say(sizeof(g)), say(sizeof(c));
    printf("\n");
    return 0;
}
