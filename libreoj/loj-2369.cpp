#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;
const ull INF = (ull)4e18;

int n, k;
vector<int> fix;

ull addc(ull a, ull b) {
    ull r = a + b;
    if (r > INF || r < a) return INF;
    return r;
}

ull countDP() {
    int h = n / 2;
    // dp[cmp][lb][rb][t]
    static ull dp[2][2][2][64], ndp[2][2][2][64];
    memset(dp, 0, sizeof(dp));
    dp[0][0][0][0] = 1;
    for (int j = 0; j < h; j++) {
        memset(ndp, 0, sizeof(ndp));
        vector<int> ca, cb;
        if (fix[j] >= 0) ca.push_back(fix[j]); else { ca.push_back(0); ca.push_back(1); }
        if (fix[n-1-j] >= 0) cb.push_back(fix[n-1-j]); else { cb.push_back(0); cb.push_back(1); }
        for (int cmp = 0; cmp < 2; cmp++)
        for (int lb = 0; lb < 2; lb++)
        for (int rb = 0; rb < 2; rb++)
        for (int t = 0; t <= k; t++) {
            ull v = dp[cmp][lb][rb][t];
            if (!v) continue;
            for (int a : ca) for (int b : cb) {
                int nc = cmp;
                if (cmp == 0) {
                    if (a > b) continue;
                    if (a < b) nc = 1;
                }
                int add = 0;
                if (j > 0) add = (lb != a) + (rb != b);
                int nt = t + add;
                if (nt > k) continue;
                ndp[nc][a][b][nt] = addc(ndp[nc][a][b][nt], v);
            }
        }
        memcpy(dp, ndp, sizeof(dp));
    }
    ull ans = 0;
    if (n % 2 == 1) {
        int mid = h;
        for (int cmp = 0; cmp < 2; cmp++)
        for (int lb = 0; lb < 2; lb++)
        for (int rb = 0; rb < 2; rb++)
        for (int t = 0; t <= k; t++) {
            ull v = dp[cmp][lb][rb][t];
            if (!v) continue;
            vector<int> cm;
            if (fix[mid] >= 0) cm.push_back(fix[mid]); else { cm.push_back(0); cm.push_back(1); }
            for (int m : cm) {
                int add = (n == 1) ? 0 : ((lb != m) + (m != rb));
                int nt = t + add;
                if (nt > k) continue;
                ans = addc(ans, v);
            }
        }
    } else {
        for (int cmp = 0; cmp < 2; cmp++)
        for (int lb = 0; lb < 2; lb++)
        for (int rb = 0; rb < 2; rb++)
        for (int t = 0; t <= k; t++) {
            int nt = t + (lb != rb);
            if (nt > k) continue;
            ans = addc(ans, dp[cmp][lb][rb][t]);
        }
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long i;
    cin >> n >> k >> i;
    fix.assign(n, -1);
    ull total = countDP();
    if (i > (long long)total) {
        cout << "NO SUCH STONE\n";
        return 0;
    }
    for (int pos = 0; pos < n; pos++) {
        fix[pos] = 0;
        ull c = countDP();
        if ((ull)i <= c) {
            // keep 0
        } else {
            i -= (long long)c;
            fix[pos] = 1;
        }
    }
    string out;
    for (int x : fix) out += (x == 0 ? 'I' : 'X');
    cout << out << '\n';
    return 0;
}
