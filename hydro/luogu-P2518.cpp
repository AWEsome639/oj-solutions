#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;

ull comb[55][55];

// Count distinct permutations of the given digit multiset.
ull countPerm(const array<int, 10>& cnt, int len) {
    ull res = 1;
    int rem = len;
    for (int d = 0; d < 10; ++d) {
        res *= comb[rem][cnt[d]];
        rem -= cnt[d];
    }
    return res;
}

// Count all valid permutations without a leading zero.
ull countAll(const array<int, 10>& cnt, int len) {
    if (len == 0) return 0;

    ull total = countPerm(cnt, len);
    if (cnt[0] == 0) return total;

    array<int, 10> t = cnt;
    --t[0];
    ull leadingZero = countPerm(t, len - 1);
    return total - leadingZero;
}

// Count permutations of the full multiset that are strictly smaller than s.
ull countLessSameLength(const string& s, array<int, 10> cnt) {
    ull ans = 0;
    int n = (int)s.size();

    for (int pos = 0; pos < n; ++pos) {
        int cur = s[pos] - '0';

        for (int d = 0; d < cur; ++d) {
            if (cnt[d] == 0) continue;
            if (pos == 0 && d == 0) continue;

            --cnt[d];
            ans += countPerm(cnt, n - pos - 1);
            ++cnt[d];
        }

        if (cnt[cur] == 0) break;
        --cnt[cur];
    }

    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    for (int i = 0; i < 55; ++i) {
        comb[i][0] = comb[i][i] = 1;
        for (int j = 1; j < i; ++j) {
            comb[i][j] = comb[i - 1][j - 1] + comb[i - 1][j];
        }
    }

    string s;
    if (!(cin >> s)) return 0;

    array<int, 10> base{};
    int zeros = 0;
    int nonzero = 0;

    for (char ch : s) {
        int d = ch - '0';
        if (d == 0) {
            ++zeros;
        } else {
            ++base[d];
            ++nonzero;
        }
    }

    ull ans = 0;

    // Shorter lengths: k zeros are kept.
    for (int k = 0; k < zeros; ++k) {
        int len = nonzero + k;
        if (len == 0) continue;

        array<int, 10> cnt = base;
        cnt[0] = k;
        ans += countAll(cnt, len);
    }

    // Same length as n.
    array<int, 10> full = base;
    full[0] = zeros;
    if (nonzero + zeros > 0) {
        ans += countLessSameLength(s, full);
    }

    cout << ans << '\n';
    return 0;
}
