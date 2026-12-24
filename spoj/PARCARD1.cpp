#include <bits/stdc++.h>
using namespace std;
static const int MAXN = 10000;
static const int LIMBS = 16;
static const uint32_t BASE = 1000000000U;
static uint32_t dp[MAXN + 1][LIMBS];
static uint8_t lenp[MAXN + 1];
int main() {
    dp[0][0] = 1;
    lenp[0] = 1;
    for (int part = 1; part <= MAXN; ++part) {
        for (int n = part; n <= MAXN; ++n) {
            int src = n - part;
            int ls = lenp[src];
            int ln = lenp[n];
            uint64_t carry = 0;
            int i = 0;
            for (; i < ls; ++i) {
                uint64_t cur = (uint64_t)dp[n][i] + dp[src][i] + carry;
                if (cur >= BASE) { cur -= BASE; carry = 1; } else carry = 0;
                dp[n][i] = (uint32_t)cur;
            }
            while (carry) {
                uint64_t cur = (uint64_t)dp[n][i] + carry;
                if (cur >= BASE) { cur -= BASE; carry = 1; } else carry = 0;
                dp[n][i] = (uint32_t)cur;
                ++i;
            }
            if (i > ln) lenp[n] = (uint8_t)i;
        }
    }
    string out;
    out.reserve(800000);
    char buf[16];
    for (int n = 0; n <= MAXN; ++n) {
        int L = lenp[n];
        sprintf(buf, "%u", dp[n][L - 1]);
        out += buf;
        for (int i = L - 2; i >= 0; --i) {
            sprintf(buf, "%09u", dp[n][i]);
            out += buf;
        }
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
