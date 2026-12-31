#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 1000000007LL;
const int MAXN = 1005;
static ll C[MAXN][MAXN];
static ll p2[500005];
static ll conn[MAXN], evn[MAXN], eul[MAXN], gg[MAXN], hh[MAXN], cb[MAXN], bip[MAXN];
static int ns[MAXN];

static inline ll norm(ll x){ x %= MOD; if (x < 0) x += MOD; return x; }

int main(){
    int T;
    if (scanf("%d", &T) != 1) return 0;
    int mn = 1;
    for (int i = 0; i < T; i++){ scanf("%d", &ns[i]); if (ns[i] > mn) mn = ns[i]; }
    p2[0] = 1;
    for (int i = 1; i <= 500003; i++) p2[i] = p2[i-1] * 2 % MOD;
    C[0][0] = 1;
    for (int n = 1; n <= mn + 1; n++){
        C[n][0] = 1; C[n][n] = 1;
        for (int k = 1; k < n; k++) C[n][k] = (C[n-1][k-1] + C[n-1][k]) % MOD;
    }
    conn[1] = 1;
    int lim = mn > 1 ? mn : 1;
    for (int n = 2; n <= lim; n++){
        ll tot = p2[n*(n-1)/2];
        for (int i = 1; i < n; i++){
            ll t = C[n-1][i-1] * conn[i] % MOD * p2[(n-i)*(n-i-1)/2] % MOD;
            tot = norm(tot - t);
        }
        conn[n] = tot;
    }
    evn[1] = 1;
    for (int n = 2; n <= lim; n++) evn[n] = p2[(n-1)*(n-2)/2];
    eul[1] = 1;
    for (int n = 2; n <= lim; n++){
        ll tot = evn[n];
        for (int i = 1; i < n; i++) tot = norm(tot - C[n-1][i-1] * eul[i] % MOD * evn[n-i] % MOD);
        eul[n] = tot;
    }
    for (int n = 1; n <= lim; n++){
        ll tot = 0;
        for (int k = 0; k <= n; k++) tot = (tot + C[n][k] * p2[k*(n-k)]) % MOD;
        gg[n] = tot;
    }
    hh[1] = gg[1];
    for (int n = 2; n <= lim; n++){
        ll tot = gg[n];
        for (int i = 1; i < n; i++) tot = norm(tot - C[n-1][i-1] * hh[i] % MOD * gg[n-i] % MOD);
        hh[n] = tot;
    }
    ll inv2 = (MOD + 1) / 2;
    for (int n = 1; n <= lim; n++) cb[n] = hh[n] * inv2 % MOD;
    bip[0] = 1;
    for (int n = 1; n <= lim; n++){
        ll tot = 0;
        for (int i = 1; i <= n; i++) tot = (tot + C[n-1][i-1] * cb[i] % MOD * bip[n-i]) % MOD;
        bip[n] = tot;
    }
    for (int i = 0; i < T; i++){
        int n = ns[i];
        printf("Connected: %lld\nEulerian: %lld\nBipartite: %lld\n\n", conn[n], eul[n], bip[n]);
    }
    return 0;
}
