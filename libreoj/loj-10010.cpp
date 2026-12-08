#include <cstdio>
#include <cstdlib>
#include <algorithm>
#include <vector>

using namespace std;
typedef long long ll;

// 糖果传递 (HAOI2008): 环上均分, 前缀和 + 中位数
// b_i = a_i - ave, S_i = sum_{j<=i} b_j, 答案 = sum |S_i - median(S)|

namespace io {
const int SZ = 1 << 20;
char buf[SZ];
int p = 0, l = 0;
inline int gc() {
    if (p == l) {
        l = (int)fread(buf, 1, SZ, stdin);
        p = 0;
        if (l <= 0) return -1;
    }
    return buf[p++];
}
inline bool readInt(ll &x) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return false;
    int sg = 1;
    if (c == '-') { sg = -1; c = gc(); }
    ll v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    x = v * sg;
    return true;
}
} // namespace io

int main() {
    ll n;
    if (!io::readInt(n)) return 0;
    if (n <= 0) { puts("0"); return 0; }

    vector<ll> a((size_t)n);
    ll sum = 0;
    for (ll i = 0; i < n; i++) {
        io::readInt(a[(size_t)i]);
        sum += a[(size_t)i];
    }

    ll ave = sum / n;
    vector<ll> s((size_t)n);
    ll cur = 0;
    for (ll i = 0; i < n; i++) {
        cur += a[(size_t)i] - ave;
        s[(size_t)i] = cur;
    }

    // 中位数
    ll mid = n / 2;
    nth_element(s.begin(), s.begin() + mid, s.end());
    ll med = s[(size_t)mid];

    ll ans = 0;
    for (ll i = 0; i < n; i++) {
        ll d = s[(size_t)i] - med;
        ans += (d < 0 ? -d : d);
    }
    printf("%lld\n", ans);
    return 0;
}
