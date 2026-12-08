// LOJ 10246 「一本通 6.7 练习 3」取石子
// 状态只由 (z, k, B) 决定: z 个 1 石堆, k 个 >=2 的石堆, 其石子总和 B。
// 六种转移均由 (z,k,B) 封闭决定 (是否有 2 堆: B<3k; 是否有 >=3 堆: B>2k)。
// 对该 DAG 精确 DP 后归纳出如下闭式 (z 奇偶 / z mod 3 / k 分情形)。
#include <cstdio>

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n;
        if (scanf("%d", &n) != 1) return 0;
        int z = 0, k = 0, B = 0;
        for (int i = 0; i < n; ++i) {
            int a;
            scanf("%d", &a);
            if (a == 1) ++z;
            else { ++k; B += a; }
        }
        bool win;
        if (k == 0) {
            // 全是 1: 输当且仅当 z % 3 == 0
            win = (z % 3 != 0);
        } else if (k >= 2) {
            if (z % 2 == 1) win = true;
            else win = (((B + k) % 2) == 0);   // 输当且仅当 B+k 为奇
        } else { // k == 1
            if (z % 2 == 1) {
                win = !(z % 3 == 0 && B == 2);  // 仅 (z%3==0, B==2) 为败态
            } else {
                bool lose = (((B + 1) % 2) == 1);
                if (B == 2 && z % 3 != 0) lose = false;
                win = !lose;
            }
        }
        puts(win ? "YES" : "NO");
    }
    return 0;
}
