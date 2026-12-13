#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007;

int main() {
    int N, K;
    scanf("%d%d", &N, &K);
    unordered_map<string, long long> cur;
    cur.reserve(K * 2);
    for (int i = 1; i <= N; i++) {
        unordered_map<string, long long> nxt;
        nxt.reserve(K * 2);
        for (int j = 0; j < K; j++) {
            string s;
            cin >> s;
            if (i == 1) {
                nxt[s] = (nxt[s] + 1) % MOD;
            } else {
                int L = (int)s.size();
                string p1 = s.substr(0, L - 1);
                string p2 = s.substr(1, L - 1);
                long long ways = 0;
                auto it1 = cur.find(p1);
                if (it1 != cur.end()) ways += it1->second;
                if (p2 != p1) {
                    auto it2 = cur.find(p2);
                    if (it2 != cur.end()) ways += it2->second;
                }
                nxt[s] = (nxt[s] + ways % MOD) % MOD;
            }
        }
        cur.swap(nxt);
    }
    long long ans = 0;
    for (auto &p : cur) ans = (ans + p.second) % MOD;
    printf("%lld\n", ans);
    return 0;
}
// Time: O(N^2 K), Memory: O(K)
