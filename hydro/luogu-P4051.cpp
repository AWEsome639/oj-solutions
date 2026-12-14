#include <bits/stdc++.h>
using namespace std;

vector<int> buildSuffixArray(const string &s) {
    int n = (int)s.size();
    vector<int> sa(n), rankArr(n), y(n), newRank(n);
    const int alphabet = 256;
    vector<int> cnt(max(alphabet, n), 0);

    for (int i = 0; i < n; ++i) ++cnt[(unsigned char)s[i]];
    for (int i = 1; i < alphabet; ++i) cnt[i] += cnt[i - 1];
    for (int i = n - 1; i >= 0; --i) sa[--cnt[(unsigned char)s[i]]] = i;

    int classes = 1;
    rankArr[sa[0]] = 0;
    for (int i = 1; i < n; ++i) {
        if (s[sa[i]] != s[sa[i - 1]]) ++classes;
        rankArr[sa[i]] = classes - 1;
    }

    for (int k = 1; k < n; k <<= 1) {
        int p = 0;
        for (int i = n - k; i < n; ++i) y[p++] = i;
        for (int i = 0; i < n; ++i) {
            if (sa[i] >= k) y[p++] = sa[i] - k;
        }

        fill(cnt.begin(), cnt.begin() + classes, 0);
        for (int i = 0; i < n; ++i) ++cnt[rankArr[y[i]]];
        for (int i = 1; i < classes; ++i) cnt[i] += cnt[i - 1];
        for (int i = n - 1; i >= 0; --i) {
            sa[--cnt[rankArr[y[i]]]] = y[i];
        }

        newRank[sa[0]] = 0;
        int newClasses = 1;
        for (int i = 1; i < n; ++i) {
            int a = sa[i], b = sa[i - 1];
            int ra = rankArr[a], rb = rankArr[b];
            int ra2 = (a + k < n) ? rankArr[a + k] : -1;
            int rb2 = (b + k < n) ? rankArr[b + k] : -1;
            if (ra != rb || ra2 != rb2) ++newClasses;
            newRank[a] = newClasses - 1;
        }

        rankArr.swap(newRank);
        classes = newClasses;
        if (classes == n) break;
    }

    return sa;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    if (!getline(cin, s)) return 0;
    if (!s.empty() && s.back() == '\r') s.pop_back();
    if (s.empty()) {
        cout << '\n';
        return 0;
    }

    int n = (int)s.size();
    string doubled = s + s;
    vector<int> sa = buildSuffixArray(doubled);

    string ans;
    ans.reserve(n);
    for (int i = 0; i < (int)sa.size(); ++i) {
        if (sa[i] < n) ans.push_back(doubled[sa[i] + n - 1]);
    }

    cout << ans << '\n';
    return 0;
}
