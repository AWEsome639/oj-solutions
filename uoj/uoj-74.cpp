#include <cstdio>
#include <cstdlib>
typedef long long ll;
static ll pw(ll b, ll e, ll p) { b %= p; ll r = 1 % p; while (e > 0) { if (e & 1) r = r * b % p; b = b * b % p; e >>= 1; } return r; }
int main() {
    int n; ll p;
    if (scanf("%d %lld", &n, &p) != 2) return 0;
    int *h = (int*)malloc(sizeof(int) * n);
    for (int i = 0; i < n; ++i) scanf("%d", &h[i]);
    ll powN = pw(26, n, p);          // 26^n mod p
    ll T = (powN - 1 + p) % p;
    char *out = (char*)malloc(n + 2);
    if (T != 0) {
        ll invT = pw(T, p - 2, p);
        for (int k = 0; k < n; ++k) {
            ll v = ((26LL * h[k] % p - h[(k + 1) % n]) % p + p) % p;
            v = v * invT % p;
            out[k] = (char)('a' + (int)v);
        }
    } else {
        // 退化：26^n ≡ 1 (mod p)，系统秩为 1，取 h[0] 的 26 进制 n 位表示
        ll v = h[0];
        for (int k = n - 1; k >= 0; --k) { out[k] = (char)('a' + (int)(v % 26)); v /= 26; }
    }
    out[n] = 0;
    printf("%s\n", out);
    return 0;
}
