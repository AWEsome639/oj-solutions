#include <bits/stdc++.h>
using namespace std;
static long long nextLL() {
    int c = getchar_unlocked();
    while (c != '-' && (c < '0' || c > '9')) { if (c == EOF) return 0; c = getchar_unlocked(); }
    int sign = 1;
    if (c == '-') { sign = -1; c = getchar_unlocked(); }
    long long x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getchar_unlocked(); }
    return sign * x;
}
int main() {
    int T = (int)nextLL();
    string out;
    while (T--) {
        int N = (int)nextLL();
        vector<pair<long long, long long>> v;
        v.reserve(N);
        for (int i = 0; i < N; ++i) {
            long long x = nextLL(), y = nextLL();
            v.push_back({y - x, min(x, y)});
        }
        sort(v.begin(), v.end());
        long long nim = 0;
        int parity = N & 1;
        for (int i = 0; i < N; ++i) {
            if (((i + 1) & 1) == parity) nim ^= v[i].second;
        }
        out += (nim ? "Yes\n" : "No\n");
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
