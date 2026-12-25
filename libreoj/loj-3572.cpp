#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct BIT {
    int n; vector<ll> t;
    BIT(int n): n(n), t(n + 1, 0) {}
    void add(int i, ll v) { for (; i <= n; i += i & -i) t[i] += v; }
    ll sum(int i) const { ll s = 0; for (; i > 0; i -= i & -i) s += t[i]; return s; }
};
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    static char buf[200005];
    if (scanf("%s", buf) != 1) return 0;
    string S(buf);
    int L = 2 * n;
    vector<int> occ[26];
    for (int i = 0; i < L; i++) occ[S[i] - 'a'].push_back(i);
    int half[26];
    for (int c = 0; c < 26; c++) {
        if ((int)occ[c].size() % 2 != 0) { puts("-1"); return 0; }
        half[c] = (int)occ[c].size() / 2;
    }
    vector<int> pairedB(L, -1);
    for (int c = 0; c < 26; c++) {
        int m = half[c];
        for (int k = 0; k < m; k++) pairedB[occ[c][k]] = occ[c][m + k];
    }
    int seen[26] = {0};
    ll cross = 0, inv = 0, bCount = 0, aCount = 0;
    BIT bit(L);
    for (int i = 0; i < L; i++) {
        int c = S[i] - 'a';
        seen[c]++;
        if (seen[c] <= half[c]) {
            cross += bCount;
            int b = pairedB[i];
            ll le = bit.sum(b + 1);
            inv += aCount - le;
            bit.add(b + 1, 1);
            aCount++;
        } else {
            bCount++;
        }
    }
    printf("%lld\n", cross + inv);
    return 0;
}
