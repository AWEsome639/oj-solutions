#include <bits/stdc++.h>
using namespace std;
static const int MAXA = 10000000;
static const int MOD = 1000000007;
static int spf[MAXA + 1];
static int expNow[MAXA + 1];
static int minExp[MAXA + 1];
static int appearCnt[MAXA + 1];
static long long modpow(long long a, long long e) {
    long long r = 1;
    a %= MOD;
    while (e) { if (e & 1) r = r * a % MOD; a = a * a % MOD; e >>= 1; }
    return r;
}
int main() {
    for (int i = 0; i <= MAXA; ++i) spf[i] = i;
    for (int i = 2; (long long)i * i <= MAXA; ++i) {
        if (spf[i] == i) {
            for (long long j = 1LL * i * i; j <= MAXA; j += i)
                if (spf[(int)j] == (int)j) spf[(int)j] = i;
        }
    }
    int N;
    if (scanf("%d", &N) != 1) return 0;
    memset(minExp, 0x3f, sizeof(minExp));
    const int INF = 0x3f3f3f3f;
    vector<int> touched;
    touched.reserve(1024);
    for (int num = 0; num < N; ++num) {
        int Mi;
        scanf("%d", &Mi);
        touched.clear();
        for (int j = 0; j < Mi; ++j) {
            int x;
            scanf("%d", &x);
            while (x > 1) {
                int p = spf[x];
                int cnt = 0;
                while (x % p == 0) { x /= p; ++cnt; }
                if (expNow[p] == 0) touched.push_back(p);
                expNow[p] += cnt;
            }
        }
        for (int p : touched) {
            int e = expNow[p];
            if (e < minExp[p]) minExp[p] = e;
            appearCnt[p]++;
            expNow[p] = 0;
        }
    }
    long long ans = 1;
    for (int p = 2; p <= MAXA; ++p) {
        if (appearCnt[p] == N && minExp[p] < INF) {
            ans = ans * modpow(p, minExp[p]) % MOD;
        }
    }
    printf("%lld\n", ans);
    return 0;
}
