// new of a class nested in the class template: by its constructors, none, a copy, or as an array.
extern "C" int printf(const char *, ...);
struct Told { int v; Told(int a = 0) : v(a) {} Told(const Told &o) : v(o.v + 100) {} ~Told() { printf("~%d ", v); } };
struct Flat { int v; short w; };
template <class T> struct L {
  struct Node { T v; Node *n; int k; Node(const T &a, Node *b) : v(a), n(b), k(1) {} Node(const T &a, int) : v(a), n(0), k(2) {} Node() : v(), n(0), k(3) {} };
  struct Pod { T v; Pod *n; };
  Node *h; int c;
  void add(const T &v) { h = new Node(v, h); }
  void add2(const T &v) { h = new Node(v, 5); }
  Node *none() { return new Node(); }
  Node *none2() { return new Node; }
  Node *cp(const Node &o) { return new Node(o); }
  Pod *pod() { return new Pod(); }
  Pod *pod2() { Pod *p = new Pod; p->n = 0; return p; }
  Pod *pods(int n) { return new Pod[n]; }
  Node *nodes(int n) { return new Node[n]; }
  void drop(Node *p) { delete p; }
  void drops(Node *p) { delete[] p; }
};
template <class T> int all(const T &t) { L<T> l; l.h = 0; l.add(t); int r = l.h->k; l.add2(t); r = r * 10 + l.h->k; typename L<T>::Node *p = l.none(), *q = l.none2(), *c = l.cp(*l.h), *a = l.nodes(2); r = r * 10 + p->k + q->k + c->k + a[1].k; l.drop(p); l.drops(a); r += l.pod()->n == 0; r += l.pod2()->n == 0; l.pods(3); return r; }
int main() { printf("%d ", all(1)); printf("%d ", all(Told(4))); printf("%d\n", all(Flat())); return 0; }
