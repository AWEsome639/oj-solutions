#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;
static const ull B1 = 911382323ULL;
static const ull B2 = 972663749ULL;
struct Key {
    int len;
    ull h1, h2;
    bool operator<(const Key& o) const {
        if (len != o.len) return len < o.len;
        if (h1 != o.h1) return h1 < o.h1;
        return h2 < o.h2;
    }
    bool operator==(const Key& o) const {
        return len == o.len && h1 == o.h1 && h2 == o.h2;
    }
};
static long long countKey(const vector<Key>& v, const Key& k) {
    auto r = equal_range(v.begin(), v.end(), k);
    return (long long)(r.second - r.first);
}
static void manacher(const string& s, vector<int>& d1, vector<int>& d2) {
    int n = (int)s.size();
    d1.assign(n, 0); d2.assign(n, 0);
    for (int i = 0, l = 0, r = -1; i < n; i++) {
        int k = (i > r) ? 1 : min(d1[l + r - i], r - i + 1);
        while (i - k >= 0 && i + k < n && s[i-k] == s[i+k]) ++k;
        d1[i] = k--;
        if (i + k > r) { l = i - k; r = i + k; }
    }
    for (int i = 0, l = 0, r = -1; i < n; i++) {
        int k = (i > r) ? 0 : min(d2[l + r - i + 1], r - i + 1);
        while (i - k - 1 >= 0 && i + k < n && s[i-k-1] == s[i+k]) ++k;
        d2[i] = k--;
        if (i + k > r) { l = i - k - 1; r = i + k; }
    }
}
static inline bool isPal(int l, int r, const vector<int>& d1, const vector<int>& d2) {
    if (l > r) return true;
    int len = r - l + 1;
    if (len & 1) {
        int c = (l + r) / 2;
        return d1[c] >= len / 2 + 1;
    } else {
        int c = (l + r + 1) / 2;
        return d2[c] >= len / 2;
    }
}
int main() {
    ios::sync_with_stdio(false);
    int n;
    if (!(cin >> n)) return 0;
    vector<string> strs;
    strs.reserve(n);
    int maxLen = 0;
    for (int i = 0; i < n; i++) {
        int len; string s;
        cin >> len >> s;
        strs.push_back(s);
        maxLen = max(maxLen, (int)s.size());
    }
    vector<ull> pw1(maxLen + 1), pw2(maxLen + 1);
    pw1[0] = pw2[0] = 1;
    for (int i = 1; i <= maxLen; i++) {
        pw1[i] = pw1[i-1] * B1;
        pw2[i] = pw2[i-1] * B2;
    }
    vector<Key> strKeys; strKeys.reserve(n);
    vector<Key> overKeys;
    vector<ull> h1, h2, r1, r2;
    vector<int> d1, d2;
    auto buildHashes = [&](const string& s) {
        int l = (int)s.size();
        h1.assign(l + 1, 0); h2.assign(l + 1, 0);
        r1.assign(l + 1, 0); r2.assign(l + 1, 0);
        for (int i = 0; i < l; i++) {
            ull c = (ull)(s[i] - 'a' + 1);
            h1[i+1] = h1[i] * B1 + c;
            h2[i+1] = h2[i] * B2 + c;
        }
        for (int i = 0; i < l; i++) {
            ull c = (ull)(s[l - 1 - i] - 'a' + 1);
            r1[i+1] = r1[i] * B1 + c;
            r2[i+1] = r2[i] * B2 + c;
        }
    };
    for (const string& s : strs) {
        int l = (int)s.size();
        buildHashes(s);
        manacher(s, d1, d2);
        strKeys.push_back({l, h1[l], h2[l]});
        for (int p = 1; p < l; p++) {
            if (isPal(0, p - 1, d1, d2)) {
                int len = l - p;
                overKeys.push_back({len, r1[len], r2[len]});
            }
        }
    }
    sort(strKeys.begin(), strKeys.end());
    sort(overKeys.begin(), overKeys.end());
    long long ans = 0;
    for (const string& s : strs) {
        int l = (int)s.size();
        buildHashes(s);
        manacher(s, d1, d2);
        ans += countKey(overKeys, {l, h1[l], h2[l]});
        for (int k = 1; k <= l; k++) {
            if (isPal(k, l - 1, d1, d2)) {
                // B = reverse(s[0..k-1]) = r[l-k .. l-1]
                ull a1 = r1[l] - r1[l-k] * pw1[k];
                ull a2 = r2[l] - r2[l-k] * pw2[k];
                ans += countKey(strKeys, {k, a1, a2});
            }
        }
    }
    cout << ans << '\n';
    return 0;
}
