// LOJ 3549 「COI 2020」Paint
// 题意：R*S 网格，每次把 (r,s) 所在同色四连通块整体染成 c，求最终颜色。
//
// 复杂度的关键：不能每次操作都去扫整个连通块的邻居表（原写法在
// 「大块被反复染成没有相邻同色块的颜色」时退化成 O(Q * 邻居数)）。
// 按连通块大小做根号分治（阈值 B）：
//   - 小块（像素数 <= B）：查询时扫描自己的像素找邻居，单次 O(B)；
//   - 大块（像素数 >  B）：维护 byColor[颜色] -> 相邻连通块 id 列表，
//     查询时直接取 byColor[c]，均摊 O(1) 取候选；
// 只有真正发生合并时才搬运数据，合并总数 <= N-1，用按像素数小并大
// 保证每个像素被搬运 O(log N) 次。
#include <bits/stdc++.h>
using namespace std;

static const int B = 320;

// ---------- 快速输入 ----------
static const int IBUF = 1 << 20;
static char inbuf[IBUF];
static int ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos >= ilen) {
        ilen = (int)fread(inbuf, 1, IBUF, stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return inbuf[ipos++];
}
static int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    int sgn = 1;
    if (c == '-') { sgn = -1; c = gc(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x * sgn;
}

// ---------- 组件数据结构 ----------
static int R, S, W, K;  // K = 组件数，同时作为填充边界的哨兵 id
static vector<int> par, col, comp_id;
static vector<unsigned char> isLarge;
static vector<vector<int> > pix, largeList;
static vector<unordered_map<int, vector<int> > > byColor;
static vector<int> vis;
static int cookie = 0;

static inline int findRoot(int x) {
    while (par[x] != x) {
        par[x] = par[par[x]];
        x = par[x];
    }
    return x;
}

// 把一个还是小块的组件标记为大块：建立它的 byColor 表，
// 并把自己登记到每个邻居的 largeList 里。
static void declareLarge(int id) {
    isLarge[id] = 1;
    ++cookie;
    int ck = cookie;
    vector<int> &px = pix[id];
    for (size_t i = 0; i < px.size(); ++i) {
        int p = px[i];
        int nb[4];
        nb[0] = p - 1; nb[1] = p + 1; nb[2] = p - W; nb[3] = p + W;
        for (int k = 0; k < 4; ++k) {
            int nid = comp_id[nb[k]];
            if (nid < K && nid != id && vis[nid] != ck) {
                vis[nid] = ck;
                largeList[nid].push_back(id);
                byColor[id][col[nid]].push_back(nid);
            }
        }
    }
}

// 收集与 id 相邻的、颜色恰为 c 的当前根（去重），并清掉大块 byColor[c] 中已用条目。
static void neighborsByColor(int id, int c, vector<int> &out) {
    out.clear();
    ++cookie;
    int ck = cookie;
    if (isLarge[id]) {
        unordered_map<int, vector<int> >::iterator it = byColor[id].find(c);
        if (it != byColor[id].end()) {
            vector<int> &vec = it->second;
            for (size_t i = 0; i < vec.size(); ++i) {
                int r = findRoot(vec[i]);
                if (r != id && col[r] == c && vis[r] != ck) {
                    vis[r] = ck;
                    out.push_back(r);
                }
            }
            vec.clear();
        }
    } else {
        vector<int> &px = pix[id];
        for (size_t i = 0; i < px.size(); ++i) {
            int p = px[i];
            int nbs[4];
            nbs[0] = p - 1; nbs[1] = p + 1; nbs[2] = p - W; nbs[3] = p + W;
            for (int k = 0; k < 4; ++k) {
                int nid = comp_id[nbs[k]];
                if (nid < K && nid != id && col[nid] == c && vis[nid] != ck) {
                    vis[nid] = ck;
                    out.push_back(nid);
                }
            }
        }
    }
}

// 收集与 id 相邻的当前「大块」根（去重）。
static void collectLarge(int id, vector<int> &out) {
    out.clear();
    ++cookie;
    int ck = cookie;
    vector<int> &ls = largeList[id];
    for (size_t i = 0; i < ls.size(); ++i) {
        int r = findRoot(ls[i]);
        if (r != id && isLarge[r] && vis[r] != ck) {
            vis[r] = ck;
            out.push_back(r);
        }
    }
}

static vector<int> tmpVec;

// 合并两个不同的根，返回新根。
static int mergeComp(int a, int b) {
    if (!isLarge[a] && isLarge[b]) {
        declareLarge(a);
    } else if (isLarge[a] && !isLarge[b]) {
        declareLarge(b);
    }
    // 按像素数小并大
    if (pix[a].size() > pix[b].size()) swap(a, b);
    par[a] = b;
    {
        vector<int> &pa = pix[a];
        vector<int> &pb = pix[b];
        // 不做精确 reserve：否则每次合并都整块重分配+拷贝，退化成 O(N^2)。
        // 直接 push_back，让 vector 按几何级数扩容（均摊 O(1)）。
        for (size_t i = 0; i < pa.size(); ++i) {
            comp_id[pa[i]] = b;
            pb.push_back(pa[i]);
        }
        vector<int>().swap(pa);
    }
    // 合并 largeList（小并大，然后去重并解析到当前根）
    if (largeList[a].size() > largeList[b].size())
        largeList[a].swap(largeList[b]);
    {
        vector<int> &la = largeList[a];
        vector<int> &lb = largeList[b];
        for (size_t i = 0; i < la.size(); ++i) lb.push_back(la[i]);
        vector<int>().swap(la);
    }
    collectLarge(b, tmpVec);
    largeList[b].swap(tmpVec);
    // 合并 byColor（只可能俩都是大块或俩都是小块）
    if (!byColor[a].empty() || !byColor[b].empty()) {
        if (byColor[a].size() > byColor[b].size())
            byColor[a].swap(byColor[b]);
        for (unordered_map<int, vector<int> >::iterator it = byColor[a].begin();
             it != byColor[a].end(); ++it) {
            vector<int> &v2 = byColor[b][it->first];
            vector<int> &v1 = it->second;
            if (v1.size() > v2.size()) v1.swap(v2);
            for (size_t j = 0; j < v1.size(); ++j) v2.push_back(v1[j]);
            vector<int>().swap(v1);
        }
        byColor[a].clear();
    }
    if (!isLarge[b] && pix[b].size() > (size_t)B) declareLarge(b);
    return b;
}

// ---------- 快速输出 ----------
static const int OBUF = 1 << 20;
static char outbuf[OBUF];
static int opos = 0;
static void flushOut() {
    if (opos) { fwrite(outbuf, 1, opos, stdout); opos = 0; }
}
static inline void putCh(char c) {
    if (opos >= OBUF) flushOut();
    outbuf[opos++] = c;
}
static void putInt(int x) {
    if (x == 0) { putCh('0'); return; }
    char tmp[16];
    int n = 0;
    if (x < 0) { putCh('-'); x = -x; }
    while (x > 0) { tmp[n++] = char('0' + x % 10); x /= 10; }
    while (n > 0) putCh(tmp[--n]);
}

int main() {
    R = readInt();
    S = readInt();
    if (R <= 0 || S <= 0) return 0;
    int N = R * S;
    W = S + 2;
    int P = (R + 2) * W;
    vector<int> init(P, -1);
    for (int r = 1; r <= R; ++r) {
        int base = r * W;
        for (int s = 1; s <= S; ++s) init[base + s] = readInt();
    }

    par.reserve(N + 1);
    col.reserve(N + 1);
    isLarge.reserve(N + 1);
    pix.reserve(N + 1);
    largeList.reserve(N + 1);
    byColor.reserve(N + 1);
    comp_id.assign(P, -1);

    vector<int> stk;
    stk.reserve(N);
    for (int r = 1; r <= R; ++r) {
        int base = r * W;
        for (int s = 1; s <= S; ++s) {
            int start = base + s;
            if (comp_id[start] != -1) continue;
            int id = (int)col.size();
            int c = init[start];
            comp_id[start] = id;
            par.push_back(id);
            col.push_back(c);
            isLarge.push_back(0);
            pix.emplace_back();
            largeList.emplace_back();
            byColor.emplace_back();
            vector<int> &cur = pix.back();
            cur.push_back(start);
            stk.clear();
            stk.push_back(start);
            while (!stk.empty()) {
                int q = stk.back();
                stk.pop_back();
                int nb[4];
                nb[0] = q - 1; nb[1] = q + 1; nb[2] = q - W; nb[3] = q + W;
                for (int k = 0; k < 4; ++k) {
                    int y = nb[k];
                    if (comp_id[y] == -1 && init[y] == c) {
                        comp_id[y] = id;
                        cur.push_back(y);
                        stk.push_back(y);
                    }
                }
            }
        }
    }
    K = (int)col.size();
    // 所有填充格子指向哨兵组件 K（颜色 -1，永不参与任何颜色）
    for (int p = 0; p < P; ++p)
        if (comp_id[p] == -1) comp_id[p] = K;
    par.push_back(K);
    col.push_back(-1);
    isLarge.push_back(0);
    pix.emplace_back();
    largeList.emplace_back();
    byColor.emplace_back();
    vis.assign(K + 1, 0);
    vector<int>().swap(init);

    for (int id = 0; id < K; ++id)
        if (pix[id].size() > (size_t)B) declareLarge(id);

    int Q = readInt();
    vector<int> victims;
    for (int qi = 0; qi < Q; ++qi) {
        int r = readInt(), s = readInt(), c = readInt();
        int id = comp_id[r * W + s];
        if (col[id] == c) continue;  // 不变色，且不变量保证没有同色邻居
        col[id] = c;
        neighborsByColor(id, c, victims);
        for (size_t i = 0; i < victims.size(); ++i) {
            int rv = findRoot(victims[i]);
            if (rv == id) continue;
            if (col[rv] != c) continue;
            id = mergeComp(id, rv);
        }
        // 新块（颜色 c）通知所有相邻大块
        collectLarge(id, tmpVec);
        largeList[id].swap(tmpVec);
        vector<int> &ls = largeList[id];
        for (size_t i = 0; i < ls.size(); ++i)
            byColor[ls[i]][c].push_back(id);
    }

    for (int r = 1; r <= R; ++r) {
        int base = r * W;
        for (int s = 1; s <= S; ++s) {
            putInt(col[comp_id[base + s]]);
            putCh(s == S ? '\n' : ' ');
        }
    }
    flushOut();
    return 0;
}
