// new of a class over the parameters no pattern had made: from several values, from none, and from another new.
extern "C" int printf(const char *, ...);
struct Told {
    int v;
    Told(int a = 0) : v(a) {}
    Told(const Told &o) : v(o.v + 100) {}
    ~Told() { printf("~%d ", v); }
};
struct Flat { int v; short w; };
template <class T> struct Node {
    T v;
    Node *next;
    Node(const T &a, Node *n) : v(a), next(n) {}
};
template <class T> struct Zero { T v; int n; Zero() : v(), n(3) {} };
template <class T> struct List {
    Node<T> *head;
    int n;
    List() : head(0), n(0) {}
    ~List() { while (head) { Node<T> *t = head; head = head->next; delete t; } }
    void push(const T &a) { head = new Node<T>(a, head); n++; }
};
template <class T> int pair(const T &a) {
    Node<T> *p = new Node<T>(a, new Node<T>(a, 0));
    Zero<T> *z = new Zero<T>();
    int k = (p->next->next == 0) + z->n;
    delete z;
    delete p->next;
    delete p;
    return k;
}
int main() {
    List<int> a;
    a.push(4), a.push(5);
    List<Told> b;
    b.push(Told(1)), b.push(Told(2));
    Flat f = { 7, 8 };
    List<Flat> c;
    c.push(f);
    printf("%d %d %d %d ", a.head->v, a.head->next->v, b.head->v.v, c.head->v.w);
    printf("%d %d\n", pair(6), pair(Told(9)));
    return 0;
}
