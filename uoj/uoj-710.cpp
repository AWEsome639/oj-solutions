// UOJ #710 【北大集训2021】魔塔 OL  --- 朴素版（O(存活怪物) 每询问）
// 关键结论（自推）：对任务集，每个怪物 (a=耗血, b=回血)，
//   按 (a<=b ? 组0 : 组1) 分组；组0 按 a 升序；组1 按 b 降序，得到的顺序使“出征最低血量”最小。
//   设 d=a-b，pref_k = sum_{j<=k} d_j，则答案 = max(0, max_i (pref_{i-1} + a_i))。
#include <bits/stdc++.h>
using namespace std;

struct Mon { int x, y, z; long long a, b; };

// ---------- 子任务3 快路：所有怪物 b==0 且 z==1 时，答案退化为 Σa (x<=g, y<=l) ----------
// 推导：b=0 ⇒ d=a>=0，组0 只有 a=0（req=pref=0，且 pref 恒为 0），组1 按 b 降序并列，
// req 在最后一只达到最大 = Σa。⇒ 答案 = 过滤后 a 之和（加法可交换，故与顺序无关）。
static const int NX = 10000;
static vector<vector<int>> ys;          // Fenwick 每个 x 节点的压缩 y
static vector<vector<long long>> bitv;  // 对应内层 BIT
static inline int yidx(int i, int y) { return (int)(lower_bound(ys[i].begin(), ys[i].end(), y) - ys[i].begin()) + 1; }
static inline void yadd(int i, int y, long long v) {
    int p = yidx(i, y), n = (int)ys[i].size();
    for (; p <= n; p += p & -p) bitv[i][p] += v;
}
static inline long long ysum(int i, int y) {   // y' <= y 的和
    int p = (int)(upper_bound(ys[i].begin(), ys[i].end(), y) - ys[i].begin());
    long long r = 0;
    for (; p > 0; p -= p & -p) r += bitv[i][p];
    return r;
}
static inline void upd(int x, int y, long long v) {
    for (int i = x; i <= NX; i += i & -i) yadd(i, y, v);
}
static inline long long qry(int g, int l) {
    long long r = 0;
    for (int i = g; i > 0; i -= i & -i) r += ysum(i, l);
    return r;
}


static char *ibuf;
static size_t ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) { ilen = fread(ibuf, 1, 1 << 20, stdin); ipos = 0; if (!ilen) return -1; }
    return (unsigned char)ibuf[ipos++];
}
static inline bool readInt(long long &v) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return false;
    bool neg = (c == '-');
    if (neg) c = gc();
    long long r = 0;
    while (c >= '0' && c <= '9') { r = r * 10 + (c - '0'); c = gc(); }
    v = neg ? -r : r;
    return true;
}

int main() {
    ibuf = (char *)malloc(1 << 20);
    long long q;
    if (!readInt(q)) return 0;
    vector<Mon> mon(1);        // 1-indexed
    vector<char> alive(1, 0);
    // ---- 事件全读入（子任务3 需要先知道全体怪物）----
    struct Ev { char op; long long p[5]; };
    vector<Ev> ev; ev.reserve((size_t)q);
    {
        int ch;
        while ((ch = gc()) != -1) {
            if (ch != '+' && ch != '-' && ch != '?') continue;
            Ev e{}; e.op = (char)ch;
            if (ch == '+') {
                for (int k = 0; k < 5; k++) readInt(e.p[k]);
                mon.push_back(Mon{(int)e.p[0], (int)e.p[1], (int)e.p[2], e.p[3], e.p[4]});
                alive.push_back(1);
            } else if (ch == '-') { readInt(e.p[0]); }
            else { readInt(e.p[0]); readInt(e.p[1]); readInt(e.p[2]); }
            ev.push_back(e);
        }
    }
    // 退化检测
    bool fast = true;
    for (size_t i = 1; i < mon.size(); i++)
        if (mon[i].b != 0 || mon[i].z != 1) { fast = false; break; }
    if (fast) {
        ys.assign(NX + 1, {}); 
        for (size_t i = 1; i < mon.size(); i++)
            for (int j = mon[i].x; j <= NX; j += j & -j) ys[j].push_back(mon[i].y);
        bitv.assign(NX + 1, {});
        for (int i = 1; i <= NX; i++) { sort(ys[i].begin(), ys[i].end()); ys[i].erase(unique(ys[i].begin(), ys[i].end()), ys[i].end()); bitv[i].assign(ys[i].size() + 1, 0); }
        string out; out.reserve(1 << 20);
        for (const Ev &e : ev) {
            if (e.op == '+') {
                int k = (int)mon.size(); (void)k;
                upd((int)e.p[0], (int)e.p[1], e.p[3]);
            } else if (e.op == '-') {
                // 找到编号 e.p[0] 的怪物（mon 已按编号 1-indexed）
                int id = (int)e.p[0];
                upd(mon[id].x, mon[id].y, -mon[id].a);
            } else {
                long long g = e.p[0], l = e.p[1];
                char buf[24]; int len = snprintf(buf, sizeof buf, "%lld\n", qry((int)min<long long>(g, NX), (int)min<long long>(l, NX)));
                out.append(buf, len);
            }
        }
        fwrite(out.data(), 1, out.size(), stdout);
        return 0;
    }
    auto keycmp = [&](int i, int j) {
        const Mon &A = mon[i], &B = mon[j];
        bool ga = (A.a <= A.b), gb = (B.a <= B.b);
        if (ga != gb) return ga;
        if (ga) { if (A.a != B.a) return A.a < B.a; }
        else    { if (A.b != B.b) return A.b > B.b; }
        return i < j;
    };
    set<int, decltype(keycmp)> ord(keycmp);
    string out;
    out.reserve(1 << 20);
    int addCnt = 0;                  // 已出现的 '+' 个数 = 当前怪物编号
    for (size_t ei = 0; ei < ev.size(); ei++) {
        const Ev &e = ev[ei];
        int ch = e.op;
        long long c = e.p[0];
        if (ch == '+') {
            addCnt++;
            ord.insert(addCnt);
        } else if (ch == '-') {
            alive[(size_t)c] = 0;
        } else {
            long long g = e.p[0], l = e.p[1], d = e.p[2];
            long long pref = 0, ans = 0;
            for (int idx : ord) {
                if (!alive[idx]) continue;
                const Mon &m = mon[idx];
                if (m.x > g || m.y > l || m.z > d) continue;
                long long need = pref + m.a;
                if (need > ans) ans = need;
                pref += m.a - m.b;
            }
            char buf[24];
            int len = snprintf(buf, sizeof buf, "%lld\n", ans);
            out.append(buf, len);
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
