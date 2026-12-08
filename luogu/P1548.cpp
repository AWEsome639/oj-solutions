// [NOIP 1997 普及组] 棋盘问题
// 总矩形数（含正方形）= C(N+1,2) * C(M+1,2) = N(N+1)/2 * M(M+1)/2
// 正方形数 = Σ_{k=1}^{min(N,M)} (N-k+1)(M-k+1)
// 长方形（不含正方形）= 总矩形 − 正方形
#include <cstdio>
#include <algorithm>
using namespace std;
typedef long long ll;
int main() {
    int N, M;
    if (scanf("%d %d", &N, &M) != 2) return 0;
    ll total = (ll)N * (N + 1) / 2 * ((ll)M * (M + 1) / 2);
    ll sq = 0;
    for (int k = 1; k <= min(N, M); ++k) sq += (ll)(N - k + 1) * (M - k + 1);
    printf("%lld %lld\n", sq, total - sq);
    return 0;
}
