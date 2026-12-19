#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, p;
    if (!(cin >> n >> p)) return 0;

    vector<long long> val;
    vector<int> pos;
    val.reserve(n);
    pos.reserve(n + 2);
    pos.push_back(0);

    for (int i = 1; i <= n; ++i) {
        long long x;
        cin >> x;
        if (x > 0) {
            val.push_back(x);
            pos.push_back(i);
        }
    }

    int m = (int)val.size();
    pos.push_back(n + 1);

    // Intervals containing no positive count.
    long long ans = 0;
    int prev = 0;
    for (int i = 1; i <= m; ++i) {
        long long len = (long long)pos[i] - prev - 1;
        ans += len * (len + 1) / 2;
        prev = pos[i];
    }
    {
        long long len = (long long)n - prev;
        ans += len * (len + 1) / 2;
    }

    if (m == 0) {
        cout << ans << '\n';
        return 0;
    }

    // Store the nonzero base-p digits of every positive count.
    size_t totalDigits = 0;
    for (long long x : val) {
        long long y = x;
        while (y > 0) {
            if (y % p != 0) ++totalDigits;
            y /= p;
        }
    }

    vector<int> off(m + 2, 0);
    vector<unsigned short> dig;
    dig.resize(totalDigits);

    size_t ptr = 0;
    for (int i = 1; i <= m; ++i) {
        off[i] = (int)ptr;
        long long y = val[i - 1];
        int d = 0;
        while (y > 0) {
            int r = (int)(y % p);
            if (r != 0) {
                // Pack digit position and digit value into one short.
                dig[ptr++] = (unsigned short)((d << 3) | r);
            }
            y /= p;
            ++d;
        }
    }
    off[m + 1] = (int)ptr;

    // Binomial coefficients for values below p (p <= 7).
    int comb[7][7];
    memset(comb, 0, sizeof(comb));
    for (int i = 0; i < 7; ++i) {
        comb[i][0] = comb[i][i] = 1 % p;
        for (int j = 1; j < i; ++j) {
            comb[i][j] = (comb[i - 1][j - 1] + comb[i - 1][j]) % p;
        }
    }

    vector<int> leftCnt(m + 1), rightCnt(m + 1);
    for (int i = 1; i <= m; ++i) {
        leftCnt[i] = pos[i] - pos[i - 1];
        rightCnt[i] = pos[i + 1] - pos[i];
    }

    for (int l = 1; l <= m; ++l) {
        int sumDigit[64];
        memset(sumDigit, 0, sizeof(sumDigit));

        int ways = 1 % p;
        int wl = leftCnt[l];

        for (int r = l; r <= m; ++r) {
            int b = off[r];
            int e = off[r + 1];

            bool ok = true;
            for (int i = b; i < e; ++i) {
                unsigned short code = dig[i];
                int d = code >> 3;
                int x = code & 7;
                if (sumDigit[d] + x >= p) {
                    ok = false;
                    break;
                }
            }
            if (!ok) break;

            for (int i = b; i < e; ++i) {
                unsigned short code = dig[i];
                int d = code >> 3;
                int x = code & 7;
                int s = sumDigit[d];
                ways = ways * comb[s + x][x] % p;
                sumDigit[d] = s + x;
            }

            ans += (long long)wl * rightCnt[r] * ways;
        }
    }

    cout << ans << '\n';
    return 0;
}
