// LOJ 4334 「CSP-S 2024」决斗
// 每只怪兽至多攻击一次；若 r_i > r_j 可击杀 j。怪兽可先攻击后被杀。
// 故最优 = 最大匹配（单向严格大于），答案 = n - 最大匹配数。
// 排序后双指针贪心：按攻击者从小到大，逐个吃掉当前最小的可吃目标。
#include <cstdio>
#include <algorithm>
#include <vector>
using namespace std;

int main() {
    if (FILE *f = fopen("duel.in", "r")) {  // LOJ 文件 IO 题
        fclose(f);
        freopen("duel.in", "r", stdin);
        freopen("duel.out", "w", stdout);
    }
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<int> r(n);
    for (int i = 0; i < n; i++) scanf("%d", &r[i]);
    sort(r.begin(), r.end());
    int alive = 0;  // 指向当前最小的“尚未被击杀”的怪兽
    for (int j = 0; j < n; j++)
        if (r[j] > r[alive]) alive++;
    printf("%d\n", n - alive);
    return 0;
}
