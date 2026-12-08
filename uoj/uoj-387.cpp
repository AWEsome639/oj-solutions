// UOJ #387 【UNR #3】To Do Tree
// 树上的批调度：父必须先于子完成，每周最多 m 个，求最少周数并输出方案。
// 做法 = Hu 算法（out-tree 反向后是 in-tree，单位时间、m 台机器）：每周在“父已做完”
// 的可用集合里，取剩余高度（到最深叶子的节点数）最大的至多 m 个。
#include <cstdio>
#include <vector>
#include <queue>
#include <utility>

static const int MAXN = 100005;

int fa[MAXN];
int h[MAXN];                    // 剩余高度：以自己为顶的最长向下链的节点数（叶子 = 1）
std::vector<int> ch[MAXN];

int main() {
    int n = 0, m = 0;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 2; i <= n; ++i) {
        int f = 0;
        if (scanf("%d", &f) != 1) return 0;
        fa[i] = f;
        ch[f].push_back(i);
    }
    for (int i = 1; i <= n; ++i) h[i] = 1;
    for (int i = n; i >= 2; --i)      // f_i < i，倒序即可拓扑
        if (h[i] + 1 > h[fa[i]]) h[fa[i]] = h[i] + 1;

    std::priority_queue<std::pair<int, int> > pq;   // (高度, 编号) 大根堆
    pq.push(std::make_pair(h[1], 1));

    std::vector<std::vector<int> > ans;
    std::vector<int> nxt;
    while (!pq.empty()) {
        std::vector<int> week;
        nxt.clear();
        for (int k = 0; k < m && !pq.empty(); ++k) {
            std::pair<int, int> t = pq.top();
            pq.pop();
            int v = t.second;
            week.push_back(v);
            for (std::size_t j = 0; j < ch[v].size(); ++j) nxt.push_back(ch[v][j]);
        }
        for (std::size_t j = 0; j < nxt.size(); ++j)    // 儿子只能下一周才能做
            pq.push(std::make_pair(h[nxt[j]], nxt[j]));
        ans.push_back(week);
    }

    printf("%d\n", (int)ans.size());
    for (std::size_t i = 0; i < ans.size(); ++i) {
        printf("%d", (int)ans[i].size());
        for (std::size_t j = 0; j < ans[i].size(); ++j) printf(" %d", ans[i][j]);
        printf(" \n");              // 行末必须有一个空格，最后一行必须有回车
    }
    return 0;
}
