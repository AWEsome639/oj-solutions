// P1749 分饼干 II：k 人各拿不同正整数 ⇒ 最少要 1+2+…+k = k(k+1)/2 块
// 只要 N ≥ 这个最小和就一定可行（多余的往最大那个人身上加即可）
#include <cstdio>
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        long long N, k;
        scanf("%lld %lld", &N, &k);
        long long need = k * (k + 1) / 2;
        printf("%s\n", (N >= need) ? "Yes" : "No");
    }
    return 0;
}
