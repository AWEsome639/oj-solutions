#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    double e1 = 0.0, e2 = 0.0; // E[streak], E[streak^2] before current op
    double ans = 0.0;
    for (int i = 0; i < n; i++) {
        double p;
        cin >> p;
        ans += p * (3.0 * e2 + 3.0 * e1 + 1.0);
        double ne1 = p * (e1 + 1.0);
        double ne2 = p * (e2 + 2.0 * e1 + 1.0);
        e1 = ne1; e2 = ne2;
    }
    cout << fixed << setprecision(1) << ans << "\n";
    return 0;
}
