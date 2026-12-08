// loj-570 「LibreOJ Round #11」Misaka Network 与任务
// 题意：N 个个体，M 个方案（每个方案是 N 位二进制数表示的个体集合），
//       进行 K 次任务，每次任选一个方案（可重复、有序），要求至少有一个个体
//       参加了全部 K 次任务。求方案数 mod 1e9+7。
// 做法：设 E_x = “个体 x 参加了全部 K 次任务”的选择集合，用容斥：
//   |∪ E_x| = Σ_{∅≠T⊆[N]} (-1)^{|T|+1} * (#包含 T 全部个体的方案数)^K。
//   #包含 T 的方案数 = 对每个 mask 记 f[mask]=方案恰为 mask 的个数，
//   做“超集和”SOS DP：g[T] = Σ_{mask⊇T} f[mask]。
//   为省时间，把相同 g[T] 的 mask 按奇偶符号累计到桶里，每个桶只算一次快速幂。
//   N<=22 => 2^22 个 mask，SOS O(N·2^N)。
#include <cstdio>
using namespace std;

typedef long long ll;
static const ll MOD = 1000000007LL;
static const int MAXM = 1 << 22;

static int f[MAXM];
// 桶：bucket[c] = Σ_{T: g[T]=c} (-1)^{|T|+1}
static int bucket[1000005];
static int N, M, K;

static ll powmod(ll a, ll e) {
    ll r = 1 % MOD;
    a %= MOD;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    scanf("%d %d %d", &N, &M, &K);
    int size = 1 << N;
    for (int i = 0; i < M; i++) {
        int a;
        scanf("%d", &a);
        f[a]++;
    }
    // 超集和
    for (int b = 0; b < N; b++) {
        int bit = 1 << b;
        for (int mask = 0; mask < size; mask++) {
            if (!(mask & bit)) f[mask] += f[mask | bit];
        }
    }
    // 按 g[T] 值分桶（带符号）
    for (int mask = 1; mask < size; mask++) {
        int c = f[mask];
        if (c == 0) continue;
        if (__builtin_popcount((unsigned)mask) & 1)
            bucket[c]++;
        else
            bucket[c]--;
    }
    ll ans = 0;
    for (int c = 1; c <= M; c++) {
        if (bucket[c] == 0) continue;
        ll term = powmod(c, K) * bucket[c] % MOD;
        ans += term;
        if (ans >= MOD) ans -= MOD;
        if (ans < 0) ans += MOD;
    }
    ans %= MOD;
    if (ans < 0) ans += MOD;
    printf("%lld\n", ans);
    return 0;
}
