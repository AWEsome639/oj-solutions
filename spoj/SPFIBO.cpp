#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
static const int MAXM = 100;
static ull cnt[101][2], ones[101][2];
// first q valid strings of length m given previous bit prev, in lex order
static ull onesFirst(int m, int prev, ull q) {
    if (q == 0 || m == 0) return 0;
    if (prev == 1) return onesFirst(m - 1, 0, q);
    ull c0 = cnt[m - 1][0];
    if (q <= c0) return onesFirst(m - 1, 0, q);
    ull res = ones[m - 1][0];
    ull rem = q - c0;
    // strings starting with 1; at most cnt[m-1][1]
    res += rem + onesFirst(m - 1, 1, rem);
    return res;
}
static string kthSuffix(int m, int prev, ull idx) {
    string s;
    s.reserve(m);
    while (m > 0) {
        if (prev == 1) {
            s.push_back('0');
            prev = 0; --m;
        } else {
            ull c0 = cnt[m - 1][0];
            if (idx < c0) {
                s.push_back('0');
                prev = 0;
            } else {
                idx -= c0;
                s.push_back('1');
                prev = 1;
            }
            --m;
        }
    }
    return s;
}
int main() {
    ull N;
    if (scanf("%llu", &N) != 1) return 0;
    cnt[0][0] = cnt[0][1] = 1ULL;
    ones[0][0] = ones[0][1] = 0;
    for (int m = 1; m <= MAXM; ++m) {
        cnt[m][1] = cnt[m-1][0];
        ones[m][1] = ones[m-1][0];
        cnt[m][0] = cnt[m-1][0] + cnt[m-1][1];
        ones[m][0] = ones[m-1][0] + ones[m-1][1] + cnt[m-1][1];
    }
    ull ans = 0;
    for (int k = 1; ; ++k) {
        ull num, blockOnes;
        if (k == 1) {
            num = 1; blockOnes = 1;
        } else {
            int m = k - 2;
            num = cnt[m][0];
            blockOnes = num + ones[m][0];
        }
        // avoid overflow in k*num
        ull bits;
        if (num > N / (ull)k + 1) bits = N + 1;
        else bits = (ull)k * num;
        if (N >= bits) {
            ans += blockOnes;
            N -= bits;
            if (N == 0) break;
        } else {
            ull q = N / (ull)k;
            int r = (int)(N % (ull)k);
            if (k == 1) {
                ans += (q > 0 ? 1 : 0);
            } else {
                int m = k - 2;
                ans += q; // leading 1 for each consumed number
                if (q > 0) ans += onesFirst(m, 0, q);
                if (r > 0) {
                    string suf = kthSuffix(m, 0, q);
                    string full = "10" + suf;
                    for (int i = 0; i < r; ++i) if (full[i] == '1') ++ans;
                }
            }
            break;
        }
    }
    printf("%llu\n", ans);
    return 0;
}
