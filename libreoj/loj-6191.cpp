// loj-6191 「美团 CodeM 复赛」配对游戏
// 题意：n 个人排成一排，各自独立等概率朝左(<)或朝右(>)。反复取相邻且
//       面对面的一对（即 "><"）删除，直到不存在这样的相邻对。求最后
//       剩余人数的期望，四舍五入保留三位小数。n <= 2000。
// 做法：下面证明任意删除顺序结果相同：把 '>' 当作左括号、'<' 当作右括号，
//       反复删掉最左的 "><" 正是括号匹配 —— '<' 若能匹配栈顶 '>' 就消去，
//       否则这个 '<' 永远无法再被消去（其左侧再无多余 '>'）。剩余人数
//       = 未匹配的 '<' 个数 + 最终栈内 '>' 的个数。
//       dp[h] = 扫描到当前位时栈高为 h 的概率（栈里只可能是 '>'）。
//       '>' 入栈 h+1；'<' 在 h>0 时消去栈顶 h-1，h=0 时累计一个未匹配项。
//       答案 = E[未匹配 '<'] + Σ h·P(最终栈高 h)。O(n^2)，n=2000 约 2e6。
#include <cstdio>
#include <vector>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<double> p(n + 2, 0.0), q(n + 2, 0.0);
    p[0] = 1.0;
    double unmatched = 0.0;  // E[未匹配 '<' 的个数]
    for (int i = 0; i < n; i++) {
        for (int h = 0; h <= i + 1; h++) q[h] = 0.0;
        for (int h = 0; h <= i; h++) {
            double v = p[h];
            if (v == 0.0) continue;
            // 朝右 '>'：入栈
            q[h + 1] += v * 0.5;
            // 朝左 '<'：栈非空则消去一个 '>'，否则留下（未匹配）
            if (h > 0) {
                q[h - 1] += v * 0.5;
            } else {
                unmatched += v * 0.5;
                q[0] += v * 0.5;
            }
        }
        p.swap(q);
    }
    double ans = unmatched;
    for (int h = 0; h <= n; h++) ans += h * p[h];
    printf("%.3f\n", ans);
    return 0;
}
