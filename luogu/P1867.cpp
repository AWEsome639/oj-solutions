// P1867 【Mc生存】经验值
// 生命初始 10、上限 10；每步先扣 x（x 可为负=治疗），扣完 ≤0 即死亡，本步及后续全无效
// 等级：从 m 升到 m+1 需 2^m 经验
#include <cstdio>
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    double life = 10.0;
    long long ex = 0;
    bool dead = false;
    for (int i = 0; i < n; ++i) {
        double x; long long a;
        if (scanf("%lf %lld", &x, &a) != 2) break;
        if (dead) continue;
        life -= x;
        if (life <= 1e-9) { dead = true; continue; }
        if (life > 10.0) life = 10.0;
        ex += a;
    }
    long long lv = 0, need = 1;
    while (ex >= need) { ex -= need; ++lv; need <<= 1; }
    printf("%lld %lld\n", lv, ex);
    return 0;
}
