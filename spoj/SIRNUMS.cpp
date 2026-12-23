#include <bits/stdc++.h>
using namespace std;
static int modpow(int a, int e, int m) {
    long long r = 1 % m, b = a % m;
    while (e) {
        if (e & 1) r = r * b % m;
        b = b * b % m;
        e >>= 1;
    }
    return (int)r;
}
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    vector<unsigned char> dig;
    string out;
    while (T--) {
        int p, x;
        scanf("%d %d", &p, &x);
        if (p == 1) {
            if (x == 1) out += "1\n";
            else out += "Impossible\n";
            continue;
        }
        int D = 10 * x - 1;
        int r = modpow(10, p - 1, D);
        int diff = (r - x) % D;
        if (diff < 0) diff += D;
        bool found = false;
        dig.assign(p, 0);
        for (int d = 1; d <= 9 && !found; ++d) {
            if ((long long)d * diff % D != 0) continue;
            dig[p - 1] = (unsigned char)d;
            long long carry = 0;
            bool ok = true;
            for (int pos = p - 1; pos >= 0; --pos) {
                long long cur = (long long)dig[pos] * x + carry;
                int pd = (int)(cur % 10);
                carry = cur / 10;
                if (pos == 0) {
                    if (pd != d || carry != 0) ok = false;
                } else {
                    dig[pos - 1] = (unsigned char)pd;
                }
            }
            if (ok && dig[0] != 0) {
                for (int i = 0; i < p; ++i) out.push_back(char('0' + dig[i]));
                out.push_back('\n');
                found = true;
            }
        }
        if (!found) out += "Impossible\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
