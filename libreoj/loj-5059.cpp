// LOJ P5059 「POI2017 R2」集装箱 Shipping containers
// k 个等差数列加 1；根号分治：小公差 d<=B 按 d 分组做差分（每组 O(n)）；
// 大公差 d>B 时项数 l <= n/d < B，直接逐项加。总 O((n+k)*sqrt(n))。
#include <cstdio>
#include <vector>
#include <cmath>
using namespace std;

int main() {
    int n, k;
    if (scanf("%d %d", &n, &k) != 2) return 0;
    vector<int> A(k), L(k), D(k);
    for (int i = 0; i < k; i++) scanf("%d %d %d", &A[i], &L[i], &D[i]);

    int B = (int)sqrt((double)n) + 1;
    vector<long long> ans(n + 2, 0);

    // 大公差：逐项
    for (int i = 0; i < k; i++) {
        if (D[i] <= B) continue;
        long long pos = A[i];
        for (int j = 0; j < L[i]; j++, pos += D[i]) ans[pos]++;
    }
    // 小公差：按 d 分组差分
    vector<vector<int>> bucket(B + 1);
    for (int i = 0; i < k; i++) if (D[i] <= B) bucket[D[i]].push_back(i);
    vector<long long> diff(n + B + 3, 0);
    for (int d = 1; d <= B; d++) {
        if (bucket[d].empty()) continue;
        long long maxPos = 0;
        for (int id : bucket[d]) {
            long long s = A[id], e = (long long)A[id] + (long long)L[id] * d; // 结束标记位置
            diff[s]++; diff[e]--;
            if (e > maxPos) maxPos = e;
        }
        // 按余数顺扫
        for (int r = 1; r <= d && r <= n; r++) {
            long long cur = 0;
            for (long long pos = r; pos <= n; pos += d) { cur += diff[pos]; ans[pos] += cur; }
        }
        // 清空（只清到 maxPos）
        for (int id : bucket[d]) {
            long long s = A[id], e = (long long)A[id] + (long long)L[id] * d;
            diff[s] = 0; diff[e] = 0;
        }
        (void)maxPos;
    }
    for (int i = 1; i <= n; i++) printf("%lld%c", ans[i], i == n ? '\n' : ' ');
    return 0;
}
