// LOJ 2185 「SDOI2015」约数个数和
// d(ij) = sum_{x|i} sum_{y|j} [gcd(x,y)=1]
// 答案 = sum_{x<=N} sum_{y<=M} [gcd(x,y)=1] * floor(N/x) * floor(M/y)
//      = sum_d mu(d) * f(N/d) * f(M/d),  f(n)=sum_{k<=n} floor(n/k) = sum_{k<=n} d(k)
// 预处理 mu 前缀和 + f(1..50000)，每组询问按 N/d、M/d 分块，O(sqrt N)。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const int MAXN = 50000;

int main() {
    // 线性筛 mu
    static int mu[MAXN + 1];
    static int primes[MAXN + 1];
    static bool comp[MAXN + 1];
    static int prefMu[MAXN + 2];
    int pc = 0;
    mu[1] = 1;
    for (int i = 2; i <= MAXN; i++) {
        if (!comp[i]) { primes[pc++] = i; mu[i] = -1; }
        for (int j = 0; j < pc; j++) {
            long long v = (ll)i * primes[j];
            if (v > MAXN) break;
            comp[v] = true;
            if (i % primes[j] == 0) { mu[v] = 0; break; }
            else mu[v] = -mu[i];
        }
    }
    for (int i = 1; i <= MAXN; i++) prefMu[i] = prefMu[i - 1] + mu[i];
    // f[n] = sum_{i<=n} floor(n/i)，用因子计数前缀累加
    static int dnum[MAXN + 1];
    for (int i = 1; i <= MAXN; i++)
        for (int j = i; j <= MAXN; j += i) dnum[j]++;
    static long long f[MAXN + 1];
    for (int i = 1; i <= MAXN; i++) f[i] = f[i - 1] + dnum[i];

    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    out.reserve((size_t)T * 14);
    char buf[32];
    while (T--) {
        int N, M;
        if (scanf("%d %d", &N, &M) != 2) return 0;
        int mn = min(N, M);
        long long ans = 0;
        for (int l = 1, r; l <= mn; l = r + 1) {
            int vn = N / l, vm = M / l;
            r = min(N / vn, M / vm);
            if (r > mn) r = mn;
            long long smu = prefMu[r] - prefMu[l - 1];
            if (smu) ans += smu * f[vn] * f[vm];
        }
        int len = snprintf(buf, sizeof(buf), "%lld\n", ans);
        out.append(buf, len);
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
