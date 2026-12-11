#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>

using namespace std;

/* One flip turns R into R + reverse(R without its last character), so the
   length is N_k = 2^k(L-1)+1. The final string is always a prefix of the
   infinite W of period d = 2(L-1) whose first block is a palindrome:
       W[i] = S[min(i mod d, d - i mod d)].
   Hence L works iff S matches the first |S| characters of W. Split by d
   against |S| and decide each case in O(1) with prefix hashes. */
static const long long M1 = 1000000007LL, M2 = 1000000009LL;
static const long long B1 = 131, B2 = 137;

struct Hash {
    int n;
    vector<long long> h1, h2, pw1, pw2;
    void build(const char *s, int len) {
        n = len;
        h1.assign(n + 1, 0); h2.assign(n + 1, 0);
        pw1.assign(n + 1, 1); pw2.assign(n + 1, 1);
        for (int i = 0; i < n; ++i) {
            h1[i + 1] = (h1[i] * B1 + (s[i] - 'a' + 1)) % M1;
            h2[i + 1] = (h2[i] * B2 + (s[i] - 'a' + 1)) % M2;
            pw1[i + 1] = pw1[i] * B1 % M1;
            pw2[i + 1] = pw2[i] * B2 % M2;
        }
    }
    /* substring s[l..r], both ends included */
    pair<long long, long long> sub(int l, int r) const {
        long long a = (h1[r + 1] - h1[l] * pw1[r - l + 1]) % M1; if (a < 0) a += M1;
        long long b = (h2[r + 1] - h2[l] * pw2[r - l + 1]) % M2; if (b < 0) b += M2;
        return make_pair(a, b);
    }
};

int main() {
    int T;
    scanf("%d", &T);
    vector<char> buf;
    while (T--) {
        buf.clear();
        int c;
        while ((c = getchar()) != EOF && (c == ' ' || c == '\n' || c == '\r' || c == '\t')) { }
        while (c != EOF && c != ' ' && c != '\n' && c != '\r' && c != '\t') {
            buf.push_back((char)c);
            c = getchar();
        }
        int n = (int)buf.size();
        if (n <= 0) { printf("\n"); continue; }
        buf.push_back('\0');

        Hash fwd, bwd;
        fwd.build(buf.data(), n);
        vector<char> rv(n + 1);
        for (int i = 0; i < n; ++i) rv[i] = buf[n - 1 - i];
        rv[n] = '\0';
        bwd.build(rv.data(), n);

        vector<int> ans;
        if (n == 1) ans.push_back(1);

        for (int L = 2; L <= n; ++L) {
            long long d = 2LL * (L - 1);
            bool ok = true;
            if (d <= n - 1) {
                /* S[0..d] must be a palindrome */
                pair<long long, long long> a = fwd.sub(0, (int)d);
                pair<long long, long long> b = bwd.sub(n - 1 - (int)d, n - 1);
                if (a != b) ok = false;
                /* and S must have period d */
                if (ok && n - 1 - (int)d >= 0) {
                    if (fwd.sub(0, n - 1 - (int)d) != fwd.sub((int)d, n - 1)) ok = false;
                }
            } else {
                /* need S[L..n-1] == reverse(S[d-n+1 .. L-2]) */
                int lo = (int)(d - n + 1), hi = L - 2;
                if (n - L > 0) {
                    pair<long long, long long> a = fwd.sub(L, n - 1);
                    pair<long long, long long> b = bwd.sub(n - 1 - hi, n - 1 - lo);
                    if (a != b) ok = false;
                }
            }
            if (ok) ans.push_back(L);
        }

        for (size_t i = 0; i < ans.size(); ++i) {
            printf("%d", ans[i]);
            if (i + 1 < ans.size()) putchar(' ');
        }
        putchar('\n');
    }
    return 0;
}
