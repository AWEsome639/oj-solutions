#include <bits/stdc++.h>
using namespace std;
// big integer, base 1e9, little-endian limbs
static vector<long long> limb;
static void mulSmallAdd(long long m, long long add) {
    long long carry = add;
    for (size_t i = 0; i < limb.size(); i++) {
        long long cur = limb[i] * m + carry;
        limb[i] = cur % 1000000000LL;
        carry = cur / 1000000000LL;
    }
    while (carry) { limb.push_back(carry % 1000000000LL); carry /= 1000000000LL; }
    while (limb.size() > 1 && limb.back() == 0) limb.pop_back();
}
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    static char nb[512];
    string out;
    while (T--) {
        int K;
        scanf("%d %s", &K, nb);
        // decimal -> base 1e9 limbs (little endian)
        static long long num[64];
        int nl = 0;
        {
            const char *p = nb;
            int len = (int)strlen(nb);
            // process decimal digits in groups of 9 from the right
            for (int end = len; end > 0; end -= 9) {
                int start = end - 9; if (start < 0) start = 0;
                long long v = 0, pw = 1;
                for (int i = start; i < end; i++) { v = v * 10 + (nb[i] - '0'); pw *= 10; }
                num[nl++] = v;
                (void)pw;
            }
            while (nl > 1 && num[nl - 1] == 0) nl--;
        }
        // repeated halving -> bits, LSB first
        vector<int> bits;
        while (true) {
            bool zero = true;
            for (int i = 0; i < nl; i++) if (num[i]) { zero = false; break; }
            if (zero) break;
            long long rem = 0;
            for (int i = nl - 1; i >= 0; i--) {
                long long cur = rem * 1000000000LL + num[i];
                num[i] = cur / 2;
                rem = cur % 2;
            }
            bits.push_back((int)rem);
            while (nl > 1 && num[nl - 1] == 0) nl--;
        }
        reverse(bits.begin(), bits.end());
        long long pk[10];
        pk[0] = 1;
        for (int i = 1; i <= 9; i++) pk[i] = pk[i - 1] * K;
        limb.assign(1, 0);
        int n = (int)bits.size();
        for (int i = 0; i < n; i += 9) {
            int len = min(9, n - i);
            long long val = 0;
            for (int j = 0; j < len; j++) val = val * K + bits[i + j];
            mulSmallAdd(pk[len], val);
        }
        char buf[16];
        snprintf(buf, sizeof(buf), "%lld", limb.back());
        out += buf;
        for (int i = (int)limb.size() - 2; i >= 0; i--) {
            snprintf(buf, sizeof(buf), "%09lld", limb[i]);
            out += buf;
        }
        out += '\n';
        if (out.size() > (size_t)1 << 20) { fwrite(out.data(), 1, out.size(), stdout); out.clear(); }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
