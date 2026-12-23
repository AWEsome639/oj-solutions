#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
int B;
string Lmask;
vector<int> allowed;
int allowedCount;
ull powAllowed[100];
ull countUpTo(long long X) {
    if (X <= 0) return 0;
    ull x = (ull)X;
    vector<int> digits;
    while (x > 0) { digits.push_back((int)(x % B)); x /= B; }
    reverse(digits.begin(), digits.end());
    int len = (int)digits.size();
    ull res = 0;
    // numbers with fewer digits
    for (int l = 1; l < len; ++l) {
        int firstCnt = 0;
        for (int d = 1; d < B; ++d) if (Lmask[d] == 'S') ++firstCnt;
        res += (ull)firstCnt * powAllowed[l - 1];
    }
    // same length <= X
    for (int i = 0; i < len; ++i) {
        int lo = (i == 0) ? 1 : 0;
        int cur = digits[i];
        int cntSmaller = 0;
        for (int d = lo; d < cur; ++d) if (Lmask[d] == 'S') ++cntSmaller;
        res += (ull)cntSmaller * powAllowed[len - 1 - i];
        if (Lmask[cur] != 'S') return res;
    }
    return res + 1; // X itself
}
int main() {
    long long D, H;
    char buf[32];
    string out;
    while (scanf("%lld %lld %d %s", &D, &H, &B, buf) == 4) {
        if (D == -1 && H == -1 && B == -1) break;
        Lmask = buf;
        allowedCount = 0;
        for (int d = 0; d < B; ++d) if (Lmask[d] == 'S') ++allowedCount;
        powAllowed[0] = 1;
        for (int i = 1; i < 90; ++i) powAllowed[i] = powAllowed[i - 1] * (ull)allowedCount;
        ull ans = countUpTo(H) - countUpTo(D - 1);
        out += to_string(ans);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
