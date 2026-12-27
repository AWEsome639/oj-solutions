#include <bits/stdc++.h>
using namespace std;

// Fast input reader (handles negative integers).
static inline int readAll(char *&buf) {
    // read entire stdin into buf, return length
    size_t cap = 1 << 20, len = 0;
    buf = (char *)malloc(cap);
    size_t r;
    while ((r = fread(buf + len, 1, cap - len, stdin)) > 0) {
        len += r;
        if (len == cap) {
            cap <<= 1;
            buf = (char *)realloc(buf, cap);
        }
    }
    buf[len] = '\0';
    return (int)len;
}

struct Reader {
    const char *p;
    explicit Reader(const char *s) : p(s) {}
    long long next() {
        while (*p && (*p < '0' || *p > '9') && *p != '-' && *p != '+') ++p;
        int sign = 1;
        if (*p == '-') { sign = -1; ++p; }
        else if (*p == '+') { ++p; }
        long long val = 0;
        while (*p >= '0' && *p <= '9') {
            val = val * 10 + (*p - '0');
            ++p;
        }
        return val * sign;
    }
};

int main() {
    char *buf = NULL;
    readAll(buf);
    Reader in(buf);

    long long T = in.next();
    string out;
    out.reserve(1 << 12);

    for (long long tc = 0; tc < T; ++tc) {
        int R = (int)in.next();
        int C = (int)in.next();
        if (R <= 0 || C <= 0) {
            out += "0\n";
            continue;
        }

        // grid of values: positive = gain, negative = cost
        vector<vector<long long> > v(R, vector<long long>(C, 0));
        for (int i = 0; i < R; ++i) {
            for (int j = 0; j < C; ++j) {
                v[i][j] = in.next();
            }
        }

        // dp[i][j] = minimum balance needed when entering cell (i,j)
        // so that the rest of the path never goes negative.
        vector<vector<long long> > dp(R, vector<long long>(C, 0));
        for (int i = R - 1; i >= 0; --i) {
            for (int j = C - 1; j >= 0; --j) {
                if (i == R - 1 && j == C - 1) {
                    // last cell: only need to cover its own cost
                    dp[i][j] = max(0LL, -v[i][j]);
                } else if (i == R - 1) {
                    // only move right
                    dp[i][j] = max(0LL, dp[i][j + 1] - v[i][j]);
                } else if (j == C - 1) {
                    // only move down
                    dp[i][j] = max(0LL, dp[i + 1][j] - v[i][j]);
                } else {
                    // choose the cheaper successor
                    long long nxt = min(dp[i + 1][j], dp[i][j + 1]);
                    dp[i][j] = max(0LL, nxt - v[i][j]);
                }
            }
        }

        out += to_string(dp[0][0]);
        out += '\n';
    }

    fwrite(out.data(), 1, out.size(), stdout);
    free(buf);
    return 0;
}
