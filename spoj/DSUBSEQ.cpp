#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 1000000007LL;

int main() {
    // Fast manual input: T up to 100, total length up to 1e7 characters
    static char buf[1 << 16];
    size_t bufLen = 0, bufPos = 0;
    auto readChar = [&]() -> int {
        if (bufPos >= bufLen) {
            bufLen = fread(buf, 1, sizeof(buf), stdin);
            bufPos = 0;
            if (bufLen == 0) return -1;
        }
        return (int)(unsigned char)buf[bufPos++];
    };

    int c = readChar();
    while (c != -1 && (c < '0' || c > '9')) c = readChar();
    if (c == -1) return 0;
    long long T = 0;
    while (c >= '0' && c <= '9') { T = T * 10 + (c - '0'); c = readChar(); }

    string out;
    out.reserve(1 << 12);
    vector<long long> dp;
    dp.reserve(100005);
    vector<long long> last(26, 0);
    char tmp[32];

    for (long long tc = 0; tc < T; ++tc) {
        // skip any non uppercase letter characters between test cases
        while (c != -1 && (c < 'A' || c > 'Z')) c = readChar();

        dp.clear();
        dp.push_back(1);              // dp[0] = 1, the empty subsequence
        fill(last.begin(), last.end(), 0);

        int idx = 0;
        long long prev = 1;           // dp[idx]
        while (c >= 'A' && c <= 'Z') {
            int ch = c - 'A';
            ++idx;
            // every subsequence of the previous prefix, plus it extended by s[idx]
            long long cur = (2 * prev) % MOD;
            if (last[ch] != 0) {
                // subtract duplicates produced earlier by the same letter
                cur = (cur - dp[last[ch] - 1] + MOD) % MOD;
            }
            last[ch] = idx;
            dp.push_back(cur);
            prev = cur;
            c = readChar();
        }

        long long ans = prev;         // dp[n], empty string case gives 1
        int len = 0;
        if (ans == 0) tmp[len++] = '0';
        while (ans > 0) {
            tmp[len++] = (char)('0' + (int)(ans % 10));
            ans /= 10;
        }
        while (len > 0) out.push_back(tmp[--len]);
        out.push_back('\n');
    }

    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
