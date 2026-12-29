#include <bits/stdc++.h>
using namespace std;
static vector<int> endLen(const string &s) {
    int n = (int)s.size();
    vector<int> d1(n), d2(n);
    for (int i = 0, l = 0, r = -1; i < n; i++) {
        int k = (i > r) ? 1 : min(d1[l + r - i], r - i + 1);
        while (i - k >= 0 && i + k < n && s[i - k] == s[i + k]) k++;
        d1[i] = k;
        if (i + k - 1 > r) { l = i - k + 1; r = i + k - 1; }
    }
    for (int i = 0, l = 0, r = -1; i < n; i++) {
        int k = (i > r) ? 0 : min(d2[l + r - i + 1], r - i + 1);
        while (i - k - 1 >= 0 && i + k < n && s[i - k - 1] == s[i + k]) k++;
        d2[i] = k;
        if (i + k - 1 > r) { l = i - k; r = i + k - 1; }
    }
    vector<int> res(n, 0);
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> hOdd, hEven;
    for (int e = 0; e < n; e++) {
        hOdd.push({e, e + d1[e] - 1});
        if (d2[e] >= 1) hEven.push({e, e + d2[e] - 1});
        while (!hOdd.empty() && hOdd.top().second < e) hOdd.pop();
        while (!hEven.empty() && hEven.top().second < e) hEven.pop();
        if (!hOdd.empty()) {
            int c = hOdd.top().first;
            res[e] = max(res[e], 2 * (e - c) + 1);
        }
        if (!hEven.empty()) {
            int c = hEven.top().first;
            res[e] = max(res[e], 2 * (e - c + 1));
        }
    }
    return res;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    if (!(cin >> s)) return 0;
    int n = (int)s.size();
    vector<int> le = endLen(s);
    string rev = s;
    reverse(rev.begin(), rev.end());
    vector<int> lr = endLen(rev);
    vector<int> rs(n);
    for (int i = 0; i < n; i++) rs[i] = lr[n - 1 - i];
    int ans = 0;
    for (int i = 0; i + 1 < n; i++) {
        ans = max(ans, le[i] + rs[i + 1]);
    }
    cout << ans << "\n";
    return 0;
}
