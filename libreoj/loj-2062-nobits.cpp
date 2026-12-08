// LOJ 2062 「HAOI2016」地图
// 仙人掌（每条边至多属于一个简单环）。询问 (ty,x,y)：把 1->x 的所有简单路径上的边堵死，
// 从 x 可到达的点集 = 以 1 为根的"块树"上 x 的子树。求子树内值 <= y 且出现次数为
// 奇数(ty=1) / 偶数且>0(ty=0) 的颜色种数。
// 做法：Tarjan 求点双（仙人掌中每块是桥或环），块内 dfn 最小者为顶，其余点父亲记为该顶 -> 点树。
// 点树自底向上合并动态值域线段树（值坐标压缩）；值域线段树每节点存 4 个计数：
// 状态 (奇偶, 是否>=2) ∈ {0,1,2,3}；合并同值状态：0 为单位, 否则 par=par1^par2, ge2=1。
#include <cstdio>
#include <cstring>
#include <cmath>
#include <cstdlib>
#include <vector>
#include <string>
#include <algorithm>
#include <map>
#include <set>
#include <queue>
#include <iostream>
using namespace std;

int MAXX;
vector<int> lc, rc, cnt0, cnt1, cnt2, cnt3;
int tot = 0;

inline int newNode() {
    ++tot;
    lc[tot] = rc[tot] = 0;
    cnt0[tot] = cnt1[tot] = cnt2[tot] = cnt3[tot] = 0;
    return tot;
}

void insert_(int &o, int l, int r, int pos) {
    if (!o) o = newNode();
    if (l == r) { cnt0[o] = 0; cnt1[o] = 1; cnt2[o] = 0; cnt3[o] = 0; return; }
    int mid = (l + r) >> 1;
    if (pos <= mid) insert_(lc[o], l, mid, pos);
    else insert_(rc[o], mid + 1, r, pos);
    cnt0[o] = cnt0[lc[o]] + cnt0[rc[o]];
    cnt1[o] = cnt1[lc[o]] + cnt1[rc[o]];
    cnt2[o] = cnt2[lc[o]] + cnt2[rc[o]];
    cnt3[o] = cnt3[lc[o]] + cnt3[rc[o]];
}

int mergeTree(int x, int y, int l, int r) {
    if (!x) return y;
    if (!y) return x;
    if (l == r) {
        int s1 = cnt1[x] ? 1 : (cnt2[x] ? 2 : (cnt3[x] ? 3 : 0));
        int s2 = cnt1[y] ? 1 : (cnt2[y] ? 2 : (cnt3[y] ? 3 : 0));
        int s;
        if (s1 == 0) s = s2;
        else if (s2 == 0) s = s1;
        else s = 2 | ((s1 & 1) ^ (s2 & 1));
        cnt0[x] = cnt1[x] = cnt2[x] = cnt3[x] = 0;
        if (s == 0) cnt0[x] = 1;
        else if (s == 1) cnt1[x] = 1;
        else if (s == 2) cnt2[x] = 1;
        else cnt3[x] = 1;
        return x;
    }
    int mid = (l + r) >> 1;
    lc[x] = mergeTree(lc[x], lc[y], l, mid);
    rc[x] = mergeTree(rc[x], rc[y], mid + 1, r);
    cnt0[x] = cnt0[lc[x]] + cnt0[rc[x]];
    cnt1[x] = cnt1[lc[x]] + cnt1[rc[x]];
    cnt2[x] = cnt2[lc[x]] + cnt2[rc[x]];
    cnt3[x] = cnt3[lc[x]] + cnt3[rc[x]];
    return x;
}

void queryPrefix(int o, int l, int r, int qy, int &odd, int &evenPos) {
    if (!o || qy < l) return;
    if (r <= qy) { odd += cnt1[o] + cnt3[o]; evenPos += cnt2[o]; return; }
    int mid = (l + r) >> 1;
    queryPrefix(lc[o], l, mid, qy, odd, evenPos);
    queryPrefix(rc[o], mid + 1, r, qy, odd, evenPos);
}

// ---------------- 快速输入（流式，防大输入截断） ----------------
static char inBuf[1 << 20];
static int inLen = 0, inPos = 0;
inline int gc() {
    if (inPos >= inLen) { inLen = (int)fread(inBuf, 1, sizeof(inBuf), stdin); inPos = 0; if (inLen <= 0) return -1; }
    return inBuf[inPos++];
}
inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

int main() {

    int n = readInt(), m = readInt();
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) a[i] = readInt();

    vector<int> eu(m), ev(m);
    vector<vector<int> > adj(n + 1);
    for (int i = 0; i < m; i++) {
        int x = readInt(), y = readInt();
        eu[i] = x; ev[i] = y;
        adj[x].push_back(i);
        adj[y].push_back(i);
    }

    // 值坐标压缩
    vector<int> vals(a.begin() + 1, a.end());
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int V = (int)vals.size();
    vector<int> rank_(n + 1);
    for (int i = 1; i <= n; i++) rank_[i] = (int)(lower_bound(vals.begin(), vals.end(), a[i]) - vals.begin()) + 1;
    MAXX = (V >= 1 ? V : 1);

    int nodeLimit = n * 21 + 100;
    lc.assign(nodeLimit, 0); rc.assign(nodeLimit, 0);
    cnt0.assign(nodeLimit, 0); cnt1.assign(nodeLimit, 0);
    cnt2.assign(nodeLimit, 0); cnt3.assign(nodeLimit, 0);

    // Tarjan 求点双（迭代）
    vector<int> dfn(n + 1, 0), low(n + 1, 0), par(n + 1, 0), parEdge(n + 1, -1), it(n + 1, 0);
    vector<int> estack, vstack;
    int timer = 0;
    dfn[1] = low[1] = ++timer;
    vstack.push_back(1);
    while (!vstack.empty()) {
        int u = vstack.back();
        if (it[u] < (int)adj[u].size()) {
            int eid = adj[u][it[u]++];
            if (eid == parEdge[u]) continue;
            int v = eu[eid] ^ ev[eid] ^ u;
            if (!dfn[v]) {
                parEdge[v] = eid;
                dfn[v] = low[v] = ++timer;
                estack.push_back(eid);
                vstack.push_back(v);
            } else if (dfn[v] < dfn[u]) {
                estack.push_back(eid);
                if (dfn[v] < low[u]) low[u] = dfn[v];
            }
        } else {
            vstack.pop_back();
            if (!vstack.empty()) {
                int p = vstack.back();
                if (low[u] < low[p]) low[p] = low[u];
                if (low[u] >= dfn[p]) {
                    vector<int> verts;
                    while (true) {
                        int e = estack.back(); estack.pop_back();
                        verts.push_back(eu[e]);
                        verts.push_back(ev[e]);
                        if (e == parEdge[u]) break;
                    }
                    int top = -1, best = INT_MAX;
                    for (size_t k = 0; k < verts.size(); k++) {
                        int v = verts[k];
                        if (dfn[v] < best) { best = dfn[v]; top = v; }
                    }
                    for (size_t k = 0; k < verts.size(); k++) {
                        int v = verts[k];
                        if (v != top && par[v] == 0) par[v] = top;
                    }
                }
            }
        }
    }

    // 点树：BFS 序（父先于子）
    vector<vector<int> > ch(n + 1);
    for (int v = 2; v <= n; v++) ch[par[v] ? par[v] : 1].push_back(v);
    vector<int> order;
    order.reserve(n);
    {
        vector<int> q;
        q.push_back(1);
        for (size_t i = 0; i < q.size(); i++) {
            int u = q[i];
            order.push_back(u);
            for (size_t k = 0; k < ch[u].size(); k++) q.push_back(ch[u][k]);
        }
    }

    // 询问
    int Q = readInt();
    vector<int> qty(Q), qy(Q), qhead(n + 1, -1), qnext(Q);
    for (int i = 0; i < Q; i++) {
        int ty = readInt(), x = readInt(), y = readInt();
        qty[i] = ty; qy[i] = y;
        qnext[i] = qhead[x];
        qhead[x] = i;
    }

    vector<int> rootOf(n + 1, 0);
    vector<int> ansOdd(Q, 0), ansEven(Q, 0);

    for (int idx = (int)order.size() - 1; idx >= 0; idx--) {
        int u = order[idx];
        int rt = 0;
        insert_(rt, 1, MAXX, rank_[u]);
        for (size_t k = 0; k < ch[u].size(); k++) {
            int v = ch[u][k];
            rt = mergeTree(rt, rootOf[v], 1, MAXX);
            rootOf[v] = 0;
        }
        rootOf[u] = rt;
        for (int qi = qhead[u]; qi != -1; qi = qnext[qi]) {
            int odd = 0, evenPos = 0;
            int y = qy[qi];
            int r = (int)(upper_bound(vals.begin(), vals.end(), y) - vals.begin());
            if (r > 0) queryPrefix(rt, 1, MAXX, r, odd, evenPos);
            ansOdd[qi] = odd;
            ansEven[qi] = evenPos;
        }
    }

    string out;
    out.reserve((size_t)Q * 8);
    char tmp[16];
    for (int i = 0; i < Q; i++) {
        int v = (qty[i] == 1) ? ansOdd[i] : ansEven[i];
        int len = 0;
        if (v == 0) tmp[len++] = '0';
        while (v > 0) { tmp[len++] = (char)('0' + v % 10); v /= 10; }
        while (len > 0) out.push_back(tmp[--len]);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
