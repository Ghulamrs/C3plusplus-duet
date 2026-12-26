// reinterpret_cast of an address or a pointer over the parameter.
extern "C" int printf(const char *, ...);
struct Flat { int v; short w; };
template <class T> const unsigned char *bytes(const T &c) { return reinterpret_cast<const unsigned char *>(&c); }
template <class T> int sum(const T *p) { const unsigned char *b = reinterpret_cast<const unsigned char *>(p + 1); return b - reinterpret_cast<const unsigned char *>(p); }
template <class T> T *back(unsigned char *b) { return reinterpret_cast<T *>(b); }
int main() {
    int a[2] = { 0x01010101, 2 };
    Flat f = { 0x02020202, 3 };
    printf("%d %d %d %d", bytes(a[0])[1], bytes(f)[2], sum(a), sum(&f));
    printf(" %d %d\n", back<int>(reinterpret_cast<unsigned char *>(a))[1], back<Flat>(reinterpret_cast<unsigned char *>(&f))->w);
    return 0;
}
