// UOJ #442 【集训队作业2018】观众小P
// 石头剪刀布淘汰赛：求字典序最小的合法初始序列的 hash 与 [l,r] 段。
//
// 模型（已由两套独立暴力穷举核实，见 uoj-442.md）：
//   设 T(k,t) 为 2^k 个选手、根胜者偏好为 t 时的字典序最小合法串。
//   T(0,t) = "RSP"[t]；T(k,t) = 把 T(k-1,t) 与 T(k-1,t+1) 按字典序小者在前拼接
//   （t 击败 t+1，模 3）。
//   合法计数三元组在每个规模下唯一（每个 t 一个），由
//     a=(2^n+A_n)/3, b=(2^n-A_{n+1})/3, c=2^n-a-b，A 以 6 为周期：k%6 -> {1:+1,2:-1,3:-2,4:-1,5:+1,0:+2}
//   给出 T(n,0),T(n,1),T(n,2) 的计数；输入三元组必须是这三者的循环旋转。
//   三串 T(k,0),T(k,1),T(k,2) 的全序只由 k 决定（6 周期），故整串与计数无关。
#include <bits/stdc++.h>
using namespace std;
typedef unsigned int u32;
typedef unsigned long long u64;
static const u32 MOD = 998244353u;

// ---------- 大整数：base 2^32，小端 ----------
struct Big {
    vector<u32> a;
    void trim() { while (!a.empty() && a.back() == 0) a.pop_back(); }
    bool zero() const { return a.empty(); }
};

static Big parseDec(const string &s) {   // 十进制 -> base 2^32
    Big r;
    size_t i = 0;
    while (i < s.size() && s[i] == '0') ++i;   // 跳过前导零
    // 每 9 位一组做 value = value*10^len + chunk
    for (; i < s.size(); ) {
        size_t len = min<size_t>(9, s.size() - i);
        u64 mul = 1, chunk = 0;
        for (size_t j = 0; j < len; ++j) { mul *= 10; chunk = chunk * 10 + (u64)(s[i + j] - '0'); }
        u64 carry = chunk;
        for (size_t k = 0; k < r.a.size(); ++k) {
            u64 t = (u64)r.a[k] * mul + carry;
            r.a[k] = (u32)(t & 0xFFFFFFFFull);
            carry = t >> 32;
        }
        while (carry) { r.a.push_back((u32)(carry & 0xFFFFFFFFull)); carry >>= 32; }
        i += len;
    }
    r.trim();
    return r;
}

static int cmpBig(const Big &x, const Big &y) {   // -1 / 0 / 1
    if (x.a.size() != y.a.size()) return x.a.size() < y.a.size() ? -1 : 1;
    for (size_t i = x.a.size(); i-- > 0;)
        if (x.a[i] != y.a[i]) return x.a[i] < y.a[i] ? -1 : 1;
    return 0;
}

// 2^n + s（s ∈ [-2,2]，n>=1，故 2^n > |s|）
static Big pow2plus(int n, int s) {
    Big r;
    r.a.assign((size_t)(n / 32) + 1, 0);
    r.a[(size_t)(n / 32)] |= (u32)1u << (n % 32);
    if (s > 0) {
        u64 carry = (u64)s;
        for (size_t i = 0; i < r.a.size() && carry; ++i) {
            u64 t = (u64)r.a[i] + carry;
            r.a[i] = (u32)(t & 0xFFFFFFFFull);
            carry = t >> 32;
        }
        if (carry) r.a.push_back((u32)carry);
    } else if (s < 0) {
        u64 borrow = (u64)(-s);
        for (size_t i = 0; i < r.a.size() && borrow; ++i) {
            u64 t = (u64)r.a[i] - borrow;
            r.a[i] = (u32)(t & 0xFFFFFFFFull);
            borrow = (t >> 63) ? 1 : 0;   // 借位：结果为负 -> 高位补 1
        }
    }
    r.trim();
    return r;
}

static Big divSmall(const Big &x, u32 d) {   // 正整数除以 3，返回商
    Big r;
    r.a.assign(x.a.size(), 0);
    u64 rem = 0;
    for (size_t i = x.a.size(); i-- > 0;) {
        u64 cur = (rem << 32) | (u64)x.a[i];
        r.a[i] = (u32)(cur / d);
        rem = cur % d;
    }
    r.trim();
    return r;
}

static Big subBig(const Big &x, const Big &y) {   // x>=y
    Big r;
    r.a.assign(x.a.size(), 0);
    u64 borrow = 0;
    for (size_t i = 0; i < x.a.size(); ++i) {
        u64 xi = (u64)x.a[i];
        u64 yi = (i < y.a.size() ? (u64)y.a[i] : 0ull) + borrow;
        if (xi >= yi) { r.a[i] = (u32)(xi - yi); borrow = 0; }
        else { r.a[i] = (u32)(xi + ((u64)1 << 32) - yi); borrow = 1; }
    }
    r.trim();
    return r;
}

// 6 周期秩：CYC[k%6][t] = T(k,t) 在 {T(k,0),T(k,1),T(k,2)} 中的名次（0 最小）
static const int CYC[6][3] = {{1, 2, 0}, {2, 1, 0}, {2, 0, 1},
                              {1, 0, 2}, {0, 1, 2}, {0, 2, 1}};
// A[k%6]
static const int ATAB[6] = {2, 1, -1, -2, -1, 1};   // index = k%6

// 输出缓冲
static char *obuf;
static size_t olen, ocap;
static inline void oreserve(size_t n) {
    if (ocap < n) { ocap = n; obuf = (char *)realloc(obuf, ocap); }
}
static inline void opush(char c) { if (olen + 1 >= ocap) oreserve(ocap * 2 + 64); obuf[olen++] = c; }
static inline void ostr(const char *s) { while (*s) opush(*s++); }

int main() {
    // 读入（只读 stdin）
    string sn, sop;
    if (!(cin >> sn)) return 0;
    if (!(cin >> sop)) return 0;
    int n = atoi(sn.c_str());
    int op = atoi(sop.c_str());
    string sR, sS, sP;
    cin >> sR >> sS >> sP;
    string sl, sr;
    size_t emitedCount = 0;
    bool hasRange = (op != 1);
    if (hasRange) { cin >> sl >> sr; }

    Big R = parseDec(sR), S = parseDec(sS), P = parseDec(sP);

    // 三个合法三元组（旋转）
    Big pa = pow2plus(n, ATAB[n % 6]);
    Big a = divSmall(pa, 3);
    Big pb = pow2plus(n, -ATAB[(n + 1) % 6]);
    Big b = divSmall(pb, 3);
    Big c = subBig(subBig(pow2plus(n, 0), a), b);

    int t0 = -1;
    // t=0: (a,b,c) ; t=1: (c,a,b) ; t=2: (b,c,a)
    const Big *T[3][3] = {{&a, &b, &c}, {&c, &a, &b}, {&b, &c, &a}};
    for (int t = 0; t < 3 && t0 < 0; ++t) {
        if (cmpBig(R, *T[t][0]) == 0 && cmpBig(S, *T[t][1]) == 0 && cmpBig(P, *T[t][2]) == 0)
            t0 = t;
    }
    if (t0 < 0) {
        oreserve(16);
        ostr("-1\n");
        fwrite(obuf, 1, olen, stdout);
        return 0;
    }

    oreserve(700000);

    // ---- hash = sum S_i * 233^i ----
    long long h[2][3];
    h[0][0] = 'R'; h[0][1] = 'S'; h[0][2] = 'P';
    long long pw = 233;
    for (int k = 1; k <= n; ++k) {
        const int *rr = CYC[(k - 1) % 6];
        int cur = k & 1, prv = (k - 1) & 1;
        for (int t = 0; t < 3; ++t) {
            int u = t, v = (t + 1) % 3;
            int f, s;
            if (rr[u] < rr[v]) { f = u; s = v; } else { f = v; s = u; }
            h[cur][t] = (h[prv][f] + pw * h[prv][s]) % MOD;
        }
        pw = pw * pw % MOD;
    }
    if (op != 2) {
        char tmp[32];
        int len = 0;
        long long x = h[n & 1][t0];
        if (x == 0) tmp[len++] = '0';
        while (x > 0) { tmp[len++] = (char)('0' + x % 10); x /= 10; }
        while (len > 0) opush(tmp[--len]);
        opush('\n');
    }

    if (hasRange) {
        // l,r 补足到 n 位
        if ((int)sl.size() < n) sl = string((size_t)(n - (int)sl.size()), '0') + sl;
        if ((int)sr.size() < n) sr = string((size_t)(n - (int)sr.size()), '0') + sr;
        vector<char> lz((size_t)n + 1, 1), ro((size_t)n + 1, 1);
        for (int d = n - 1; d >= 0; --d) {
            lz[d] = (lz[d + 1] && sl[d] == '0');
            ro[d] = (ro[d + 1] && sr[d] == '1');
        }
        size_t rangeStart = olen;
        struct Frame { int k, t; signed char cL, cR; };
        vector<Frame> stk;
        stk.reserve((size_t)2 * n + 16);
        stk.push_back(Frame{n, t0, 0, 0});
        vector<pair<int, int> > ex;   // 展开用栈
        ex.reserve(64);
        while (!stk.empty()) {
            Frame f = stk.back(); stk.pop_back();
            int d = n - f.k;
            if (f.cL < 0 || f.cR > 0) continue;                 // 完全在 [l,r] 左/右
            bool leftOK = (f.cL > 0) || (f.cL == 0 && lz[d]);    // node_start >= l
            bool rightOK = (f.cR < 0) || (f.cR == 0 && ro[d]);   // node_end <= r
            if (leftOK && rightOK) {                             // 整块在区间内 -> 整体展开
                ex.clear();
                ex.push_back(make_pair(f.k, f.t));
                while (!ex.empty()) {
                    pair<int, int> e = ex.back(); ex.pop_back();
                    if (e.first == 0) { opush("RSP"[e.second]); continue; }
                    const int *rr = CYC[(e.first - 1) % 6];
                    int u = e.second, v = (e.second + 1) % 3;
                    int fi, se;
                    if (rr[u] < rr[v]) { fi = u; se = v; } else { fi = v; se = u; }
                    ex.push_back(make_pair(e.first - 1, se));
                    ex.push_back(make_pair(e.first - 1, fi));
                }
            } else {
                // 部分相交：拆子（k==0 的叶子不可能部分相交；真出现说明模型/实现有 bug，直接 abort）
                if (f.k <= 0) abort();
                const int *rr = CYC[(f.k - 1) % 6];
                int u = f.t, v = (f.t + 1) % 3;
                int fi, se;
                if (rr[u] < rr[v]) { fi = u; se = v; } else { fi = v; se = u; }
                int lb = (sl[d] == '0') ? 0 : 1, rb = (sr[d] == '0') ? 0 : 1;
                // 右子（bit=1）
                signed char cL1 = f.cL ? f.cL : (signed char)(1 < lb ? -1 : (1 > lb ? 1 : 0));
                signed char cR1 = f.cR ? f.cR : (signed char)(1 < rb ? -1 : (1 > rb ? 1 : 0));
                stk.push_back(Frame{f.k - 1, se, cL1, cR1});
                // 左子（bit=0）
                signed char cL0 = f.cL ? f.cL : (signed char)(0 < lb ? -1 : (0 > lb ? 1 : 0));
                signed char cR0 = f.cR ? f.cR : (signed char)(0 < rb ? -1 : (0 > rb ? 1 : 0));
                stk.push_back(Frame{f.k - 1, fi, cL0, cR0});
            }
        }
        opush('\n');
        emitedCount = olen - rangeStart - 1;
    }
    // ---- 自检：输出段长必须等于 r-l+1 ----
    if (hasRange) {
        Big lb, rb;
        for (int i = 0; i < n; ++i) {           // 二进制串 -> Big（串是 MSB 在前）
            int pos = n - 1 - i;
            if (sl[i] == '1') { if ((int)lb.a.size() <= pos / 32) lb.a.resize((size_t)pos / 32 + 1, 0); lb.a[(size_t)pos / 32] |= (u32)1u << (pos % 32); }
            if (sr[i] == '1') { if ((int)rb.a.size() <= pos / 32) rb.a.resize((size_t)pos / 32 + 1, 0); rb.a[(size_t)pos / 32] |= (u32)1u << (pos % 32); }
        }
        lb.trim(); rb.trim();
        if (cmpBig(lb, rb) > 0) abort();         // l <= r 是题面约定
        Big d = subBig(rb, lb);
        unsigned long long Lv = 0;
        bool fits = d.a.size() <= 2;
        if (fits) { Lv = d.a.empty() ? 0 : (unsigned long long)d.a[0]; if (d.a.size() > 1) Lv |= (unsigned long long)d.a[1] << 32; }
        size_t emitted = emitedCount;
        if (fits && Lv + 1 != emitted) abort();  // 段长必须精确
    }
    fwrite(obuf, 1, olen, stdout);
    return 0;
}
