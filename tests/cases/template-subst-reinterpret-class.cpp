// reinterpret_cast of one class's pointer to another's, neither a base of the other.
extern "C" int printf(const char *, ...);
void say(double v) { printf("%g ", v); }
struct Bytes { int word[2]; };
template <class T> struct Slot { T value; int more; };
template <class T> int firstWord(Slot<T> *s) { return reinterpret_cast<Bytes *>(s)->word[0]; }
template <class T> const Bytes *bytesOf(const Slot<T> *s) { return reinterpret_cast<const Bytes *>(s); }
int main() {
    Slot<int> i = { 5, 9 };
    Slot<unsigned> u = { 77, 8 };
    say(firstWord(&i)), say(bytesOf(&i)->word[1]);
    say(firstWord(&u)), say(bytesOf(&u)->word[1]);
    printf("\n");
    return 0;
}
