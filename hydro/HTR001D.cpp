#include <bits/stdc++.h>
using namespace std;

static int res[3007][3007];
static int cnt_[3007];

struct FastOut {
    static const int SZ = 1 << 20;
    char buf[SZ];
    int idx;
    FastOut() : idx(0) {}
    ~FastOut() { flush(); }
    void flush() { if (idx > 0) { fwrite(buf, 1, idx, stdout); idx = 0; } }
    void putChar(char c) { if (idx >= SZ) flush(); buf[idx++] = c; }
    void writeInt(int x) {
        if (x == 0) { putChar('0'); return; }
        char tmp[16]; int n = 0;
        while (x > 0) { tmp[n++] = (char)('0' + x % 10); x /= 10; }
        while (n > 0) putChar(tmp[--n]);
    }
};

int main() {
    int n, op1, op2;
    if (scanf("%d %d %d", &n, &op1, &op2) != 3) return 0;
    if (n % 4 == 3) {
        printf("-1\n");
        return 0;
    }
    FastOut out;
    out.writeInt(n); out.putChar('\n');
    for (int i = 0; i < n; i++) {
        out.writeInt(i);
        out.putChar(i + 1 == n ? '\n' : ' ');
    }
    res[1][cnt_[1] = 1] = 1;
    for (int k = 2, t; k < n; ++k) {
        t = k * (k - 1);
        if (k & 2) {
            ++k;
            int m = (k + 1) >> 1;
            res[k][++cnt_[k]] = t + m;
            for (int i = 1; i < m; ++i) {
                res[i << 1][++cnt_[i << 1]] = t + m - i;
                res[i << 1][++cnt_[i << 1]] = t + k + m - i;
                int a = (i << 1) - 1;
                res[a][++cnt_[a]] = t + (k << 1) + m - i;
                res[a][++cnt_[a]] = t + (k << 1) + k + m - i - 1;
            }
        } else {
            int m = k >> 2;
            if (k & 1) {
                res[1][++cnt_[1]] = t + 1;
                res[k][++cnt_[k]] = t + k;
                res[k - 2][++cnt_[k - 2]] = t + m + 2;
                res[k - 1][++cnt_[k - 1]] = t + ((m + 1) << 1);
                res[k >> 1][++cnt_[k >> 1]] = t + k + (k >> 1);
                for (int i = 1; i < m; ++i) {
                    res[i << 1][++cnt_[i << 1]] = t + ((m + 1) << 1) - i;
                    int a1 = i << 1 | 1;
                    res[a1][++cnt_[a1]] = t + k + (m << 1) - i;
                    int a2 = k - (i << 1 | 1);
                    res[a2][++cnt_[a2]] = t + k + i;
                    int a3 = k - ((i + 1) << 1);
                    res[a3][++cnt_[a3]] = t + 2 + i;
                }
            } else {
                res[1][++cnt_[1]] = t + 1;
                res[k - 1][++cnt_[k - 1]] = t + m + 2;
                res[k >> 1][++cnt_[k >> 1]] = t + k + 1;
                res[k][++cnt_[k]] = t + ((m + 1) << 1);
                for (int i = 1; i < m; ++i) {
                    res[i << 1][++cnt_[i << 1]] = t + ((m + 1) << 1) - i;
                    int a1 = k - (i << 1);
                    res[a1][++cnt_[a1]] = t + k + i + 1;
                    int a2 = k - (i << 1 | 1);
                    res[a2][++cnt_[a2]] = t + 2 + i;
                    int a3 = i << 1 | 1;
                    res[a3][++cnt_[a3]] = t + k + (m << 1 | 1) - i;
                }
            }
        }
    }
    for (int i = 1; i < n; i++) {
        for (int j = 1; j <= n - i; j++) {
            out.writeInt(j); out.putChar(' ');
            out.writeInt(j + i); out.putChar(' ');
            out.writeInt(res[i][j] - j + 1); out.putChar('\n');
        }
    }
    out.flush();
    return 0;
}
