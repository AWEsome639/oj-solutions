// PLCNMGME - Place-name game
// Choose 21 city names so each consonant appears once as first letter and
// once as last letter. Model: directed edges first->last, count perfect
// matchings of the bipartite graph (permanent of the 21x21 adjacency matrix).
#include <iostream>
#include <string>
#include <vector>
#include <cstring>
#include <cctype>
using namespace std;

static const int MOD = 100000007;
static const int K = 21;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    if (!(cin >> N)) return 0;

    int id[26];
    memset(id, -1, sizeof(id));
    int c = 0;
    for (int i = 0; i < 26; ++i) {
        if (i == 0 || i == 4 || i == 8 || i == 14 || i == 20) continue; // a e i o u
        id[i] = c++;
    }

    long long A[K][K];
    memset(A, 0, sizeof(A));
    for (int i = 0; i < N; ++i) {
        string s;
        cin >> s;
        int u = id[tolower((unsigned char)s.front()) - 'a'];
        int v = id[tolower((unsigned char)s.back()) - 'a'];
        if (u < 0 || v < 0) continue;
        A[u][v]++;
    }

    int full = (1 << K) - 1;
    vector<int> pc(full + 1, 0);
    for (int m = 1; m <= full; ++m) pc[m] = pc[m >> 1] + (m & 1);

    vector<int> dp(full + 1, 0);
    dp[0] = 1;
    for (int mask = 0; mask <= full; ++mask) {
        if (!dp[mask]) continue;
        int k = pc[mask];
        for (int j = 0; j < K; ++j) {
            if (mask & (1 << j)) continue;
            if (A[k][j] == 0) continue;
            int nm = mask | (1 << j);
            dp[nm] = (dp[nm] + (long long)dp[mask] * A[k][j]) % MOD;
        }
    }

    cout << dp[full] << '\n';
    return 0;
}
