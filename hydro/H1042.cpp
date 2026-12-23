#include <bits/stdc++.h>
using namespace std;

static const int MAXJ = 25;
long long v[MAXJ + 1];

inline int readInt() {
    int x = 0, f = 1;
    char c = getchar();
    while (c < '0' || c > '9') {
        if (c == '-') f = -1;
        c = getchar();
    }
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = getchar();
    }
    return x * f;
}

int main() {
    v[1] = 1;
    long long p3 = 1;
    for (int j = 2; j <= MAXJ; ++j) {
        p3 *= 3;
        v[j] = v[j - 1] + p3;
    }

    int n = readInt();
    int ans = 0;
    int prevJ = 1;
    long long prevA = readInt();
    ans = max(ans, prevJ);

    for (int i = 1; i < n; ++i) {
        long long A = readInt();
        int j;
        if (prevJ <= 20) {
            if (A > prevA) {
                j = 1;
                while (j <= prevJ && A + v[j] <= prevA + v[prevJ]) ++j;
                if (j > prevJ) j = prevJ + 1;
            } else {
                j = prevJ + 1;
                while (j <= MAXJ && A + v[j] <= prevA + v[prevJ]) ++j;
            }
        } else {
            if (A > prevA) {
                j = prevJ;
            } else {
                j = prevJ + 1;
            }
        }
        prevA = A;
        prevJ = j;
        if (j > ans) ans = j;
    }

    printf("%d\n", ans);
    return 0;
}
