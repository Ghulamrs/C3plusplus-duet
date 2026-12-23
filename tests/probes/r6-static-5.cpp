extern "C" int printf(const char *, ...);
template <class T> struct Holder { static const char *name; };
template <class T> const char *Holder<T>::name = "holder";
int main() { printf("%s\n", Holder<int>::name); return 0; }
