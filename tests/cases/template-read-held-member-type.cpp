// R6: a member body that calls, over no parameter, a function template whose signature is a member type of a class the read
// asks for first (`Bare<int &>::type`): the class is made below the read and the body read again, no candidate read twice.
extern "C" int printf(const char *, ...);

template <class T> struct Bare { typedef T type; };
template <class T> struct Bare<T &> { typedef T type; };
template <class T> typename Bare<T>::type &&give(T &&t) { return static_cast<typename Bare<T>::type &&>(t); }

int g = 7;

template <class T> struct Box {
    T one;
    int first(int w) { return give(w) + one; }
    int second() const;
};
template <class T> int Box<T>::second() const { return give(g) + one; }

int main() {
    Box<int> b = {10};
    Box<char> c = {1};
    printf("%d %d %d\n", b.first(2), b.second(), c.second());
    return 0;
}
