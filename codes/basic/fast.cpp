#ifdef _WIN32
/* For Windows */
inline int getchar_unlocked() { return getchar(); }
inline void putchar_unlocked(char _c) { putchar(_c); }
#endif
inline int in() {
    int re = 0; char c = getchar_unlocked();
    bool neg = false;
    while (c == ' ' || c == '\n') c = getchar_unlocked();
    if (c == '-') neg = true, c = getchar_unlocked();
    while (c >= '0' && c <= '9') re = (re << 3) + (re << 1) + c - '0', c = getchar_unlocked();
    return neg ? -re : re;
}
inline void out(int x) {
    char str[20];
    int pos = 0;
    unsigned int u = x;
    if (x < 0) putchar_unlocked('-'), u = 0u - u;
    do {
        str[pos++] = u % 10 + '0';
        u /= 10;
    } while (u);
    while (pos) putchar_unlocked(str[--pos]);
    putchar_unlocked('\n');
}