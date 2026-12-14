#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;
const ull MOD = 2147483648ULL;

int W, K;
vector<vector<int>> C;

void buildCombo() {
    C.assign(W + 1, vector<int>(K + 1, 0));
    C[0][0] = 1;
    for (int i = 1; i <= W; ++i) {
        C[i][0] = 1;
        for (int j = 1; j <= K; ++j) {
            C[i][j] = (int)(((ull)C[i - 1][j - 1] + C[i - 1][j]) % MOD);
        }
    }
}

struct BIT {
    int n;
    vector<ull> t;
    BIT(int n) : n(n), t(n + 2, 0) {}
    void add(int p, ull v) {
        for (; p <= n; p += p & -p) t[p] = (t[p] + v) % MOD;
    }
    ull sum(int p) {
        ull r = 0;
        for (; p > 0; p -= p & -p) r = (r + t[p]) % MOD;
        return r;
    }
    ull range(int l, int r) {
        if (l > r) return 0;
        return (sum(r) - sum(l - 1) + MOD) % MOD;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long N, M;
    cin >> N >> M;
    cin >> W;
    vector<long long> X(W), Y(W);
    vector<long long> ys;
    for (int i = 0; i < W; ++i) {
        cin >> X[i] >> Y[i];
        ys.push_back(Y[i]);
    }
    cin >> K;
    sort(ys.begin(), ys.end());
    ys.erase(unique(ys.begin(), ys.end()), ys.end());
    int YC = (int)ys.size();

    map<long long, vector<int>> rows;
    vector<int> totalCol(YC + 1, 0);
    for (int i = 0; i < W; ++i) {
        int yc = (int)(lower_bound(ys.begin(), ys.end(), Y[i]) - ys.begin()) + 1;
        rows[X[i]].push_back(yc);
        totalCol[yc]++;
    }

    buildCombo();
    BIT bit(YC);
    vector<int> above(YC + 1, 0);
    vector<ull> w(YC + 1, 0);

    auto weight = [&](int yc) -> ull {
        int up = above[yc], down = totalCol[yc] - above[yc];
        return (ull)C[up][K] * C[down][K] % MOD;
    };

    ull ans = 0;
    for (auto &kv : rows) {
        vector<int> &col = kv.second;
        sort(col.begin(), col.end());
        int t = (int)col.size();
        ull seg = bit.range(1, col[0] - 1);
        ans = (ans + (ull)C[0][K] * C[t][K] % MOD * seg) % MOD;
        for (int j = 0; j < t - 1; ++j) {
            seg = bit.range(col[j] + 1, col[j + 1] - 1);
            int left = j + 1, right = t - left;
            ans = (ans + (ull)C[left][K] * C[right][K] % MOD * seg) % MOD;
        }
        seg = bit.range(col.back() + 1, YC);
        ans = (ans + (ull)C[t][K] * C[0][K] % MOD * seg) % MOD;
        for (int yc : col) {
            bit.add(yc, MOD - w[yc]);
            above[yc]++;
            w[yc] = weight(yc);
            bit.add(yc, w[yc]);
        }
    }
    cout << ans << '\n';
    return 0;
}
// Time: O(W log W), Memory: O(W K)
