#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ABC233 C: product of chosen numbers must equal X.
// DFS over bags carrying the remaining quotient rem (initially X). From bag i
// we may only pick a ball a with rem % a == 0, then continue with rem / a.
// Balls are distinct even with equal values, so every ball is iterated.
// The total number of leaf paths is prod(L_i) <= 1e5, so this is easily fast.
static int N;
static ll X;
static vector<vector<ll> > bags;
static long long ans = 0;

static void dfs(int i, ll rem) {
    if (i == N) {
        if (rem == 1) ++ans;
        return;
    }
    const vector<ll>& b = bags[i];
    for (size_t j = 0; j < b.size(); ++j) {
        ll a = b[j];
        if (rem % a == 0) dfs(i + 1, rem / a);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!(cin >> N >> X)) return 0;
    bags.assign(N, vector<ll>());
    for (int i = 0; i < N; ++i) {
        int L;
        cin >> L;
        bags[i].resize(L);
        for (int j = 0; j < L; ++j) cin >> bags[i][j];
    }
    dfs(0, X);
    cout << ans << '\n';
    return 0;
}
