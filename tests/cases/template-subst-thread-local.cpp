// Thread-local objects of another unit named only in templates: the unit still writes the wrappers that reach them.
extern "C" int printf(const char *, ...);
struct Counted {
    int value;
    Counted(int v);
};
extern thread_local Counted counted;
extern thread_local int plain;
namespace other { extern thread_local long wide; }
template <class T> T twice(T by) {
    const T first = counted.value;
    plain += by;
    counted.value++;
    return first + counted.value;
}
template <class T> struct Reader {
    long read(T by) { return other::wide += by; }
};
int main() {
    Reader<int> r;
    printf("%d %ld\n", twice(2), r.read(3));
    return 0;
}
