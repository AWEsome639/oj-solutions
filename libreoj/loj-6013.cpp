// LOJ 6013 「网络流 24 题」负载平衡
// n <= 100. 环形均分, 答案 = sum |S_i - median(S)|, S_i 为 a_i-avg 的前缀和.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (!(cin >> n)) return 0;
    vector<long long> a(n);
    long long sum = 0;
    for (int i = 0; i < n; ++i) { cin >> a[i]; sum += a[i]; }
    long long avg = sum / n;
    vector<long long> s(n);
    long long cur = 0;
    for (int i = 0; i < n; ++i) { cur += a[i] - avg; s[i] = cur; }
    vector<long long> t(s);
    sort(t.begin(), t.end());
    long long med = t[n / 2];
    long long ans = 0;
    for (int i = 0; i < n; ++i) ans += llabs(s[i] - med);
    cout << ans << "\n";
    return 0;
}
