// A static local whose initialiser is a constant over the parameters holds the binding's value, not the read's
extern "C" int printf(const char *, ...);
struct Marked { enum { number = 7 }; static const int held = 9; };
template <class T> struct Trait { static const int value = 1; };
template <> struct Trait<Marked> { static const int value = 5; };
struct Row { int size, next; };

template <class T> int constant() {
    static const int size = sizeof(T);
    static const unsigned long more = sizeof(T) * 2 + 1;
    static const bool wide = sizeof(T) > 4;
    return size + static_cast<int>(more) * 10 + (wide ? 1000 : 0);
}
template <class T> int counted() {
    static int calls = static_cast<int>(sizeof(T));
    static int aligned = alignof(T);
    return calls++ * 10 + aligned;
}
template <class T> int table() {
    static const int sizes[] = { sizeof(T), 1 };
    static const Row row = { sizeof(T), 2 };
    return sizes[0] * 100 + row.size * 10 + row.next;
}
template <class T> int named() {
    static const int a = Trait<T>::value, b = T::number, c = T::held;
    return a * 100 + b * 10 + c;
}
template <class T> int cast() {
    static const int narrow = static_cast<T>(300), written = T(301);
    return narrow * 100 + written;
}

template <class T> int converted() {
    static const bool past = sizeof(T) - 5 > 0;
    static const signed char low = sizeof(T) + 200;
    static const unsigned long wrapped = sizeof(T) - 5;
    return low * 1000 + past * 10 + (wrapped > 1000);
}

int main() {
    printf("%d %d %d\n", constant<int>(), constant<double>(), constant<char[3]>());
    counted<int>();
    printf("%d %d\n", counted<int>(), counted<short>());
    printf("%d %d\n", table<int>(), table<double>());
    printf("%d %d %d\n", named<Marked>(), cast<char>(), cast<int>());
    printf("%d %d\n", converted<int>(), converted<double>());
}
