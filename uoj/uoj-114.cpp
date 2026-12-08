// UOJ #114 【UER #2】信息的交换
// 统计有多少张简单无向图 G，使得题目给定的 DFS 过程结束后第 i 个人手中是 a_i。
//
// 关键观察：
//  1. dfs(v) 里 v 向孩子 u 交换发生在 u 尚未访问时，所以 u 此刻手里还是自己的编号。
//     于是 v 结束时的手机内容 = 它最后（编号最大）的那个孩子的编号；
//     若 v 是叶子，则 v 手里的内容是"进入 v 之前父节点手里那份"，
//     而父节点手里那份正是"上一个兄弟的编号"（是第一个孩子时继续递归往上传）。
//  2. 把每个连通分量（a 的一个轮换）按"根=最小点"旋转，得到该分量的顶点序 O。
//     可以验证 a_v 恰好等于 v 在 O 中的后继（按分量循环）。反过来，O 也完全确定了
//     a 的每个轮换，因此 a 的轮换分解 ↔ 每个分量的顶点序。
//  3. 给定顶点序 s[0..m-1]（s[0] 为根），树必须满足
//        O(v) = [v] + O(u_k) + O(u_{k-1}) + ... + O(u_1)，u_1<...<u_k 为孩子，
//     即每个节点的孩子块在序列里连续、且孩子编号沿序列严格递减。于是计数变成
//     "对序列做递归连续分段，段首（孩子编号）严格递减"。
//  4. 一张图 = 一棵 DFS 树 + 若干"祖先—后代"回边。对边 (a,c)（c 为 a 的孩子）而言，
//     与 a 相邻的后代 d∈subtree(c)\{c} 可以作为回边当且仅当 d > c（否则 a 扫到 d 时
//     d 还没被访问，d 会变成 a 的孩子，树就变了）。故每个非根点 v 贡献
//     2^{ #{d∈block(v)\{v} : d > v} }。
//
// DP：f(l,r) = 块 s[l..r]（根为 s[l]）的权值
//        = 2^{h(l,r)} * G(l+1,r),   h(l,r)=#{d∈s[l+1..r]: d>s[l]}
//     G(a,b) = 把 s[a..b] 切成若干兄弟块（段首严格递减）的总权值
//            = sum_k f(a,k) * (k==b ? 1 : (s[k+1]<s[a] ? G(k+1,b) : 0))
//     用 G(a,b,v)=[s[a]<v]*G(a,b) 消掉阈值维度，O(m^3/6) 即可。
#include <cstdio>
#include <vector>
using namespace std;

typedef long long ll;
static const int MOD = 998244353;

static int n;
static vector<int> a;      // 0-indexed permutation
static vector<char> vis;

static ll G[505][505];     // G[a][b]，a>b 时视为 1
static int Fk[505];        // 当前 a 行算出的 f(a,k)
static int s[505];         // 当前分量的顶点序
static ll pw2[505];

int main() {
    if (scanf("%d", &n) != 1) return 0;
    a.assign(n, 0);
    for (int i = 0; i < n; i++) {
        if (scanf("%d", &a[i]) != 1) return 0;
        a[i]--;
    }
    pw2[0] = 1;
    for (int i = 1; i <= n; i++) pw2[i] = pw2[i - 1] * 2 % MOD;

    vis.assign(n, 0);
    ll ans = 1;
    for (int i = 0; i < n; i++) {
        if (vis[i]) continue;
        // 取出一个轮换，旋转到最小值开头
        int m = 0;
        for (int x = i; !vis[x]; x = a[x]) {
            vis[x] = 1;
            s[m++] = x;
        }
        if (m == 1) continue;                    // 单点分量：只有孤立点，1 种
        int pos = 0;
        for (int j = 1; j < m; j++)
            if (s[j] < s[pos]) pos = j;
        static int t[505];
        for (int j = 0; j < m; j++) t[j] = s[(pos + j) % m];
        for (int j = 0; j < m; j++) s[j] = t[j];

        // 倒序处理块首位置，dp 出 G[1][m-1]（根所在的整段不计 2^h）
        for (int aa = m - 1; aa >= 1; aa--) {
            int h = 0;
            for (int k = aa; k < m; k++) {
                if (k > aa && s[k] > s[aa]) h++;
                ll inside = (aa + 1 > k) ? 1 : G[aa + 1][k];
                Fk[k] = (int)(pw2[h] * inside % MOD);
            }
            for (int b = aa; b < m; b++) {
                ll tot = 0;
                for (int k = aa; k <= b; k++) {
                    ll v = Fk[k];
                    if (k < b) {
                        if (s[k + 1] < s[aa]) v = v * G[k + 1][b] % MOD;
                        else v = 0;
                    }
                    tot += v;
                }
                G[aa][b] = tot % MOD;
            }
        }
        ans = ans * G[1][m - 1] % MOD;
    }
    printf("%lld\n", ans);
    return 0;
}
