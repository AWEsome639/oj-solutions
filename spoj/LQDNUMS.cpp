#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;

static ull p10[20];

// Total number of written digits from 1 to n.
static ull sumDigitsUpTo(ull n) {
    ull res = 0;
    for (int len = 1; ; ++len) {
        ull low = p10[len - 1];
        if (low > n) break;
        ull high = p10[len] - 1;
        if (high > n) high = n;
        res += (high - low + 1) * (ull)len;
    }
    return res;
}

struct Node {
    ull cnt;
    ull sum;
};

// Sum of adjacent equal pairs inside all numbers from 1 to n.
static ull sumInternalUpTo(ull n) {
    if (n == 0) return 0;

    string s = to_string(n);
    vector<int> dig;
    for (char c : s) dig.push_back(c - '0');
    int L = (int)dig.size();

    Node dp[2][2][11];
    memset(dp, 0, sizeof(dp));
    dp[1][0][10].cnt = 1;

    for (int pos = 0; pos < L; ++pos) {
        Node ndp[2][2][11];
        memset(ndp, 0, sizeof(ndp));

        for (int tight = 0; tight < 2; ++tight) {
            for (int started = 0; started < 2; ++started) {
                for (int last = 0; last <= 10; ++last) {
                    Node cur = dp[tight][started][last];
                    if (cur.cnt == 0) continue;

                    int lim = tight ? dig[pos] : 9;
                    for (int d = 0; d <= lim; ++d) {
                        int nt = (tight && d == dig[pos]) ? 1 : 0;
                        int ns = started;
                        int nl = last;
                        ull add = 0;

                        if (!started) {
                            if (d == 0) {
                                ns = 0;
                                nl = 10;
                            } else {
                                ns = 1;
                                nl = d;
                            }
                        } else {
                            ns = 1;
                            nl = d;
                            if (d == last) add = 1;
                        }

                        ndp[nt][ns][nl].cnt += cur.cnt;
                        ndp[nt][ns][nl].sum += cur.sum + add * cur.cnt;
                    }
                }
            }
        }
        memcpy(dp, ndp, sizeof(dp));
    }

    ull res = 0;
    for (int tight = 0; tight < 2; ++tight)
        for (int last = 0; last <= 10; ++last)
            res += dp[tight][1][last].sum;
    return res;
}

static ull countMod(ull x, int c) {
    if (x == 0) return 0;
    if (c == 0) return x / 10;
    if (x < (ull)c) return 0;
    return (x - (ull)c) / 10 + 1;
}

// Count i in [1, n-1] with last digit of i equal to first digit of i+1.
static ull sumBoundaryUpTo(ull n) {
    if (n < 2) return 0;

    ull res = 0;
    for (int len = 1; p10[len - 1] <= n; ++len) {
        for (int d = 1; d <= 9; ++d) {
            ull low = (ull)d * p10[len - 1];
            if (low > n) break;

            ull high = (ull)(d + 1) * p10[len - 1] - 1;
            if (high > n) high = n;
            if (low < 2) low = 2;
            if (low > high) continue;

            int c = (d + 1) % 10;
            res += countMod(high, c) - countMod(low - 1, c);
        }
    }
    return res;
}

static ull compressedLength(ull n) {
    return sumDigitsUpTo(n) - sumInternalUpTo(n) - sumBoundaryUpTo(n);
}

int main() {
    p10[0] = 1;
    for (int i = 1; i < 20; ++i) p10[i] = p10[i - 1] * 10;

    ull M;
    cin >> M;

    ull lo = 1, hi = M;
    while (lo < hi) {
        ull mid = lo + (hi - lo) / 2;
        if (compressedLength(mid) >= M) hi = mid;
        else lo = mid + 1;
    }

    cout << lo << '\n';
    return 0;
}
