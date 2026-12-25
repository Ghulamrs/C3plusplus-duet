// Nested classes of a class template with defaulted, deleted, virtual, constexpr and befriended members, and member templates beside them.
extern "C" int printf(const char *, ...);
struct Traced { int id; Traced() : id(1) {} Traced(const Traced &o) : id(o.id + 1) {} ~Traced() { printf("end\n"); } };
template <class T> class List {
    class Node {
        friend class List;
        T v;
        Node *next;
    public:
        Node() = default;
        Node(const Node &) = delete;
        Node(const T &x, Node *n) : v(x), next(n) {}
    };
    struct Visitor {
        typedef T seen_type;
        using plain = int;
        plain count;
        Visitor() : count(0) {}
        Visitor(const Visitor &) = default;
        virtual ~Visitor() {}
        virtual void see(const T &) { count++; }
        int kind(int k) const { switch (k) { case 0: return count; default: return -1; } }
    };
    struct Limit { int most; constexpr Limit(int k) : most(k) {} static constexpr int none = 99; };
    Node *head;
    Node spare;
    Limit limit;
public:
    List() : head(nullptr), limit(Limit::none) {}
    ~List() { while (head != nullptr) { Node *n = head; head = n->next; delete n; } }
    void push(const T &x) { head = new Node(x, head); }
    int count(int k) const {
        Visitor v;
        for (Node *n = head; n != nullptr; n = n->next) v.see(n->v);
        Visitor w(v);
        return w.kind(k) + limit.most;
    }
    template <class F> int each(F f) const { int n = 0; for (const Node *p = head; p != nullptr; p = p->next) n += f(p->v); return n; }
};
struct Add { int operator()(int v) const { return v; } int operator()(const Traced &v) const { return v.id * 10; } };
int main() {
    List<int> a;
    a.push(3);
    a.push(4);
    printf("%d %d %d\n", a.count(0), a.count(1), a.each(Add()));
    List<Traced> b;
    b.push(Traced());
    printf("%d %d\n", b.count(0), b.each(Add()));
    return 0;
}
