#include <cstdio>
#include <cstring>
#include <vector>
using namespace std;

static char obuf[1 << 22];
static size_t opos = 0;
static inline void oflush() { fwrite(obuf, 1, opos, stdout); opos = 0; }
static inline void putInt(int x) {
    char tmp[12];
    int len = 0;
    if (x == 0) tmp[len++] = '0';
    while (x > 0) { tmp[len++] = char('0' + x % 10); x /= 10; }
    while (len > 0) obuf[opos++] = tmp[--len];
}
static inline void putChar(char c) { obuf[opos++] = c; }

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<int> E, O;
    for (int v = 0; v < n; v += 2) E.push_back(v);
    for (int v = 1; v < n; v += 2) O.push_back(v);
    int e = (int)E.size(), o = (int)O.size();
    long long t = (long long)e * e + (long long)o * o;
    putInt((int)t); putChar('\n');
    for (int j = 0; j < e; j++) {
        int c = E[j];
        for (int i = 0; i < e; i++) {
            putInt(E[i] + 1); putChar(' ');
            putInt(E[(i + j) % e] + 1); putChar(' ');
            putInt(c + 1); putChar('\n');
            if (opos > (1 << 22) - 64) oflush();
        }
    }
    for (int j = 0; j < o; j++) {
        int c = O[j];
        for (int i = 0; i < o; i++) {
            putInt(O[i] + 1); putChar(' ');
            putInt(O[(i + j) % o] + 1); putChar(' ');
            putInt(c + 1); putChar('\n');
            if (opos > (1 << 22) - 64) oflush();
        }
    }
    oflush();
    return 0;
}
