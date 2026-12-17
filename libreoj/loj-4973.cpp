#include <bits/stdc++.h>
using namespace std;

namespace IO {
    static const int SZ = 1 << 22;
    char buf[SZ];
    int idx, size;
    inline char getc() {
        if (idx >= size) { size = (int)fread(buf, 1, SZ, stdin); idx = 0; if (!size) return 0; }
        return buf[idx++];
    }
    template<class T> bool readInt(T &out) {
        char c; T sign = 1;
        do { c = getc(); if (!c) return false; } while (c <= ' ');
        if (c == '-') { sign = -1; c = getc(); }
        T val = 0;
        while (c >= '0' && c <= '9') { val = val * 10 + (c - '0'); c = getc(); }
        out = val * sign;
        return true;
    }
}

int main() {
    int n, d; long long p;
    if (!IO::readInt(n)) return 0;
    IO::readInt(p); IO::readInt(d);
    vector<long long> pref(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        long long w; IO::readInt(w);
        pref[i] = pref[i - 1] + w;
    }
    vector<long long> W(n + 2, 0);
    int maxj = n - d + 1;
    for (int j = 1; j <= maxj; j++)
        W[j] = pref[j + d - 1] - pref[j - 1];
    vector<int> q(n + 2);
    int head = 0, tail = 0;
    int ans = d;
    int l = 1;
    for (int r = d; r <= n; r++) {
        int j = r - d + 1;
        while (tail > head && W[q[tail - 1]] <= W[j]) tail--;
        q[tail++] = j;
        while (head < tail && q[head] < l) head++;
        while (l <= j) {
            long long rem = pref[r] - pref[l - 1] - W[q[head]];
            if (rem <= p) break;
            l++;
            while (head < tail && q[head] < l) head++;
        }
        if (r - l + 1 > ans) ans = r - l + 1;
    }
    printf("%d\n", ans);
    return 0;
}
