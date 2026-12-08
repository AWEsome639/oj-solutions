// UOJ #605 【UER #9】知识网络
// 模型：图 G 有点权 lab[]（标签 1..k）。思考序列允许的相邻关系 =
//   (1) 原图有边 (u,v)；(2) lab[u]==lab[v]。
//   => 在 G 上把每个标签类连成团，f(p,q) = dist(p,q)+1（p!=q，dist 为边数），
//      不可达时 f = 2k+1。
// 每个标签类内部是团：第一次到达某类的节点 x（层 L）时，该类其余节点全在 L+1 层。
// 因此单源 BFS 只需 O(n+m)，每类只"展开"一次。
// 复杂度 O(n(n+m))：n,m=5e4 时约 1e10 基本操作 => 满规模会 TLE（见 .md 量化）。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>

using namespace std;

static const int MAXN = 50005;
static const int MAXK = 155;

int n, m, k;
vector<int> adj[MAXN];      // 原图边
vector<int> cls[MAXK];      // 每个标签类包含的点
int lab[MAXN];              // 点标签
int distv[MAXN];            // 当前 BFS 的距离
int dtag[MAXN];             // distv 的有效性戳
int classTag[MAXK];         // 类是否已在本轮 BFS 中展开
int que[MAXN];
long long ans[2 * MAXK + 5];

int main(void) {
    if (scanf("%d %d %d", &n, &m, &k) != 3) return 0;
    for (int i = 1; i <= n; ++i) {
        if (scanf("%d", &lab[i]) != 1) return 0;
        if (lab[i] < 1 || lab[i] > k) return 0;
    }
    for (int i = 0; i < m; ++i) {
        int u, v;
        if (scanf("%d %d", &u, &v) != 2) return 0;
        if (u < 1 || u > n || v < 1 || v > n) return 0;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    // 按标签分组（数据保证 1<=lab<=k）
    for (int i = 1; i <= n; ++i) cls[lab[i]].push_back(i);

    memset(dtag, 0, sizeof(dtag));
    memset(classTag, 0, sizeof(classTag));
    int stamp = 0;
    const int maxF = 2 * k + 1;

    for (int s = 1; s <= n; ++s) {
        ++stamp;
        int head = 0, tail = 0;
        que[tail++] = s;
        dtag[s] = stamp;
        distv[s] = 0;
        // 源点所在类在 0 层被触及 => 该类其余点全在 1 层
        {
            int c0 = lab[s];
            classTag[c0] = stamp;
            const size_t sc0 = cls[c0].size();
            for (size_t j = 0; j < sc0; ++j) {
                int v = cls[c0][j];
                if (dtag[v] != stamp) {
                    dtag[v] = stamp;
                    distv[v] = 1;
                    if (2 > maxF) abort();
                    ans[2]++;                       // f = dist+1 = 2
                    que[tail++] = v;
                }
            }
        }
        while (head < tail) {
            int u = que[head++];
            int du = distv[u];
            // (1) 先扫边：保证同层其它类成员能拿到正确层号
            const size_t su = adj[u].size();
            for (size_t j = 0; j < su; ++j) {
                int v = adj[u][j];
                if (dtag[v] != stamp) {
                    dtag[v] = stamp;
                    int dv = du + 1;
                    distv[v] = dv;
                    if (dv + 1 > maxF) abort();      // 不该发生：可达距离 <= 2k
                    ans[dv + 1]++;                   // f = dist+1
                    que[tail++] = v;
                }
            }
            // (2) 再展开 u 所属标签类（每个类每轮只展开一次）
            int c = lab[u];
            if (classTag[c] != stamp) {
                classTag[c] = stamp;
                const size_t sc = cls[c].size();
                for (size_t j = 0; j < sc; ++j) {
                    int v = cls[c][j];
                    if (dtag[v] != stamp) {
                        dtag[v] = stamp;
                        int dv = du + 1;
                        distv[v] = dv;
                        if (dv + 1 > maxF) abort();
                        ans[dv + 1]++;
                        que[tail++] = v;
                    }
                }
            }
        }
        // 不可达点对贡献 f = 2k+1
        long long reach = tail;                  // 本轮访问到的点数（含 s）
        ans[maxF] += (long long)(n - reach);
    }

    // 上面统计的是有序对，且 f 值对 (p,q)/(q,p) 相同 => 除 2
    for (int i = 1; i <= maxF; ++i) ans[i] /= 2;
    if (ans[1] != 0) abort();                    // dist>=1 => f>=2，防御性检查

    for (int i = 1; i <= maxF; ++i) {
        if (i > 1) putchar(' ');
        printf("%lld", ans[i]);
    }
    putchar('\n');
    return 0;
}
