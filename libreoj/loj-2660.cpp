#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    multiset<long long> cap;
    for (int i = 0; i < n; ++i) {
        long long c;
        scanf("%lld", &c);
        cap.insert(c);
    }
    vector<long long> w(m);
    for (int i = 0; i < m; ++i) scanf("%lld", &w[i]);
    sort(w.begin(), w.end(), greater<long long>());
    int ans = 0;
    for (int i = 0; i < m; ++i) {
        auto it = cap.lower_bound(w[i]);
        if (it != cap.end()) {
            long long r = *it - w[i];
            cap.erase(it);
            cap.insert(r);
            ++ans;
        }
    }
    printf("%d\n", ans);
    return 0;
}
// Time: O((n+m) log n), Memory: O(n)
