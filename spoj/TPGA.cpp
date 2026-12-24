#include <bits/stdc++.h>
using namespace std;
static const int MOD = 1000000007;
static inline int readInt() {
    int x = 0, c = getchar();
    while (c < '0' || c > '9') c = getchar();
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getchar(); }
    return x;
}
int main() {
    int t = readInt();
    vector<int> Ns(t);
    vector<vector<int>> perms(t);
    int maxN = 0;
    for (int i = 0; i < t; ++i) {
        int N = readInt();
        Ns[i] = N;
        perms[i].resize(N);
        for (int j = 0; j < N; ++j) perms[i][j] = readInt();
        if (N > maxN) maxN = N;
    }
    vector<int> fact(maxN + 1);
    fact[0] = 1;
    for (int i = 1; i <= maxN; ++i) fact[i] = (long long)fact[i - 1] * i % MOD;
    string out;
    for (int idx = 0; idx < t; ++idx) {
        int N = Ns[idx];
        vector<int> bit(N + 1);
        for (int i = 1; i <= N; ++i) bit[i] = i & -i;
        auto add = [&](int x) { for (; x <= N; x += x & -x) bit[x]--; };
        auto sum = [&](int x) { int s = 0; for (; x > 0; x -= x & -x) s += bit[x]; return s; };
        long long rank = 1;
        for (int i = 0; i < N; ++i) {
            int x = perms[idx][i];
            int less = sum(x - 1);
            rank = (rank + (long long)less * fact[N - 1 - i]) % MOD;
            add(x);
        }
        out += to_string(rank);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
