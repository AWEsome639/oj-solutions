// UOJ #670 【UNR #5】获奖名单  --- 构造题
// 模型：把名字串成回文 <=> 从两端向中间配对。
//   * 长度 2 的名字{a,b} 可任意定向，长度 1 的名字{a} 是单字符。
//   * 两个相同的 2 元名字 (a,b)+(b,a) 本身就是一个自镜像块。
//   * 两个相同的 1 元名字 (a)+(a) 同样是自镜像块。
//   * 剩余"单例"（每种 2 元名字至多 1 个、每个字符至多 1 个 1 元名字）
//     构成图 H：顶点=符号，2 元名字=边，1 元名字=连到虚拟点 Z 的边。
//     若 H 全偶度 -> 从 Z 出发的 Euler 回路；若有 2 奇点(必为 Z 与某符号)
//     -> 从 Z 出发的 Euler 路。把 Euler 游走按"回到 Z"切成链，链内每 2 条边
//     当成一步：第 1 条是后名，第 2 条是前名。链首链尾的 stride 保证每一步
//     前名/后名在各自区间内镜像相等。
//   * 链长为奇数(只在最后一条链)时，最后那条边是 1 元名字，它正好落在回文
//     正中间（偶长回文的中间单字符）。
//   * Euler 路终点不在 Z 时，链长必为偶，终点字符就是回文正中心（居中字符
//     落在最后一个 2 元名字内）。
// 输出：第一行 前名(顺序) + [中心名字] + 后名(倒序)；第二行对应 01。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>
#include <unordered_map>

using namespace std;

static const int MAXN = 1000005;

int n, m;
int tlen[MAXN];
int ta[MAXN], tb[MAXN];   // len==2 时的两个符号
int ori[MAXN];            // 0: 与输入同向, 1: 反向

static vector<int> frontIds, backIds;
static int centerId = -1;
static int loopCenter = -1;   // 孤立自环：偶长回文的正中心块，最后追加

/* ---------- 带 Z 的图（单例部分） ---------- */
struct Edge {
    int u, v;      // v 可能是 Z
    int tokenId;   // 对应名字编号
    int isStub;    // 1 => u-Z 的 1 元名字
    int used;
};

static vector<int> adjV[MAXN];      // 顶点 -> 边下标  (全局, 避免爆栈)
static vector<Edge> edges;
static int Z;

static long long packKey(int a, int b) {      // a<b 保证唯一（单例里每种至多 1 条）
    if (a > b) { int t = a; a = b; b = t; }
    return (long long)a * 1000006LL + b;
}

static void addEdge(int u, int v, int tok, int stub) {
    Edge e;
    e.u = u; e.v = v; e.tokenId = tok; e.isStub = stub; e.used = 0;
    int id = (int)edges.size();
    edges.push_back(e);
    adjV[u].push_back(id);
    adjV[v].push_back(id);
}

int main() {
    // ---------- 读入 ----------
    if (scanf("%d %d", &n, &m) != 2) {
        fprintf(stderr, "bad input\n");
        abort();
    }
    if (n < 1 || n > 500000 || m < 1 || m > 500000) {   // 题面硬上限
        fprintf(stderr, "n/m out of range\n");
        abort();
    }
    long long L = 0;
    for (int i = 1; i <= n; i++) {
        int l;
        if (scanf("%d", &l) != 1) abort();
        if (l != 1 && l != 2) { fprintf(stderr, "bad len\n"); abort(); }
        tlen[i] = l;
        L += l;
        if (l == 1) {
            if (scanf("%d", &ta[i]) != 1) abort();
            tb[i] = 0;
        } else {
            if (scanf("%d %d", &ta[i], &tb[i]) != 2) abort();
        }
        if (ta[i] < 1 || ta[i] > m) { fprintf(stderr, "sym out of range\n"); abort(); }
        if (l == 2 && (tb[i] < 1 || tb[i] > m)) { fprintf(stderr, "sym out of range\n"); abort(); }
        ori[i] = 0;
    }
    if (L > 1000000) { fprintf(stderr, "L too large\n"); abort(); }

    /* ---------- 1. 2 元名字按类型分组，两两成对 ---------- */
    vector<pair<long long, int> > dk;    // key, tokenId（仅 len==2）
    dk.reserve(n);
    for (int i = 1; i <= n; i++)
        if (tlen[i] == 2) dk.push_back(make_pair(packKey(ta[i], tb[i]), i));
    sort(dk.begin(), dk.end());

    vector<int> singleDom;               // 每组剩下的那一个（类型数 <= n）
    for (size_t s = 0; s < dk.size(); ) {
        size_t e = s;
        while (e < dk.size() && dk[e].first == dk[s].first) e++;
        size_t cnt = e - s;
        for (size_t k = 0; k + 1 < cnt; k += 2) {
            int id1 = dk[s + k].second, id2 = dk[s + k + 1].second;
            int a = ta[id1], b = tb[id1];              // 前名按 (a,b)
            ori[id1] = (ta[id1] == a && tb[id1] == b) ? 0 : 1;
            // 后名要求放置串为 (b,a)
            ori[id2] = (ta[id2] == b && tb[id2] == a) ? 0 : 1;
            frontIds.push_back(id1);
            backIds.push_back(id2);
        }
        if (cnt & 1) singleDom.push_back(dk[e - 1].second);
        s = e;
    }

    /* ---------- 2. 1 元名字按字符分组，两两成对 ---------- */
    static vector<int> monoByChar[MAXN]; // 字符 -> tokenIds
    for (int i = 1; i <= n; i++)
        if (tlen[i] == 1) monoByChar[ta[i]].push_back(i);
    vector<int> singleMono;              // 每字符剩下那一个
    for (int c = 1; c <= m; c++) {
        size_t cnt = monoByChar[c].size();
        for (size_t k = 0; k + 1 < cnt; k += 2) {
            int id1 = monoByChar[c][k], id2 = monoByChar[c][k + 1];
            ori[id1] = ori[id2] = 0;
            frontIds.push_back(id1);
            backIds.push_back(id2);
        }
        if (cnt & 1) singleMono.push_back(monoByChar[c][cnt - 1]);
    }

    /* ---------- 2.5 孤立自环 -> 偶长回文的正中心块 ---------- */
    // 自环 {a,a} 的两个字符互为镜像，可以整块放在回文正中（占 2 个字符，
    // 不需要另一个名字配它）。若它在本字符上再无别的单例边/1 元名字，
    // 就只能这样放。下面把所有单例顶点度数统计一下再判定。
    {
        static int degSing[MAXN];
        for (size_t i = 0; i < singleDom.size(); i++) {
            int id = singleDom[i];
            degSing[ta[id]]++; degSing[tb[id]]++;
        }
        for (size_t i = 0; i < singleMono.size(); i++) degSing[ta[singleMono[i]]]++;
        vector<int> keepDom;
        for (size_t i = 0; i < singleDom.size(); i++) {
            int id = singleDom[i];
            if (ta[id] == tb[id] && degSing[ta[id]] == 2 && centerId < 0) {
                // 该字符只有这一条自环（度=2），且没有 1 元名字
                bool hasMono = false;
                for (size_t k = 0; k < singleMono.size(); k++)
                    if (ta[singleMono[k]] == ta[id]) { hasMono = true; break; }
                if (!hasMono) {
                    ori[id] = 0;
                    centerId = id;          // 居中块
                    degSing[ta[id]] -= 2;
                    continue;
                }
            }
            keepDom.push_back(id);
        }
        singleDom.swap(keepDom);
        if (centerId >= 0) { loopCenter = centerId; centerId = -1; }
    }

    /* ---------- 3. 单例建图 + Euler ---------- */
    Z = m + 1;
    vector<int> touched;                 // 出现过的顶点，便于清空/找起点
    for (size_t i = 0; i < singleDom.size(); i++) {
        int id = singleDom[i];
        addEdge(ta[id], tb[id], id, 0);
        touched.push_back(ta[id]);
        touched.push_back(tb[id]);
    }
    for (size_t i = 0; i < singleMono.size(); i++) {
        int id = singleMono[i];
        addEdge(ta[id], Z, id, 1);
        touched.push_back(ta[id]);
        touched.push_back(Z);
    }
    sort(touched.begin(), touched.end());
    touched.erase(unique(touched.begin(), touched.end()), touched.end());

    if (!edges.empty()) {
        // 找奇点
        int oddA = -1, oddB = -1, oddCnt = 0;
        for (size_t i = 0; i < touched.size(); i++) {
            int v = touched[i];
            if ((int)adjV[v].size() & 1) {
                oddCnt++;
                if (oddA < 0) oddA = v; else oddB = v;
            }
        }
        int start;
        bool pathMode = false;           // 终点不在 Z（居中字符落在 2 元名字内）
        if (oddCnt == 0) {
            start = Z;
            // 若 Z 无边（纯 2 元单例且全偶度），这种输入不可能有解；
            // 但为了不崩，从任意有边顶点起走。
            if ((int)adjV[Z].size() == 0) {
                for (size_t i = 0; i < touched.size(); i++)
                    if (!adjV[touched[i]].empty()) { start = touched[i]; break; }
            }
        } else if (oddCnt == 2) {
            start = Z;
            if (oddA != Z && oddB != Z) { fprintf(stderr, "odd points miss Z\n"); abort(); }
            pathMode = true;
        } else {
            fprintf(stderr, "odd count = %d\n", oddCnt);
            abort();
        }

        // 迭代 Hierholzer：拿到顶点序列（反向弹栈后翻转）
        vector<int> ptrv(m + 2, 0);
        vector<int> stk;
        vector<int> verts;
        stk.push_back(start);
        while (!stk.empty()) {
            int v = stk.back();
            int &p = ptrv[v];
            int chosen = -1;
            while (p < (int)adjV[v].size()) {
                int eid = adjV[v][p];
                if (!edges[eid].used) { chosen = eid; break; }
                p++;
            }
            if (chosen < 0) {
                verts.push_back(v);
                stk.pop_back();
            } else {
                edges[chosen].used = 1;
                int to = (edges[chosen].u == v) ? edges[chosen].v : edges[chosen].u;
                stk.push_back(to);
            }
        }
        reverse(verts.begin(), verts.end());

        // 顶点序列 -> 边序列（单例里每种无序对至多一条边，直接查表）
        unordered_map<long long, int> byPair;
        byPair.reserve(edges.size() * 2 + 16);
        for (size_t i = 0; i < edges.size(); i++) {
            long long k = packKey(edges[i].u, edges[i].v);
            byPair[k] = (int)i;
        }
        int E = (int)verts.size() - 1;
        vector<int> eid(E + 1);          // eid[i] = x[i-1] -- x[i]
        for (int i = 1; i <= E; i++) {
            long long k = packKey(verts[i - 1], verts[i]);
            unordered_map<long long, int>::iterator it = byPair.find(k);
            if (it == byPair.end()) { fprintf(stderr, "edge lookup fail\n"); abort(); }
            eid[i] = it->second;
            byPair.erase(it);            // 每条边只用一次
        }

        // 切链规则：一条链内部允许出现 Z 访问，但必须落在"局部奇数位"
        // （那是从 pending 状态出发的一步：后名是 1 元名字 u、前名是 1 元名字 v，
        //   u != v 时合法，它把 pending 从 u 换成 v）。链自身必须偶数条边
        // （偶长链 = 若干步 = 前名/后名各若干），所以链边界只能落在
        // "全局下标为偶数的 Z 访问" 处。最后一条链允许奇数条边：
        // 此时最后那条边必是 1 元名字，正好落在回文正中间。
        vector<pair<int, int> > chains;  // (起始边下标, 边数)
        int l = 1;
        for (int i = 1; i < E; i++) {
            if (verts[i] == Z && (i % 2 == 0)) {
                chains.push_back(make_pair(l, i - l + 1));
                l = i + 1;
            }
        }
        if (l <= E) chains.push_back(make_pair(l, E - l + 1));

        // 逐链展开成 前名/后名
        for (size_t ci = 0; ci < chains.size(); ci++) {
            int cl = chains[ci].first;              // 起边下标
            int clen = chains[ci].second;           // 边数
            int blocks = clen / 2;
            for (int t = 0; t < blocks; t++) {
                int iBack = cl + 2 * t;            // 后名的边下标
                int iFront = iBack + 1;            // 前名的边下标
                Edge &eb = edges[eid[iBack]];
                Edge &ef = edges[eid[iFront]];
                // 三个顶点：prev = 上一步遗留 pending 处, u = 共享顶点, nxt
                int prev = verts[iBack - 1];
                int u = verts[iBack];
                int nxt = verts[iFront];
                // 后名：逆读串必须是 (prev, u)；1 元名字取非 Z 端点
                if (eb.isStub) {
                    int sy = (eb.u == Z) ? eb.v : eb.u;
                    // 链首 prev==Z（状态 0 起步），1 元后名匹配的是 u；
                    // 之后 prev 是符号，即 pending，1 元后名必须等于它，且 u 必须是 Z
                    int need = (prev == Z) ? u : prev;
                    if (sy != need) { fprintf(stderr, "stub back mismatch\n"); abort(); }
                    if (prev != Z && u != Z) { fprintf(stderr, "stub back not to Z\n"); abort(); }
                    ori[eb.tokenId] = 0;
                    backIds.push_back(eb.tokenId);
                } else {
                    int wantA = u, wantB = prev;   // 放置串 (u, prev)
                    if (!((ta[eb.tokenId] == wantA && tb[eb.tokenId] == wantB) ||
                          (ta[eb.tokenId] == wantB && tb[eb.tokenId] == wantA))) {
                        fprintf(stderr, "back dom mismatch\n"); abort();
                    }
                    ori[eb.tokenId] = (ta[eb.tokenId] == wantA && tb[eb.tokenId] == wantB) ? 0 : 1;
                    backIds.push_back(eb.tokenId);
                }
                // 前名：顺读串必须是 (u, nxt)；1 元名字取非 Z 端点
                if (ef.isStub) {
                    int sy = (ef.u == Z) ? ef.v : ef.u;
                    // u==Z 时：这一步是"两个字符不同的 1 元名字"的合法中间步
                    int need = (u == Z) ? nxt : u;
                    if (sy != need) { fprintf(stderr, "stub front mismatch\n"); abort(); }
                    if (u != Z && nxt != Z) { fprintf(stderr, "stub front not from Z\n"); abort(); }
                    ori[ef.tokenId] = 0;
                    frontIds.push_back(ef.tokenId);
                } else {
                    int wantA = u, wantB = nxt;    // 放置串 (u, nxt)
                    if (!((ta[ef.tokenId] == wantA && tb[ef.tokenId] == wantB) ||
                          (ta[ef.tokenId] == wantB && tb[ef.tokenId] == wantA))) {
                        fprintf(stderr, "front dom mismatch\n"); abort();
                    }
                    ori[ef.tokenId] = (ta[ef.tokenId] == wantA && tb[ef.tokenId] == wantB) ? 0 : 1;
                    frontIds.push_back(ef.tokenId);
                }
            }
            if (clen & 1) {
                // 链尾单边：必为 1 元名字，落在回文正中
                int eTail = cl + clen - 1;
                Edge &et = edges[eid[eTail]];
                if (et.isStub) {
                    if (centerId >= 0) { fprintf(stderr, "two centers\n"); abort(); }
                    centerId = et.tokenId;
                    ori[et.tokenId] = 0;
                    // 居中名字放在后名序列末尾（最靠中间）
                    backIds.push_back(centerId);
                    centerId = -1;   // 已经放进 backIds，避免再加
                } else if (pathMode) {
                    // Euler 路停在符号 v* 上：这条多出来的 2 元名字当"后名"收进来，
                    // 它的远端点 v* 就是回文正中心。
                    int prev = verts[eTail - 1];
                    int u = verts[eTail];
                    int wantA = u, wantB = prev;
                    if (!((ta[et.tokenId] == wantA && tb[et.tokenId] == wantB) ||
                          (ta[et.tokenId] == wantB && tb[et.tokenId] == wantA))) {
                        fprintf(stderr, "odd tail dom mismatch\n"); abort();
                    }
                    ori[et.tokenId] = (ta[et.tokenId] == wantA && tb[et.tokenId] == wantB) ? 0 : 1;
                    backIds.push_back(et.tokenId);
                } else {
                    fprintf(stderr, "odd chain not ending at Z\n"); abort();
                }
            }
        }
    }

    if (loopCenter >= 0) backIds.push_back(loopCenter);   // 正中块放在最靠中间

    /* ---------- 4. 输出 ---------- */
    // 校验：数量必须恰好 n
    if ((int)frontIds.size() + (int)backIds.size() != n) {
        fprintf(stderr, "count mismatch: %d + %d != %d\n",
                (int)frontIds.size(), (int)backIds.size(), n);
        abort();
    }
    for (int i = 0; i < (int)frontIds.size(); i++) {
        if (i) putchar(' ');
        printf("%d", frontIds[i]);
    }
    for (int i = (int)backIds.size() - 1; i >= 0; i--) {
        putchar(' ');
        printf("%d", backIds[i]);
    }
    putchar('\n');
    for (int i = 0; i < (int)frontIds.size(); i++) {
        if (i) putchar(' ');
        printf("%d", ori[frontIds[i]]);
    }
    for (int i = (int)backIds.size() - 1; i >= 0; i--) {
        putchar(' ');
        printf("%d", ori[backIds[i]]);
    }
    putchar('\n');
    return 0;
}
