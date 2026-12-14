#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MOD = 1000000007;
const int MX = 1000000000;

int mul(int a, int b) { return (int)((ll)a * b % MOD); }

int countseq(int mnval, int K, int len) {
    if (len <= 0) return 1;
    int succ = MX - mnval;
    vector<int> DP(len + 2), pows(K + 1), powslow(K + 1);
    pows[0] = 1;
    powslow[0] = 1;
    for (int i = 1; i <= K; ++i) {
        pows[i] = mul(pows[i - 1], succ + 1);
        powslow[i] = mul(powslow[i - 1], succ);
    }
    DP[0] = 1;
    DP[1] = 1;
    for (int i = 2; i <= min(K, len); ++i) DP[i] = pows[i - 1];
    if (len < K) return pows[len];
    for (int i = K; i <= len; ++i) {
        DP[i + 1] = DP[i];
        DP[i + 1] = (DP[i + 1] - (ll)DP[i - K] * powslow[K - 1] % MOD + MOD) % MOD;
        DP[i + 1] = mul(DP[i + 1], succ);
        DP[i + 1] = (DP[i + 1] + DP[i]) % MOD;
    }
    return DP[len + 1];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, K;
    cin >> N >> K;
    int M = N - K + 1;
    vector<int> in(M);
    for (int i = 0; i < M; ++i) cin >> in[i];

    vector<pair<int,int>> comp;
    int cur = -1, cnt = 0;
    for (int i = 0; i < M; ++i) {
        if (cur == in[i]) ++cnt;
        else {
            if (cnt) comp.push_back({cur, cnt});
            cur = in[i];
            cnt = 1;
        }
    }
    comp.push_back({cur, cnt});

    int res = 1;
    if ((int)comp.size() == 1) {
        res = countseq(comp[0].first, K, N);
    } else {
        for (int i = 0; i < (int)comp.size(); ++i) {
            int a = comp[i].first, len;
            if (i == 0) {
                if (comp[1].first > comp[0].first) len = comp[0].second - 1;
                else len = comp[0].second + K - 1;
            } else if (i == (int)comp.size() - 1) {
                if (comp[i - 1].first > comp[i].first) len = comp[i].second - 1;
                else len = comp[i].second + K - 1;
            } else {
                if (comp[i - 1].first > comp[i].first) {
                    if (comp[i + 1].first > comp[i].first)
                        len = max(0, comp[i].second - K - 1);
                    else
                        len = comp[i].second - 1;
                } else {
                    if (comp[i + 1].first > comp[i].first)
                        len = comp[i].second - 1;
                    else
                        len = comp[i].second + K - 1;
                }
            }
            res = mul(res, countseq(a, K, len));
        }
    }
    cout << res << '\n';
    return 0;
}
// Time: O(N+K), Memory: O(N+K)
