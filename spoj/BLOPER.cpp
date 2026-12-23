#include <bits/stdc++.h>
using namespace std;
int main() {
    int N; long long S;
    if (scanf("%d %lld", &N, &S) != 2) return 0;
    long long total = 1LL * N * (N + 1) / 2;
    if (total + S < 0 || total + S > 2 * total || ((total + S) & 1LL)) { puts("Impossible"); return 0; }
    long long T = (total + S) / 2;
    // expression starts with +1, so remaining numbers 2..N need sum T-1
    long long target = T - 1;
    if (target < 0 || target > total - 1) { puts("Impossible"); return 0; }
    vector<int> par((size_t)target + 1, -1);
    par[0] = 0;
    for (int i = 2; i <= N; ++i) {
        if (i > target) break;
        for (long long s = target; s >= i; --s) {
            if (par[(size_t)s] == -1 && par[(size_t)(s - i)] != -1)
                par[(size_t)s] = i;
        }
    }
    if (par[(size_t)target] == -1) { puts("Impossible"); return 0; }
    vector<char> plus(N + 1, 0);
    long long cur = target;
    while (cur > 0) {
        int i = par[(size_t)cur];
        plus[i] = 1;
        cur -= i;
    }
    string out;
    out.reserve(N * 2 + 5);
    out += '1';
    for (int i = 2; i <= N; ++i) {
        out.push_back(plus[i] ? '+' : '-');
        out += to_string(i);
    }
    puts(out.c_str());
    return 0;
}
