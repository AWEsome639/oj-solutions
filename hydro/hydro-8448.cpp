// Hydro 8448 / luogu#P4421 [COCI 2017/2018 #1] Lozinke
// Count ordered pairs (i,j), i != j, with password_i a substring of password_j.
//
// Derivation:
//   Password length <= 10, so a password has at most 10*11/2 = 55 substrings.
//   Let cnt[t] = number of users whose password is exactly t.
//   Fix j.  Every valid i (i != j) is counted once by t = password_i when we
//   sum cnt[t] over the DISTINCT substrings t of password_j.  The only invalid
//   one that sneaks in is i = j, which happens only when t is the whole string
//   password_j, so subtract 1 per user afterwards.
//
// Encoding:
//   Map 'a'..'z' to 1..26 and read the string as a base-27 number.  Digits are
//   never 0, so different lengths cannot collide, and 27^10 < 2^63, so a
//   64-bit key is collision free for length <= 10 (a perfect hash).

#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    ull pw[11];
    pw[0] = 1;
    for (int i = 1; i <= 10; i++) pw[i] = pw[i - 1] * 27ULL;

    vector<string> a(n);
    vector<ull> codes;
    codes.reserve(n);
    for (int i = 0; i < n; i++) {
        char buf[16];
        scanf("%15s", buf);
        a[i] = buf;
        ull c = 0;
        for (size_t k = 0; k < a[i].size(); k++)
            c += (ull)(a[i][k] - 'a' + 1) * pw[k];
        codes.push_back(c);
    }

    // Sort all password keys; group equal keys into (key, count).
    sort(codes.begin(), codes.end());
    vector<ull> key;
    vector<int> cnt;
    key.reserve(n);
    cnt.reserve(n);
    for (int i = 0; i < n; ) {
        int j = i;
        while (j < n && codes[j] == codes[i]) j++;
        key.push_back(codes[i]);
        cnt.push_back(j - i);
        i = j;
    }

    long long ans = 0;
    vector<ull> sub;
    sub.reserve(64);
    for (int i = 0; i < n; i++) {
        const string &s = a[i];
        int L = (int)s.size();
        sub.clear();
        // All substrings of s, encoded by the same base-27 rule.
        for (int st = 0; st < L; st++) {
            ull c = 0;
            for (int len = 1; st + len <= L; len++) {
                c += (ull)(s[st + len - 1] - 'a' + 1) * pw[len - 1];
                sub.push_back(c);
            }
        }
        // Distinct substrings only: each user i must be counted once per j.
        sort(sub.begin(), sub.end());
        sub.erase(unique(sub.begin(), sub.end()), sub.end());

        for (size_t q = 0; q < sub.size(); q++) {
            ull c = sub[q];
            int p = (int)(lower_bound(key.begin(), key.end(), c) - key.begin());
            if (p < (int)key.size() && key[p] == c) ans += cnt[p];
        }
        ans -= 1;  // remove the i == j pair, counted via t = password_j
    }

    printf("%lld\n", ans);
    return 0;
}
