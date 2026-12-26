// A template's local of an unnamed class or union whose members hold the parameter, made for each binding.
extern "C" int printf(const char *, ...);

template <class T> struct Pair { T a, b; };

template <class T> int joined(T k) {
    union { T t; unsigned char low; } u;
    u.t = 0;
    u.t = k;
    return (int)(u.t + sizeof(u));
}
template <class T> int apart(T *p, T k) {
    struct { T *at; T held[2]; int n; } s, *q = &s;
    s.at = p;
    q->held[1] = k;
    q->n = (int)sizeof(s.held);
    *s.at = k;
    return (int)(*q->at + s.held[1] + q->n);
}
template <class T> int twice(T k) {
    int sum = 0;
    { struct { T v; } a; a.v = k; sum += (int)a.v; }
    { struct { char c; T v; } a; a.v = k; sum += (int)(a.v + sizeof(a)); }
    return sum;
}

int main() {
    int i = 0;
    short s = 0;
    printf("%d %d\n", joined(5), joined((short)6));
    printf("%d %d\n", apart(&i, 7), apart(&s, (short)8));
    printf("%d %d\n", twice(1), twice((short)2));
    return 0;
}
