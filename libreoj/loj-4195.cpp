#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    long long M;
    cin >> N >> M;
    vector<long long> S(N), E(N);
    for (int i = 0; i < N; ++i) {
        long long s, e;
        cin >> s >> e;
        S[i] = s;
        E[i] = (e > s) ? e : e + M;
    }
    int n2 = 2 * N;
    vector<long long> s2(n2), e2(n2);
    for (int i = 0; i < N; ++i) {
        s2[i] = S[i];
        e2[i] = E[i];
        s2[i + N] = S[i] + M;
        e2[i + N] = E[i] + M;
    }
    vector<int> ord(n2);
    iota(ord.begin(), ord.end(), 0);
    sort(ord.begin(), ord.end(), [&](int a, int b) {
        if (s2[a] != s2[b]) return s2[a] < s2[b];
        return e2[a] > e2[b];
    });
    vector<long long> Ss(n2), Es(n2);
    vector<int> where(n2);
    for (int i = 0; i < n2; ++i) {
        Ss[i] = s2[ord[i]];
        Es[i] = e2[ord[i]];
        where[ord[i]] = i;
    }
    vector<int> prefArg(n2);
    vector<long long> prefMax(n2);
    for (int i = 0; i < n2; ++i) {
        if (i == 0 || Es[i] > prefMax[i - 1]) {
            prefMax[i] = Es[i];
            prefArg[i] = i;
        } else {
            prefMax[i] = prefMax[i - 1];
            prefArg[i] = prefArg[i - 1];
        }
    }
    vector<int> nxt(n2);
    for (int i = 0; i < n2; ++i) {
        int hi = upper_bound(Ss.begin(), Ss.end(), Es[i]) - Ss.begin() - 1;
        nxt[i] = prefArg[hi];
    }
    int LOG = 1;
    while ((1 << LOG) <= N) ++LOG;
    vector<vector<int>> up(LOG, vector<int>(n2));
    vector<vector<long long>> ep(LOG, vector<long long>(n2));
    for (int i = 0; i < n2; ++i) {
        up[0][i] = nxt[i];
        ep[0][i] = Es[nxt[i]];
    }
    for (int k = 1; k < LOG; ++k) {
        for (int i = 0; i < n2; ++i) {
            up[k][i] = up[k - 1][up[k - 1][i]];
            ep[k][i] = ep[k - 1][up[k - 1][i]];
        }
    }
    int ans = N + 1;
    for (int i = 0; i < N; ++i) {
        long long target = S[i] + M;
        int idx = where[i];
        if (Es[idx] >= target) { ans = min(ans, 1); continue; }
        int cnt = 1;
        for (int k = LOG - 1; k >= 0; --k) {
            if (ep[k][idx] < target) {
                cnt += (1 << k);
                idx = up[k][idx];
            }
        }
        if (ep[0][idx] >= target) {
            cnt += 1;
            ans = min(ans, cnt);
        }
    }
    if (ans > N) cout << -1 << "\n";
    else cout << ans << "\n";
    return 0;
}
// Time: O(N log N), Memory: O(N log N)
