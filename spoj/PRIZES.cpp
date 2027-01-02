#include <iostream>
#include <vector>
#include <bitset>
using namespace std;

const int MAXK = 100;

struct Plan {
    int val;
    int wt;
    bitset<MAXK> mask;
};

// Lexicographic comparison of the id lists encoded by two masks.
// The plan containing the smaller first differing id wins.
bool maskLess(const bitset<MAXK>& a, const bitset<MAXK>& b) {
    for (int i = 0; i < MAXK; ++i) {
        if (a[i] != b[i]) return a[i] > b[i];
    }
    return false;
}

// Tie-break: larger value, then smaller weight, then lexicographically smaller id list.
bool better(const Plan& a, const Plan& b) {
    if (a.val != b.val) return a.val > b.val;
    if (a.wt != b.wt) return a.wt < b.wt;
    return maskLess(a.mask, b.mask);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    for (int tc = 1; tc <= T; ++tc) {
        int N, K;
        cin >> N >> K;

        vector<int> W(K), H(K);
        for (int i = 0; i < K; ++i) {
            cin >> W[i] >> H[i];
        }

        // dp[j]: best plan whose total weight equals j.
        vector<Plan> dp(N + 1);
        for (int j = 0; j <= N; ++j) {
            dp[j] = Plan{0, 0, bitset<MAXK>()};
        }

        for (int i = 0; i < K; ++i) {
            int w = W[i], h = H[i];
            bitset<MAXK> bit;
            bit.set(i);
            for (int j = N; j >= w; --j) {
                Plan cand = dp[j - w];
                cand.val += h;
                cand.wt += w;
                cand.mask |= bit;
                if (better(cand, dp[j])) dp[j] = cand;
            }
        }

        Plan best = dp[0];
        for (int j = 1; j <= N; ++j) {
            if (better(dp[j], best)) best = dp[j];
        }

        cout << "Case " << tc << ":\n";
        bool any = false;
        for (int i = 0; i < K; ++i) {
            if (best.mask[i]) {
                cout << (i + 1) << "\n";
                any = true;
            }
        }
        if (!any) cout << 0 << "\n";
    }

    return 0;
}
