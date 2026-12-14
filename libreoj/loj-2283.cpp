#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int N;
ll K;
vector<int> a; // label at each position

struct FenwickMax {
    vector<int> t;
    FenwickMax(int n) : t(n+2, 0) {}
    void update(int i, int v) {
        for (; i < (int)t.size(); i += i & -i) t[i] = max(t[i], v);
    }
    int query(int i) {
        int r = 0;
        for (; i > 0; i -= i & -i) r = max(r, t[i]);
        return r;
    }
};

struct FenwickSum {
    int N;
    vector<ll> t;
    ll cap;
    FenwickSum(int n, ll c) : N(n), t(n+2, 0), cap(c) {}
    void addLabel(int label, ll v) {
        int i = N - label + 1; // reversed index
        for (; i < (int)t.size(); i += i & -i) {
            if (t[i] < cap) t[i] = min(cap, t[i] + v);
        }
    }
    // sum of counts stored for labels strictly greater than `label`
    ll greater(int label) {
        // reversed index of label is N-label+1; larger labels have smaller rev
        int i = N - label;
        __int128 r = 0;
        for (; i > 0; i -= i & -i) r += t[i];
        return (ll)(r > cap ? cap : r);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> N >> K;
    a.resize(N+1);
    for (int i = 1; i <= N; i++) cin >> a[i];

    vector<int> lis(N+1, 0);
    int best = 0;
    {
        FenwickMax fm(N);
        for (int i = N; i >= 1; i--) {
            // max lis among labels > a[i]
            int rev = N - a[i] + 1;
            lis[i] = 1 + fm.query(rev - 1);
            fm.update(rev, lis[i]);
            best = max(best, lis[i]);
        }
    }

    ll cap = K + 1;
    vector<ll> dp(N+1, 0);
    // level 1: dp = 1
    for (int i = 1; i <= N; i++) if (lis[i] == 1) dp[i] = 1;

    for (int L = 2; L <= best; L++) {
        FenwickSum fs(N, cap);
        // scan right to left: fs holds nodes of level L-1 at positions > i
        for (int i = N; i >= 1; i--) {
            if (lis[i] == L - 1) fs.addLabel(a[i], dp[i]);
            else if (lis[i] == L) dp[i] = fs.greater(a[i]);
        }
    }

    // reconstruct K-th lexicographically largest LIS
    vector<int> kept(N+1, 1); // 1 = shouted (in S), 0 = kept (in U)
    int prevPos = 0;
    int prevLabel = 0;
    ll rem = K;
    for (int L = best; L >= 1; L--) {
        // candidates of this level, label descending
        vector<int> cand;
        for (int i = 1; i <= N; i++) if (lis[i] == L) cand.push_back(i);
        sort(cand.begin(), cand.end(), [&](int x, int y) {
            return a[x] > a[y];
        });
        int chosen = -1;
        for (int idx : cand) {
            if (idx <= prevPos || a[idx] <= prevLabel) continue;
            if (dp[idx] < rem) {
                rem -= dp[idx];
            } else {
                chosen = idx;
                break;
            }
        }
        prevPos = chosen;
        prevLabel = a[chosen];
        kept[a[chosen]] = 0;
    }

    vector<int> ans;
    for (int i = 1; i <= N; i++) if (kept[i]) ans.push_back(i);
    cout << ans.size() << "\n";
    for (int x : ans) cout << x << "\n";
    return 0;
}
