#include <bits/stdc++.h>
using namespace std;
struct Query { int type; long long v; int idx; };
int main() {
    int n, q;
    if (scanf("%d %d", &n, &q) != 2) return 0;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) scanf("%d", &a[i]);
    vector<vector<vector<Query>>> bucket(n + 1, vector<vector<Query>>(n + 1));
    for (int i = 0; i < q; ++i) {
        int tp, l, r;
        long long v;
        scanf("%d %d %d %lld", &tp, &l, &r, &v);
        bucket[l][r].push_back({tp, v, i});
    }
    vector<unsigned long long> ans(q, 0);
    int maxSum = 0;
    for (int x : a) maxSum += x;
    for (int l = 1; l <= n; ++l) {
        vector<uint32_t> dp(maxSum + 1, 0);
        vector<unsigned char> reach(maxSum + 1, 0);
        dp[0] = 1;
        reach[0] = 1;
        int curSum = 0;
        for (int r = l; r <= n; ++r) {
            int v = a[r - 1];
            if (v == 0) {
                for (int s = 0; s <= curSum; ++s) dp[s] = (uint32_t)(dp[s] + dp[s]);
            } else {
                for (int s = curSum; s >= 0; --s) dp[s + v] = (uint32_t)(dp[s + v] + dp[s]);
                curSum += v;
                for (int s = curSum; s >= v; --s)
                    if (reach[s - v]) reach[s] = 1;
            }
            for (const Query &qu : bucket[l][r]) {
                if (qu.type == 1) {
                    if (qu.v > curSum) ans[qu.idx] = 0;
                    else {
                        uint32_t res = dp[(int)qu.v];
                        if (qu.v == 0) res = (uint32_t)(res - 1u);
                        ans[qu.idx] = (unsigned long long)res;
                    }
                } else {
                    long long k = qu.v;
                    long long missing = 0, res = 0;
                    bool found = false;
                    for (int p = 1; p <= curSum; ++p) {
                        if (!reach[p]) {
                            ++missing;
                            if (missing == k) { res = p; found = true; break; }
                        }
                    }
                    if (!found) res = curSum + (k - missing);
                    ans[qu.idx] = (unsigned long long)res;
                }
            }
        }
    }
    string out;
    out.reserve((size_t)q * 12);
    for (int i = 0; i < q; ++i) {
        out += to_string(ans[i]);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
