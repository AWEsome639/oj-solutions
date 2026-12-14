#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll NEG = -(1LL << 60);

ll val[26];
int rnk[256];
char letter[26];

void initVal() {
    val[0] = 1;          // A
    val[1] = 5;          // B
    val[2] = 10;         // C
    val[3] = 50;         // D
    val[4] = 100;        // E
    val[5] = 500;        // F
    val[6] = 1000;       // G
    val[7] = 5000;       // H
    val[8] = 10000;      // I
    val[9] = 50000;      // J
    val[10] = 100000;    // K
    val[11] = 500000;    // L
    val[12] = 1000000;   // M
    val[13] = 5000000;   // N
    val[14] = 10000000;  // O
    val[15] = 50000000;  // P
    val[16] = 100000000; // Q
    val[17] = 500000000; // R
    val[18] = 1000000000LL; // S
    val[19] = 5000000000LL; // T
    val[20] = 10000000000LL; // U
    val[21] = 50000000000LL; // V
    val[22] = 100000000000LL; // W
    val[23] = 500000000000LL; // X
    val[24] = 1000000000000LL; // Y
    val[25] = 5000000000000LL; // Z
    for (int i = 0; i < 26; ++i) letter[i] = char('A' + i);
}

int main() {
    initVal();
    int t; scanf("%d", &t);
    while (t--) {
        static char s[300005];
        scanf("%s", s);
        int n = strlen(s);
        // dp[M]: best value of processed suffix, right-max rank M (0..25, 26 = none)
        vector<ll> dp(27, NEG), ndp(27, NEG);
        dp[26] = 0;
        // choice recording: for position i and resulting state
        vector<array<int, 27>> pick(n), nxt(n);
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < 27; ++j) { pick[i][j] = -1; nxt[i][j] = -1; }
        }
        for (int i = n - 1; i >= 0; --i) {
            fill(ndp.begin(), ndp.end(), NEG);
            for (int M = 0; M < 27; ++M) {
                if (dp[M] == NEG) continue;
                if (s[i] == '?') {
                    for (int r = 0; r < 26; ++r) {
                        ll g = (r >= M || M == 26) ? val[r] : -val[r];
                        int nM = (M == 26) ? r : max(M, r);
                        if (dp[M] + g > ndp[nM]) {
                            ndp[nM] = dp[M] + g;
                            pick[i][nM] = r;
                            nxt[i][nM] = M;
                        }
                    }
                } else {
                    int r = s[i] - 'A';
                    ll g = (r >= M || M == 26) ? val[r] : -val[r];
                    int nM = (M == 26) ? r : max(M, r);
                    if (dp[M] + g > ndp[nM]) {
                        ndp[nM] = dp[M] + g;
                        pick[i][nM] = r;
                        nxt[i][nM] = M;
                    }
                }
            }
            dp.swap(ndp);
        }
        int bestM = 0;
        for (int M = 1; M < 27; ++M) if (dp[M] > dp[bestM]) bestM = M;
        printf("%lld\n", dp[bestM]);
        string ans(n, '?');
        int M = bestM;
        for (int i = 0; i < n; ++i) {
            ans[i] = letter[pick[i][M]];
            M = nxt[i][M];
        }
        printf("%s\n", ans.c_str());
    }
    return 0;
}
// Time: O(S * 27 * 26), Memory: O(S * 27)
