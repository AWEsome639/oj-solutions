#include <bits/stdc++.h>
using namespace std;

// Read integer
inline void read_int(long long &x) {
    x = 0;
    int c = getchar();
    bool neg = false;
    while (c < '0' || c > '9') {
        if (c == '-') neg = true;
        c = getchar();
    }
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = getchar();
    }
    if (neg) x = -x;
}

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        long long x1, y1, x2, y2, r1, r2;
        read_int(x1); read_int(y1); read_int(x2); read_int(y2); read_int(r1); read_int(r2);

        long long dx = x1 - x2;
        long long dy = y1 - y2;
        __int128 d2 = (__int128)dx * dx + (__int128)dy * dy;

        long long a = r1 - r2;
        if (a < 0) a = -a;
        long long b = r1 + r2;

        __int128 a2 = (__int128)a * a;
        __int128 b2 = (__int128)b * b;

        if (d2 <= b2) {
            puts("YES");
        } else {
            puts("NO");
        }
    }
    return 0;
}
