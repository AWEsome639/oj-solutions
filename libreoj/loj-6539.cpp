#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n+1), pos(n+1);
    for (int i=1;i<=n;i++) { cin >> a[i]; pos[a[i]] = i; }
    vector<int> phi(n+1);
    for (int i=0;i<=n;i++) phi[i]=i;
    for (int i=2;i<=n;i++) if (phi[i]==i) {
        for (int j=i;j<=n;j+=i) phi[j]-=phi[j]/i;
    }
    vector<vector<int>> divs(n+1);
    for (int i=1;i<=n;i++)
        for (int j=i;j<=n;j+=i) divs[j].push_back(i);
    vector<int> cnt(n+1,0), touched;
    long long ans = 0;
    for (int d=1;d<=n;d++) {
        vector<int> L;
        for (int v=d;v<=n;v+=d) L.push_back(pos[v]);
        long long F = 0;
        for (int i : L) {
            for (int e : divs[i]) {
                if (cnt[e]==0) touched.push_back(e);
                cnt[e]++;
            }
        }
        for (int e : touched) {
            long long c = cnt[e];
            F = (F + (long long)phi[e] * c % MOD * c) % MOD;
            cnt[e] = 0;
        }
        touched.clear();
        ans = (ans + (long long)phi[d] * F) % MOD;
    }
    cout << ans << "\n";
    return 0;
}
// Time: O(n log^2 n), Memory: O(n log n)
