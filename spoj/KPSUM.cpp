#include <bits/stdc++.h>
using namespace std;
using i128 = __int128_t;
i128 p10[20];
string to_string_i128(i128 x);
i128 S_short(int len) {
    i128 res = 0;
    for (int d = 1; d < len; ++d) res += (i128)9 * d * p10[d-1];
    return res;
}
i128 prefixAlt(int L, i128 X, int parityFilter) {
    if (X < p10[L-1]) return 0;
    if (X > p10[L] - 1) X = p10[L] - 1;
    string dig = to_string_i128(X);
    i128 cnt[2][2] = {}, sum[2][2] = {};
    cnt[1][0] = 1;
    for (int pos = 0; pos < L; ++pos) {
        i128 ncnt[2][2] = {}, nsum[2][2] = {};
        int lim = dig[pos] - '0';
        int w = (pos % 2 == 0) ? 1 : -1;
        for (int t = 0; t < 2; ++t) for (int p = 0; p < 2; ++p) {
            if (cnt[t][p] == 0) continue;
            int hi = t ? lim : 9;
            int lo = (pos == 0) ? 1 : 0;
            for (int d = lo; d <= hi; ++d) {
                int nt = (t && d == lim) ? 1 : 0;
                int np = (pos == L - 1) ? (d & 1) : 0;
                if (parityFilter >= 0 && pos == L - 1 && np != parityFilter) continue;
                ncnt[nt][np] += cnt[t][p];
                nsum[nt][np] += sum[t][p] + cnt[t][p] * (i128)w * d;
            }
        }
        memcpy(cnt, ncnt, sizeof(cnt));
        memcpy(sum, nsum, sizeof(sum));
    }
    i128 res = 0;
    for (int t = 0; t < 2; ++t) for (int p = 0; p < 2; ++p) res += sum[t][p];
    return res;
}
i128 sumAltFixedLen(i128 M, int L, int parityFilter) {
    return prefixAlt(L, M, parityFilter);
}
i128 sumAltRange(i128 A, i128 B, int parityFilter = -1) {
    if (A > B) return 0;
    i128 res = 0;
    for (int L = 1; L <= 16; ++L) {
        i128 lo = max(A, p10[L-1]);
        i128 hi = min(B, p10[L] - 1);
        if (lo > hi) continue;
        res += sumAltFixedLen(hi, L, parityFilter) - sumAltFixedLen(lo - 1, L, parityFilter);
    }
    return res;
}
i128 solveN(i128 N) {
    i128 ans = 0;
    for (int len = 1; len <= 16; ++len) {
        i128 A = p10[len-1];
        i128 B = min(N, p10[len] - 1);
        if (A > B) continue;
        i128 S = S_short(len);
        if (len % 2 == 0) {
            int sign = (S % 2 == 0) ? 1 : -1;
            ans += sign * sumAltRange(A, B);
        } else {
            int signMul = (S % 2 == 0) ? 1 : -1;
            int Apar = (int)(A % 2);
            i128 sumSame = sumAltRange(A, B, Apar);
            i128 sumAll = sumAltRange(A, B);
            i128 sumDiff = sumAll - sumSame;
            ans += signMul * (sumSame - sumDiff);
        }
    }
    return ans;
}
string to_string_i128(i128 x) {
    if (x == 0) return "0";
    bool neg = false;
    if (x < 0) { neg = true; x = -x; }
    string s;
    while (x > 0) { s.push_back('0' + (int)(x % 10)); x /= 10; }
    if (neg) s.push_back('-');
    reverse(s.begin(), s.end());
    return s;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    p10[0] = 1;
    for (int i = 1; i <= 18; ++i) p10[i] = p10[i-1] * 10;
    string line;
    while (getline(cin, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        long long n;
        ss >> n;
        if (n == 0) break;
        cout << to_string_i128(solveN(n)) << "\n";
    }
    return 0;
}
