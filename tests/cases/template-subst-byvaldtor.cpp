// R5: a by-value parameter of a class with a destructor, passed by address on Itanium and held as a reference there,
// made from the read; on Itanium the caller destroys it, on Microsoft the callee (make_pair's shape).
#define LF_BALANCE_ONLY
#include "lifetime.h"

struct Box { int v; Box(int x); Box(const Box &o); ~Box(); };
Box::Box(int x) : v(x) { lfBuilt(this, "Box"); }
Box::Box(const Box &o) : v(o.v) { lfBuilt(this, "Box"); }
Box::~Box() { lfGone(this, "Box"); }

template <class A, class B> int sum(A a, B b) { return a.v + b; }
template <class A> A pass(A a) { return a; }

int main() {
    lfWatch();
    Box b(4);
    printf("%d\n", sum(b, 3));
    printf("%d\n", pass(Box(9)).v);
    return 0;
}
