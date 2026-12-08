// LOJ 523 「LibreOJ β Round #3」绯色 IOI（悬念）
// 模型：每个妹子 i 是图上一条边（b_i=0 时只有一个端点 => 强制边；否则两个端点
//       j = a_i ± b_i (mod n)）。要求每条边选一个端点、每个右点至多被一条边选中，且左侧满匹配。
// 图的每个连通块满足 e<=v：树(e=v-1) 或单环(e=v)。
//   * 树：枚举"未被使用的根" r，值 = sum w(边, 远离 r 的端点) = C + 根路径上 (w_p-w_c) 之和
//         => 欧拉序子树区间加 + 整块 max（每个分量一棵对齐的线段树，根节点即分量 max，O(1) 查询）
//   * 单环：挂环的树全部强制朝外，环恰有两种定向 => 维护 sa/sb 取 max
// 强制边（b=0 与剥离得到的）直接计入 base。一次修改只影响上述某一类量，O(log n)/O(1)。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static char *ibuf, *ip, *iendp;
static char obuf[1 << 22], *op = obuf;
static inline void oflush() { if (op != obuf) { fwrite(obuf, 1, op - obuf, stdout); op = obuf; } }
static inline ll readInt() {
    while (ip < iendp && (*ip < '0' || *ip > '9') && *ip != '-') ++ip;
    int sgn = 1;
    if (ip < iendp && *ip == '-') { sgn = -1; ++ip; }
    ll x = 0;
    while (ip < iendp && *ip >= '0' && *ip <= '9') { x = x * 10 + (*ip - '0'); ++ip; }
    return x * sgn;
}
static inline void wInt(ll x) {
    if (op - obuf > (1 << 22) - 64) oflush();
    if (x < 0) { *op++ = '-'; x = -x; }
    char t[24]; int k = 0;
    do { t[k++] = char('0' + x % 10); x /= 10; } while (x);
    while (k) *op++ = t[--k];
    *op++ = '\n';
}

// ---------------- 每个树分量一棵对齐懒标记线段树（平铺在同一数组里） ----------------
static vector<ll> sd;
static vector<int> slz;
static const ll SEG_NEG = -1152921504606846976LL;
static vector<int> cbase, cp, clg;
static inline void segApply(int base, int p, int k, int f) {
    sd[base + k] += f;
    if (k < p) slz[base + k] += f;
}
static inline void segPush(int base, int p, int k) {
    int f = slz[base + k];
    if (f) { segApply(base, p, 2 * k, f); segApply(base, p, 2 * k + 1, f); slz[base + k] = 0; }
}
// [l, r] 0-indexed，分量内
static void segAdd(int ci, int l, int r, int f) {
    if (l > r) return;
    const int base = cbase[ci], p = cp[ci], lg = clg[ci];
    int L = p + l, R = p + r + 1;
    for (int i = lg; i >= 1; i--) {
        if (((L >> i) << i) != L) segPush(base, p, L >> i);
        if (((R >> i) << i) != R) segPush(base, p, (R - 1) >> i);
    }
    int L0 = L, R0 = R;
    while (L < R) {
        if (L & 1) segApply(base, p, L++, f);
        if (R & 1) segApply(base, p, --R, f);
        L >>= 1; R >>= 1;
    }
    for (int i = 1; i <= lg; i++) {
        if (((L0 >> i) << i) != L0) { int k = L0 >> i; sd[base + k] = max(sd[base + 2 * k], sd[base + 2 * k + 1]); }
        if (((R0 >> i) << i) != R0) { int k = (R0 - 1) >> i; sd[base + k] = max(sd[base + 2 * k], sd[base + 2 * k + 1]); }
    }
}

// 边类型
enum { ET_UNRES = 0, ET_FORCED = 1, ET_TREE = 2, ET_CYCLE = 3, ET_HANG = 4 };
// 关系动作
enum { ACT_NONE = 0, ACT_BASE = 1, ACT_TREE_OTHER = 2, ACT_TREE_SUB = 3, ACT_CYC_A = 4, ACT_CYC_B = 5 };

int main() {
    ibuf = (char *)malloc(1 << 26);
    iendp = ibuf + fread(ibuf, 1, 1 << 26, stdin);
    ip = ibuf;
    int m = (int)readInt(), n = (int)readInt();
    ll T = readInt();
    vector<int> a(m), b(m);
    for (int i = 0; i < m; i++) a[i] = (int)readInt();
    for (int i = 0; i < m; i++) b[i] = (int)readInt();
    ll R = 0;
    for (int i = 0; i < m; i++) R += (b[i] == 0 ? 1 : 2);
    vector<int> wt(R + 2, 0);
    for (ll i = 1; i <= R; i++) wt[i] = (int)readInt();

    vector<int> relKind(R + 2, ACT_NONE), relE(R + 2, -1);
    vector<int> eu(m, -1), ev(m, -1), ridU(m, 0), ridV(m, 0);
    vector<int> fEp(m, -1), fRid(m, 0);
    vector<int> edgeType(m, ET_UNRES), edgeAssign(m, -1), edgeRid(m, 0);
    ll cnt = 0, base = 0;
    for (int i = 0; i < m; i++) {
        if (b[i] == 0) {
            fEp[i] = a[i]; fRid[i] = (int)(++cnt);
            relE[cnt] = i;
            continue;
        }
        int u = (int)(((ll)a[i] + b[i]) % n);
        int v = (int)(((ll)a[i] - b[i] % n + n * 2LL) % n);
        eu[i] = u; ev[i] = v;
        if (u < v) { ridU[i] = (int)(cnt + 1); ridV[i] = (int)(cnt + 2); }
        else       { ridV[i] = (int)(cnt + 1); ridU[i] = (int)(cnt + 2); }
        relE[cnt + 1] = i; relE[cnt + 2] = i;
        cnt += 2;
    }

    // 2-端点边邻接表 CSR
    int m2 = 0;
    for (int i = 0; i < m; i++) if (b[i] != 0) m2++;
    vector<int> vhead(n + 1, 0), vnxt(2 * (size_t)m2 + 2), vedge(2 * (size_t)m2 + 2);
    int ecn = 1;
    for (int i = 0; i < m; i++) {
        if (b[i] == 0) continue;
        int u = eu[i], v = ev[i];
        vedge[ecn] = i; vnxt[ecn] = vhead[u]; vhead[u] = ecn++;
        vedge[ecn] = i; vnxt[ecn] = vhead[v]; vhead[v] = ecn++;
    }
    auto other = [&](int i, int x) { return eu[i] == x ? ev[i] : eu[i]; };
    auto ridOf = [&](int i, int x) { return eu[i] == x ? ridU[i] : ridV[i]; };

    // [1] 强制边（b=0）
    vector<char> used(n, 0), resolved(m, 0);
    for (int i = 0; i < m; i++) {
        if (b[i] != 0) continue;
        used[fEp[i]] = 1;
        base += wt[fRid[i]];
        relKind[fRid[i]] = ACT_BASE;
    }
    // [2] 剥离
    vector<int> qq;
    qq.reserve(n);
    for (int v = 0; v < n; v++) if (used[v]) qq.push_back(v);
    while (!qq.empty()) {
        int x = qq.back(); qq.pop_back();
        for (int e = vhead[x]; e; e = vnxt[e]) {
            int i = vedge[e];
            if (resolved[i]) continue;
            int y = other(i, x);
            resolved[i] = 1;
            if (used[y]) continue;
            used[y] = 1;
            edgeType[i] = ET_FORCED;
            edgeAssign[i] = y;
            int rid = ridOf(i, y);
            edgeRid[i] = rid;
            relKind[rid] = ACT_BASE;
            base += wt[rid];
            qq.push_back(y);
        }
    }

    // [3] 未决边分连通块
    vector<char> visV(n, 0), removed(n, 0);
    vector<int> parentV(n, -2), parentEdgeV(n, -1), tinV(n, 0), toutV(n, 0), iterE(n, 0);
    vector<ll> diff;
    struct TreeComp { int lo, hi; ll C; int curMax; };
    struct CycComp { int sa, sb, curMax; };
    vector<TreeComp> tcomps;
    vector<CycComp> ccomps;
    vector<int> treeComp(m, -1), cycComp(m, -1), treeChild(m, -1);

    vector<int> verts;
    int posCnt = 0;
    vector<int> rawVal;   // 每位置 value - C

    for (int v0 = 0; v0 < n; v0++) {
        if (used[v0] || visV[v0]) continue;
        bool has = false;
        for (int e = vhead[v0]; e; e = vnxt[e]) if (!resolved[vedge[e]]) { has = true; break; }
        if (!has) continue;
        verts.clear();
        verts.push_back(v0); visV[v0] = 1;
        size_t qi = 0;
        while (qi < verts.size()) {
            int x = verts[qi++];
            for (int e = vhead[x]; e; e = vnxt[e]) {
                int i = vedge[e];
                if (resolved[i]) continue;
                int y = other(i, x);
                if (!visV[y]) { visV[y] = 1; verts.push_back(y); }
            }
        }
        ll ecnt = 0;
        for (int x : verts)
            for (int e = vhead[x]; e; e = vnxt[e]) if (!resolved[vedge[e]]) ecnt++;
        ecnt /= 2;
        ll vcnt = (ll)verts.size();
        if (ecnt == vcnt - 1) {
            // ---- 树 ----
            int root = verts[0];
            int ci = (int)tcomps.size();
            tcomps.push_back({0, 0, 0, 0});
            int lo = posCnt + 1;
            parentV[root] = -1;
            tinV[root] = ++posCnt;
            iterE[root] = vhead[root];
            ll C = 0;
            vector<int> stk;
            stk.push_back(root);
            while (!stk.empty()) {
                int v = stk.back();
                int e = iterE[v];
                bool adv = false;
                while (e) {
                    int i = vedge[e];
                    int y = other(i, v);
                    int ne = vnxt[e];
                    if (!resolved[i] && parentV[y] == -2) {
                        parentV[y] = v;
                        parentEdgeV[y] = i;
                        tinV[y] = ++posCnt;
                        edgeType[i] = ET_TREE;
                        treeComp[i] = ci;
                        treeChild[i] = y;
                        relKind[ridOf(i, y)] = ACT_TREE_OTHER;
                        relKind[ridOf(i, v)] = ACT_TREE_SUB;
                        C += wt[ridOf(i, y)];
                        iterE[v] = ne;
                        iterE[y] = vhead[y];
                        stk.push_back(y);
                        adv = true;
                        break;
                    }
                    e = ne;
                    iterE[v] = e;
                }
                if (!adv) { toutV[v] = posCnt; stk.pop_back(); }
            }
            tcomps[ci].lo = lo; tcomps[ci].hi = posCnt; tcomps[ci].C = C;
            if ((int)diff.size() <= posCnt + 2) diff.resize(posCnt + 4, 0);
            for (int y : verts) {
                if (y == root) continue;
                int p = parentV[y];
                int pe = parentEdgeV[y];
                ll d = (ll)wt[ridOf(pe, p)] - wt[ridOf(pe, y)];
                diff[tinV[y]] += d;
                diff[toutV[y] + 1] -= d;
            }
        } else {
            // ---- 单环 ----
            int ci = (int)ccomps.size();
            ccomps.push_back({0, 0, 0});
            for (int x : verts) {
                int dg = 0;
                for (int e = vhead[x]; e; e = vnxt[e]) if (!resolved[vedge[e]]) dg++;
                iterE[x] = dg;
            }
            vector<int> q2;
            for (int x : verts) if (iterE[x] == 1) q2.push_back(x);
            while (!q2.empty()) {
                int u = q2.back(); q2.pop_back();
                if (removed[u] || iterE[u] != 1) continue;
                int fe = -1, nb = -1;
                for (int e = vhead[u]; e; e = vnxt[e]) {
                    int i = vedge[e];
                    if (resolved[i]) continue;
                    int o = other(i, u);
                    if (removed[o]) continue;
                    fe = i; nb = o; break;
                }
                if (fe < 0) { removed[u] = 1; continue; }
                resolved[fe] = 1;
                edgeType[fe] = ET_HANG;
                edgeAssign[fe] = u;
                edgeRid[fe] = ridOf(fe, u);
                relKind[edgeRid[fe]] = ACT_BASE;
                base += wt[edgeRid[fe]];
                removed[u] = 1;
                iterE[nb]--;
                if (iterE[nb] == 1) q2.push_back(nb);
            }
            int start = -1;
            for (int x : verts) if (!removed[x]) { start = x; break; }
            if (start < 0) continue;
            vector<int> cv, ce;
            int cur = start, prevEdge = -1;
            while (true) {
                cv.push_back(cur);
                int nexte = -1, nextv = -1;
                for (int e = vhead[cur]; e; e = vnxt[e]) {
                    int i = vedge[e];
                    if (resolved[i]) continue;
                    int o = other(i, cur);
                    if (removed[o]) continue;
                    if (i == prevEdge) continue;
                    nexte = i; nextv = o; break;
                }
                if (nexte < 0) break;
                ce.push_back(nexte);
                prevEdge = nexte;
                cur = nextv;
                if (cur == start) break;
            }
            int k = (int)ce.size();
            int sa = 0, sb = 0;
            for (int t = 0; t < k; t++) {
                int i = ce[t];
                int c1 = cv[t], c2 = cv[(t + 1) % k];
                resolved[i] = 1;
                edgeType[i] = ET_CYCLE;
                cycComp[i] = ci;
                int rA = ridOf(i, c1), rB = ridOf(i, c2);
                relKind[rA] = ACT_CYC_A;
                relKind[rB] = ACT_CYC_B;
                sa += wt[rA];
                sb += wt[rB];
            }
            ccomps[ci].sa = sa; ccomps[ci].sb = sb;
            ccomps[ci].curMax = max(sa, sb);
        }
    }

    // 每个树分量建一棵对齐线段树
    int tcn = (int)tcomps.size();
    if (tcn > 0) {
        cbase.assign(tcn, 0); cp.assign(tcn, 1); clg.assign(tcn, 0);
        long long tot = 0;
        for (int ci = 0; ci < tcn; ci++) {
            int s = tcomps[ci].hi - tcomps[ci].lo + 1;
            int p = 1, lg = 0;
            while (p < s) { p <<= 1; lg++; }
            cp[ci] = p; clg[ci] = lg;
            cbase[ci] = (int)tot;
            tot += 2LL * p;
        }
        sd.assign(tot, SEG_NEG);
        slz.assign(tot, 0);
        // 前缀（value - C）
        vector<int> pre(posCnt + 2, 0);
        ll run = 0;
        for (int p = 1; p <= posCnt; p++) { run += diff[p]; pre[p] = (int)run; }
        for (int ci = 0; ci < tcn; ci++) {
            int base0 = cbase[ci], p = cp[ci];
            int s = tcomps[ci].hi - tcomps[ci].lo + 1;
            for (int i = 0; i < s; i++) sd[base0 + p + i] = pre[tcomps[ci].lo + i];
            for (int k = p - 1; k >= 1; k--) sd[base0 + k] = max(sd[base0 + 2 * k], sd[base0 + 2 * k + 1]);
            tcomps[ci].curMax = (int)(tcomps[ci].C + sd[base0 + 1]);   // sd 存 value-C
        }
    }

    ll total = base;
    for (auto &tc : tcomps) total += tc.curMax;
    for (auto &cc : ccomps) total += cc.curMax;

    wInt(total);
    int qn = (int)readInt();
    ll lastans = total;
    for (int t = 0; t < qn; t++) {
        ll xp = readInt(), vp = readInt();
        int x = (int)(xp - lastans * T);
        int vq = (int)(vp - lastans * T);
        int delta = vq - wt[x];
        wt[x] = vq;
        switch (relKind[x]) {
            case ACT_NONE: break;
            case ACT_BASE: base += delta; total += delta; break;
            case ACT_TREE_OTHER: {
                int i = relE[x];
                int c = treeChild[i], ci = treeComp[i];
                int s = tcomps[ci].hi - tcomps[ci].lo + 1;
                int p = cp[ci], base0 = cbase[ci];
                total -= tcomps[ci].curMax;
                // 子树外 += delta  <=> 整块 += delta 再对子树 -= delta
                segApply(base0, p, 1, delta);
                segAdd(ci, tinV[c] - tcomps[ci].lo, toutV[c] - tcomps[ci].lo, -delta);
                tcomps[ci].curMax = (int)(tcomps[ci].C + sd[base0 + 1]);
                total += tcomps[ci].curMax;
                (void)s;
                break;
            }
            case ACT_TREE_SUB: {
                int i = relE[x];
                int c = treeChild[i], ci = treeComp[i];
                total -= tcomps[ci].curMax;
                segAdd(ci, tinV[c] - tcomps[ci].lo, toutV[c] - tcomps[ci].lo, delta);
                tcomps[ci].curMax = (int)(tcomps[ci].C + sd[cbase[ci] + 1]);
                total += tcomps[ci].curMax;
                break;
            }
            case ACT_CYC_A: {
                int i = relE[x];
                int ci = cycComp[i];
                total -= ccomps[ci].curMax;
                ccomps[ci].sa += delta;
                ccomps[ci].curMax = max(ccomps[ci].sa, ccomps[ci].sb);
                total += ccomps[ci].curMax;
                break;
            }
            case ACT_CYC_B: {
                int i = relE[x];
                int ci = cycComp[i];
                total -= ccomps[ci].curMax;
                ccomps[ci].sb += delta;
                ccomps[ci].curMax = max(ccomps[ci].sa, ccomps[ci].sb);
                total += ccomps[ci].curMax;
                break;
            }
        }
        lastans = total;
        wInt(total);
    }
    oflush();
    return 0;
}
