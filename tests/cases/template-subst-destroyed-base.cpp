// A written destructor of a class template over a base with one of its own: the body, the members, then the base, by the
// class's own object, through a base's pointer, and as the base of another.
extern "C" int printf(const char *, ...);
struct Loud { char c; Loud(char k) : c(k) {} ~Loud() { printf("%c", c); } };
template <class T> struct Plain { T b; Plain() : b(4) {} ~Plain() { printf("P%d", (int)b); } };
template <class T> struct Poly { T b; Poly() : b(5) {} virtual int id() const { return 1; } virtual ~Poly() { printf("V%d", id()); } };
template <class T> struct Over : Plain<T> { T m; Over() : m(6) {} ~Over() { printf("O%d", (int)(m + this->b)); } };
template <class T> struct Beside : Loud { T m; Beside() : Loud('l'), m(7) {} ~Beside() { printf("B%c", c); } };
template <class T> struct Virt : Poly<T> {
    Loud held;
    Virt() : held('h') {}
    int id() const { return 2; }
    ~Virt() { printf("W%d", id()); }
};
template <class T> struct Last : Virt<T> { int id() const { return 3; } virtual ~Last() { printf("L%d", (int)this->id()); } };
int main() {
    { Over<int> a; Beside<char> b; }
    printf(" ");
    { Virt<int> v; Last<double> l; }
    printf(" ");
    Poly<int> *p = new Last<int>();
    delete p;
    printf("\n");
    return 0;
}
