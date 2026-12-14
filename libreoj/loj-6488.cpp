#include <bits/stdc++.h>
using namespace std;
const int MOD = 998244353;
const int RT = 86583718;          // primitive 4-th root of unity modulo MOD
const int INV4 = (MOD * 3ll + 1) / 4;

int f[1 << 20], c[1 << 20];
int a[11][10001];

int p[4], q[4];
void dft(int tp) {
    int r = 1;
    for (int i = 0; i < 4; ++i) {
        q[i] = 0;
        for (int j = 3; j >= 0; --j)
            q[i] = (int)((q[i] * 1ll * r + p[j]) % MOD);
        r = (int)(r * 1ll * RT % MOD);
    }
    if (tp == -1) {
        swap(q[1], q[3]);
        for (int i = 0; i < 4; ++i) q[i] = (int)(q[i] * 1ll * INV4 % MOD);
    }
}
void fwt(int *arr, int lim, int tp) {
    for (int i = 1; i < lim; i <<= 2) {
        for (int j = 0; j < lim; j += i << 2) {
            for (int k = 0; k < i; ++k) {
                for (int l = 0; l < 4; ++l) p[l] = arr[i * l + j + k];
                dft(tp);
                for (int l = 0; l < 4; ++l) arr[i * l + j + k] = q[l];
            }
        }
    }
}
int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
            scanf("%d", &a[i][j]);
    int states = 1;
    for (int i = 0; i < n; ++i) states *= 4;
    for (int j = 0; j < m; ++j) {
        int s = 0;
        for (int i = 0; i < n; ++i)
            s = (s << 2) | ((4 - a[i][j]) & 3);
        c[s]++;
    }
    for (int i = 0; i < states; ++i) {
        int mn = INT_MAX;
        for (int j = 0; j < 4; ++j) {
            int s = 0;
            for (int k = 0; k < n; ++k)
                s += ((i >> (k * 2)) + j) & 3;
            mn = min(mn, s);
        }
        f[i] = mn;
    }
    fwt(f, states, 1);
    fwt(c, states, 1);
    for (int i = 0; i < states; ++i) f[i] = (int)(f[i] * 1ll * c[i] % MOD);
    fwt(f, states, -1);
    int ans = INT_MAX;
    for (int i = 0; i < states; ++i) ans = min(ans, f[i]);
    printf("%d\n", ans);
    return 0;
}
