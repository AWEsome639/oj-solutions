// UOJ #134 【UR #9】App 管理器
// 混合图强连通定向（每条形如 a->b 的边必须保留方向；无向边二选一）。
//
// 做法：增量"耳分解"。维护点集 S：
//   (I1) S 在已定向下强连通；
//   (I2) 每条已定向的无向边两端都在 S 内（因此 S 内点出发的未定向边必然通往 S 外或未定）。
// 每轮：取一条 S -> V\S 的可正向通过边 e=(u,v)，再找一条 v 回到 S 的"回程路" P
// （只走未定向无向边 / 有向边正向，且不使用 e 本身），e+P 即一条耳；沿 e、P 定向，
// 把 P 上的新点并入 S。重复直到 S=V。
// 回程路优先用"反向 BFS 树"（一次性 O(n+m)，每候选 O(路长) 校验是否误用 e），
// 校验不过的候选再退回逐条正向 BFS，保证不漏解。
#include <cstdio>
#include <vector>
#include <utility>
#include <algorithm>
using namespace std;

int n, m;
vector<int> A, B, T;                  // 边端点；T=0 无向，T=1 有向 a->b
vector<vector<pair<int,int> > > adj;  // adj[u]: (边号 e, 方向 d)  d=0: 从 A[e] 出发, d=1: 从 B[e] 出发
vector<char> ori;                     // 无向边是否已定向
vector<int> ans;
vector<char> inS;
vector<int> Slist;
vector<vector<pair<int,int> > > radj;   // radj[w]: (e,d) 正向弧 tail--e(d)--> w

static inline int other(int e, int u) { return A[e] == u ? B[e] : A[e]; }

// 正向可达性：边 e 能否从 u 出发走
static inline bool fwd(int e, int u) {
    if (T[e] == 1) return A[e] == u;      // 有向边只能 a->b
    return !ori[e];                        // 已定向的无向边不再可用（其两端都在 S）
}
// 正向方向码：从 u 出发经 e 走，答案是 0/1
static inline int dircode(int e, int u) { return A[e] == u ? 0 : 1; }

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    A.resize(m); B.resize(m); T.resize(m);
    adj.assign(n + 1, vector<pair<int,int> >());
    radj.assign(n + 1, vector<pair<int,int> >());
    ori.assign(m, 0); ans.assign(m, 0);
    for (int i = 0; i < m; i++) {
        int a, b, t;
        if (scanf("%d %d %d", &a, &b, &t) != 3) return 0;
        A[i] = a; B[i] = b; T[i] = t;
        adj[a].push_back(make_pair(i, 0));
        radj[b].push_back(make_pair(i, 0));
        if (t == 0) { adj[b].push_back(make_pair(i, 1)); radj[a].push_back(make_pair(i, 1)); }
    }
    inS.assign(n + 1, 0);

    if (n == 1) { for (int i = 0; i < m; i++) puts("0"); return 0; }
    if (m == 0) { for (int i = 0; i < m; i++) puts("0"); return 0; }

    inS[1] = 1; Slist.push_back(1);

    vector<int> din(n + 1, -1), pin(n + 1, -1), pein(n + 1, -1), pdin(n + 1, 0);
    vector<int> vis(n + 1, 0), par(n + 1, -1), parE(n + 1, -1), parD(n + 1, 0);
    vector<int> que; que.reserve(n + 1);
    int stamp = 0;
    vector<pair<int,int> > cand;    // 候选 (边, 从 S 侧出发的端点 u)  实际存 (e,u)
    vector<pair<int,int> > badc;    // 反向 BFS 树路误用 e 的候选
    vector<int> addv;

    while ((int)Slist.size() < n) {
        // ---------- 1. 反向 BFS：求各点"回到 S"的最短路（只用可用边） ----------
        // din[w] = 从 w 正向走到 S 的最短距离；pin 为正向路径上 w 的后继
        for (int i = 0; i <= n; i++) din[i] = -1;
        int head = 0, tail = 0;
        for (size_t q = 0; q < Slist.size(); q++) { int s = Slist[q]; din[s] = 0; que.push_back(s); tail++; }
        while (head < tail) {
            int w = que[head++];
            for (size_t k = 0; k < radj[w].size(); k++) {
                int f = radj[w][k].first, d = radj[w][k].second;   // 正向弧: tail --f(d)--> w
                if (T[f] == 0 && ori[f]) continue;
                int z = (d == 0) ? A[f] : B[f];                    // 正向弧的尾
                if (din[z] != -1) continue;
                din[z] = din[w] + 1;
                pin[z] = w;
                pein[z] = f;
                pdin[z] = d;                                       // 正向 z->w 的答案码
                que.push_back(z); tail++;
            }
        }
        que.clear();

        // ---------- 2. 收集候选 ----------
        cand.clear(); badc.clear();
        for (size_t si = 0; si < Slist.size(); si++) {
            int u = Slist[si];
            for (size_t k = 0; k < adj[u].size(); k++) {
                int e = adj[u][k].first;
                int v = other(e, u);
                if (inS[v]) continue;
                if (!fwd(e, u)) continue;
                cand.push_back(make_pair(e, u));
            }
        }
        if (cand.empty()) break;   // 题目保证有解，不应发生

        bool done = false;
        // ---------- 3. 先按 din 升序试：树路不用 e 的立刻成功 ----------
        vector<pair<int,int> > order = cand;  // (e,u)
        // 稳定排序：din[v] 升序（din=-1 即走不回去的排最后）
        {
            vector<pair<int,pair<int,int> > > tmp;
            for (size_t i = 0; i < order.size(); i++) {
                int v = other(order[i].first, order[i].second);
                int d = din[v];
                tmp.push_back(make_pair(d < 0 ? 1000000 : d, order[i]));
            }
            sort(tmp.begin(), tmp.end());
            for (size_t i = 0; i < tmp.size(); i++) order[i] = tmp[i].second;
        }
        for (size_t i = 0; i < order.size() && !done; i++) {
            int e = order[i].first, u = order[i].second;
            int v = other(e, u);
            if (din[v] < 0) { badc.push_back(make_pair(e, u)); continue; } // 树里都回不去，先记为 bad
            // 沿 pin 链检查是否用到 e（e 的两端为 u(inS) 与 v）
            bool uses = false;
            int cur = v;
            while (cur != -1 && din[cur] > 0) {
                if (pein[cur] == e) { uses = true; break; }
                cur = pin[cur];
            }
            if (uses) { badc.push_back(make_pair(e, u)); continue; }
            // 成功：定向 e 为 u->v
            if (T[e] == 0) { ori[e] = 1; ans[e] = dircode(e, u); }
            // 沿链定向 v -> ... -> S
            addv.clear();
            cur = v;
            while (cur != -1 && din[cur] > 0) {
                int f = pein[cur];
                if (T[f] == 0) { ori[f] = 1; ans[f] = pdin[cur]; }
                addv.push_back(cur);
                cur = pin[cur];
            }
            for (size_t q = 0; q < addv.size(); q++) { inS[addv[q]] = 1; Slist.push_back(addv[q]); }
            done = true;
        }

        // ---------- 4. 兜底：对 bad 候选逐条正向 BFS（去掉 e） ----------
        for (size_t i = 0; i < badc.size() && !done; i++) {
            int e = badc[i].first, u = badc[i].second;
            int v = other(e, u);
            ++stamp;
            int hh = 0, tt = 0;
            vis[v] = stamp; par[v] = -1;
            que.clear(); que.push_back(v); tt = 1;
            int hitW = -1, hitE = -1, hitD = 0;
            while (hh < tt && hitW < 0) {
                int w = que[hh++];
                for (size_t k = 0; k < adj[w].size(); k++) {
                    int f = adj[w][k].first;
                    if (f == e) continue;
                    if (!fwd(f, w)) continue;
                    int z = other(f, w);
                    if (inS[z]) { hitW = w; hitE = f; hitD = dircode(f, w); break; }
                    if (vis[z] == stamp) continue;
                    vis[z] = stamp; par[z] = w; parE[z] = f; parD[z] = dircode(f, w);
                    que.push_back(z); tt++;
                }
            }
            if (hitW < 0) continue;
            if (T[e] == 0) { ori[e] = 1; ans[e] = dircode(e, u); }
            addv.clear();
            int cur = hitW;
            while (cur != v) {
                int f = parE[cur];
                if (T[f] == 0) { ori[f] = 1; ans[f] = parD[cur]; }
                addv.push_back(cur);
                cur = par[cur];
            }
            addv.push_back(v);
            if (T[hitE] == 0) { ori[hitE] = 1; ans[hitE] = hitD; }
            for (size_t q = 0; q < addv.size(); q++) { inS[addv[q]] = 1; Slist.push_back(addv[q]); }
            done = true;
        }
        que.clear();
        if (!done) break;      // 题目保证有解，不应发生
    }

    for (int i = 0; i < m; i++) printf("%d\n", T[i] == 1 ? 0 : ans[i]);
    return 0;
}
