// UOJ #697 【候选队互测2022】广为人知题
// 交付：部分分实现（子任务 1 稳过；子任务 3 机制正确、点数规模可控；子任务 2/4 在点数超限时主动 abort）
// 模型：answer(ql,qr) = sum over distinct strings T of w(T) * #{occurrences (s,e=s+|T|-1) : s>=ql, e<=qr}
//       即隐含点的二维支配计数；点 = (每个极大 SA 区间) x (每个出现位置)。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static const long long POINT_LIMIT = 25000000LL;  // 点数上限（12B/点时 ~300MB）

struct FastIn {
    static const int SZ = 1 << 20;
    char buf[SZ]; int pos = 0, len = 0;
    inline int gc() {
        if (pos == len) { len = (int)fread(buf, 1, SZ, stdin); pos = 0; if (len <= 0) return -1; }
        return (unsigned char)buf[pos++];
    }
    bool readInt(int &x) {
        int c = gc();
        while (c != -1 && (c < '0' || c > '9')) c = gc();
        if (c == -1) return false;
        x = 0;
        while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
        return true;
    }
};

static vector<int> buildSA(const string &s) {
    int n = (int)s.size();
    if (n == 0) return {};
    vector<int> sa(n), x(n), y(n), c(max(256, n));
    for (int i = 0; i < n; i++) c[(unsigned char)s[i]]++;
    for (int i = 1; i < 256; i++) c[i] += c[i - 1];
    for (int i = n - 1; i >= 0; i--) sa[--c[(unsigned char)s[i]]] = i;
    x[sa[0]] = 0;
    int cnt = 1;
    for (int i = 1; i < n; i++) { if (s[sa[i]] != s[sa[i - 1]]) cnt++; x[sa[i]] = cnt - 1; }
    for (int k = 1; k < n && cnt < n; k <<= 1) {
        int p = 0;
        for (int i = n - k; i < n; i++) y[p++] = i;
        for (int i = 0; i < n; i++) if (sa[i] >= k) y[p++] = sa[i] - k;
        fill(c.begin(), c.begin() + cnt, 0);
        for (int i = 0; i < n; i++) c[x[i]]++;
        for (int i = 1; i < cnt; i++) c[i] += c[i - 1];
        for (int i = n - 1; i >= 0; i--) sa[--c[x[y[i]]]] = y[i];
        y[sa[0]] = 0;
        int cnt2 = 1;
        for (int i = 1; i < n; i++) {
            int a = sa[i - 1], b = sa[i];
            bool same = (x[a] == x[b]) &&
                        ((a + k < n ? x[a + k] : -1) == (b + k < n ? x[b + k] : -1));
            if (!same) cnt2++;
            y[b] = cnt2 - 1;
        }
        x.swap(y);
        cnt = cnt2;
    }
    return sa;
}

int main() {
    FastIn in;
    int n, m, q;
    if (!in.readInt(n)) return 0;
    if (!in.readInt(m)) return 0;
    if (!in.readInt(q)) return 0;
    if (n < 1 || n > 400000 || m < 1 || m > 1000000 || q < 1 || q > 100000) abort();
    string S;
    {
        S.reserve(n);
        int c = in.gc();
        while (c != -1 && (c < 'a' || c > 'z')) c = in.gc();
        for (int i = 0; i < n; i++) {
            if (c < 'a' || c > 'z') abort();
            S.push_back((char)c);
            c = in.gc();
        }
    }
    vector<int> tl(m), tr(m);
    for (int i = 0; i < m; i++) {
        if (!in.readInt(tl[i]) || !in.readInt(tr[i])) abort();
        if (tl[i] < 1 || tr[i] > n || tl[i] > tr[i]) abort();
    }

    vector<int> sa = buildSA(S);
    vector<int> rk(n);
    for (int i = 0; i < n; i++) rk[sa[i]] = i;
    // lcp[i] = LCP(sa[i-1], sa[i]) , i=1..n-1
    vector<int> lcp(n, 0);
    {
        int h = 0;
        for (int i = 0; i < n; i++) {
            int r = rk[i];
            if (r == 0) { h = 0; continue; }
            int j = sa[r - 1];
            while (i + h < n && j + h < n && S[i + h] == S[j + h]) h++;
            lcp[r] = h;
            if (h) h--;
        }
    }
    // 离线 DSU：按长度 L 从大到小，边 lcp[i] >= L 连边，连通分量 = L 下的极大 SA 区间
    vector<int> dsuPar(n), dsuMn(n), dsuMx(n);
    for (int i = 0; i < n; i++) { dsuPar[i] = i; dsuMn[i] = i; dsuMx[i] = i; }
    function<int(int)> dsuFind = [&](int x) {
        while (dsuPar[x] != x) { dsuPar[x] = dsuPar[dsuPar[x]]; x = dsuPar[x]; }
        return x;
    };
    auto dsuUnion = [&](int a, int b) {
        a = dsuFind(a); b = dsuFind(b);
        if (a == b) return;
        dsuPar[b] = a;
        if (dsuMn[b] < dsuMn[a]) dsuMn[a] = dsuMn[b];
        if (dsuMx[b] > dsuMx[a]) dsuMx[a] = dsuMx[b];
    };
    // 按 lcp 值做计数排序（升序），倒序消费
    vector<int> eCnt(n + 2, 0), eOff(n + 2, 0);
    for (int i = 1; i < n; i++) eCnt[lcp[i]]++;
    for (int v = 1; v <= n + 1; v++) eOff[v] = eOff[v - 1] + eCnt[v - 1];
    vector<int> eList(n - 1 > 0 ? n - 1 : 0);
    {
        vector<int> cur(eOff.begin(), eOff.end());
        for (int i = 1; i < n; i++) eList[cur[lcp[i]]++] = i;  // 边 i 的 lcp 值 = lcp[i]
    }
    // 模式串按长度 L 分桶
    vector<int> pCnt(n + 2, 0), pOff(n + 2, 0);
    for (int i = 0; i < m; i++) pCnt[tr[i] - tl[i] + 1]++;
    for (int v = 1; v <= n + 1; v++) pOff[v] = pOff[v - 1] + pCnt[v - 1];
    vector<int> pList(m);
    {
        vector<int> cur(pOff.begin(), pOff.end());
        for (int i = 0; i < m; i++) pList[cur[tr[i] - tl[i] + 1]++] = i;
    }
    // 每个模式串 -> (L, lo)；同 (L,lo) 即同一字符串（同长度下极大 SA 区间互不相交）
    vector<array<int, 3>> grp(m);  // {L, lo, hi}
    for (int L = n; L >= 1; L--) {
        for (int k = eOff[L]; k < eOff[L + 1]; k++) {
            int i = eList[k];
            dsuUnion(i - 1, i);
        }
        for (int k = pOff[L]; k < pOff[L + 1]; k++) {
            int idx = pList[k];
            int p = rk[tl[idx] - 1];
            int r = dsuFind(p);
            grp[idx] = {L, dsuMn[r], dsuMx[r]};
        }
    }
    for (int i = 0; i < m; i++) if (grp[i][0] != tr[i] - tl[i] + 1) abort();  // 每个模式串都必须被分桶
    sort(grp.begin(), grp.end(), [](const array<int,3> &a, const array<int,3> &b) {
        if (a[0] != b[0]) return a[0] < b[0];
        return a[1] < b[1];
    });
    struct Group { int L, lo, hi; ll w; };
    vector<Group> gs;
    gs.reserve(m);
    for (int i = 0; i < m; ) {
        int j = i;
        ll w = 0;
        while (j < m && grp[j][0] == grp[i][0] && grp[j][1] == grp[i][1]) {
            if (grp[j][2] != grp[i][2]) abort();  // 同一 (L,lo) 的极大区间必须一致
            w++; j++;
        }
        gs.push_back({grp[i][0], grp[i][1], grp[i][2], w});
        i = j;
    }
    // 点数预估（按串归并后，点数 = 区间长度之和，权重不进点数）
    long long totalPts = 0;
    for (auto &g : gs) {
        totalPts += (long long)(g.hi - g.lo + 1);
        if (totalPts > POINT_LIMIT) {
            fprintf(stderr, "POINT_LIMIT exceeded: %lld > %lld\n", totalPts, POINT_LIMIT);
            abort();
        }
    }
    // 按 e 计数排序展开点
    vector<int> cnt(n + 2, 0);
    for (auto &g : gs) {
        int L = g.L;
        for (int k = g.lo; k <= g.hi; k++) {
            int s = sa[k] + 1;
            cnt[s + L - 1] ++;  // e = s+L-1
        }
    }
    vector<int> off(n + 2, 0);
    for (int e = 1; e <= n + 1; e++) off[e] = off[e - 1] + cnt[e - 1];
    int P = off[n + 1];
    vector<int> ps(P), pw(P);
    {
        vector<int> cur(off.begin(), off.end());
        for (auto &g : gs) {
            int L = g.L;
            for (int k = g.lo; k <= g.hi; k++) {
                int s = sa[k] + 1, e = s + L - 1;
                int idx = cur[e]++;
                ps[idx] = s;
                pw[idx] = (int)g.w;
            }
        }
    }
    (void)P;
    // 查询：按 qr 桶排序
    vector<int> ql(q), qr(q);
    for (int i = 0; i < q; i++) {
        if (!in.readInt(ql[i]) || !in.readInt(qr[i])) abort();
        if (ql[i] < 1 || qr[i] > n || ql[i] > qr[i]) abort();
    }
    vector<int> qcnt(n + 2, 0);
    for (int i = 0; i < q; i++) qcnt[qr[i]]++;
    vector<int> qoff(n + 2, 0);
    for (int e = 1; e <= n; e++) qoff[e] = qoff[e - 1] + qcnt[e - 1];
    vector<int> order(q);
    {
        vector<int> cur2(off.begin(), off.end());
        for (int i = 0; i < q; i++) order[qoff[qr[i]]++] = i;
    }
    // Fenwick over start positions
    vector<ll> bit(n + 1, 0);
    auto bitAdd = [&](int i, ll v) { for (; i <= n; i += i & -i) bit[i] += v; };
    auto bitSum = [&](int i) -> ll { ll r = 0; for (; i > 0; i -= i & -i) r += bit[i]; return r; };
    vector<ll> ans(q, 0);
    ll tot = 0;
    int ptr = 0, qptr = 0;
    for (int e = 1; e <= n; e++) {
        while (ptr < P && 0) ptr++;  // no-op placeholder
        for (int idx = (e == 1 ? 0 : off[e]); idx < off[e + 1]; idx++) {
            bitAdd(ps[idx], pw[idx]);
            tot += pw[idx];
        }
        for (int qi = qptr; qi < q && qr[order[qi]] == e; qi++) {
            int i = order[qi];
            ans[i] = tot - bitSum(ql[i] - 1);
            qptr = qi + 1;
        }
    }
    {
        string out;
        out.reserve((size_t)q * 14);
        char tb[24];
        for (int i = 0; i < q; i++) {
            int len = snprintf(tb, sizeof(tb), "%lld\n", ans[i]);
            out.append(tb, len);
        }
        fwrite(out.data(), 1, out.size(), stdout);
    }
    return 0;
}
