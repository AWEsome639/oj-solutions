#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    string s;
    cin >> s;
    long long Lcnt = 0;
    for (int i = 0; i < n; i++) if (s[i] == 'L') Lcnt++;
    vector<long long> diff(n + 2, 0);
    long long seenL = 0, seenP = 0;
    for (int i = 1; i <= n; i++) {
        long long f;
        if (s[i - 1] == 'L') { seenL++; f = seenL; }
        else { seenP++; f = Lcnt + seenP; }
        long long a = min((long long)i, f), b = max((long long)i, f);
        if (a < b) {
            diff[a] += 1;
            diff[b] -= 1;
        }
    }
    vector<long long> sw(n + 2, 0);
    long long cur = 0;
    for (int k = 1; k <= n; k++) {
        cur += diff[k];
        sw[k] = cur / 2;
    }
    for (int i = 1; i <= n; i++) {
        long long v = sw[i - 1] + sw[i];
        if (i > 1) cout << " ";
        cout << v;
    }
    cout << "\n";
    return 0;
}
