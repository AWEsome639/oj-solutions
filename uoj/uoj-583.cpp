// UOJ #583 【NOIP2020】微信步数
// 模型：对每个起点 x，一天内第 t 步后仍在场内的条件为 各维 1 <= x_i + p_i(t) <= w_i。
// 记 R_i(t)=max_{s<=t}p_i(s)-min_{s<=t}p_i(s)，则 t 步后仍在场内的起点数
//   N(t) = prod_i max(0, w_i - R_i(t))，答案 = sum_{t>=0} N(t)（每个起点贡献其走出前的步数）。
// p_i 以 n 为周期差一个 D_i：p_i(qn+r)=q*D_i+p_i(r)。
// 于是对 q>=1 有 N(qn+r)=prod_i max(0, C_i - (q-1)*E_i - e_i(r))，
//   C_i=w_i-(M_i-m_i)，E_i=|D_i|，
//   e_i(r)= (D_i>0 ? max(0,D_i+P_i(r)-M_i) : max(0,m_i-D_i-Q_i(r)))，D_i=0 时 e_i=0。
// 对每个 r，q 的有效范围是 [1,Q_r]，把乘积展开成关于 x=q-1 的 k 次多项式，用幂和求和。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll MOD = 1000000007LL;

// ---------- fast input ----------
static const int BUFSZ = 1 << 20;
static char ibuf[BUFSZ];
static int ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) { ilen = (int)fread(ibuf, 1, BUFSZ, stdin); ipos = 0; if (ilen <= 0) return -1; }
    return ibuf[ipos++];
}
static inline int readInt() {
    int c = gc();
    while (c != '-' && (c < '0' || c > '9')) c = gc();
    int sgn = 1;
    if (c == '-') { sgn = -1; c = gc(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x * sgn;
}

static const int MAXK = 10;
int n, k;
ll w[MAXK];
int cc[500005], dd[500005];
ll D[MAXK], Mx[MAXK], Mn[MAXK];   // 整周期位移、整周期前缀最大/最小（含 t=n）
ll C[MAXK], E[MAXK];
ll curMx[MAXK], curMn[MAXK];
ll A[MAXK];

ll modpow(ll b, ll e) {
    ll r = 1 % MOD; b %= MOD; if (b < 0) b += MOD;
    while (e) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; }
    return r;
}

// 预计算 x^j 与 sum_{x=0}^{i} x^j（小 i），k<=10
ll pw[13][12];
ll Y[12][13];
ll fact_[16], invfact_[16];
void initTables() {
    for (int x = 0; x <= 12; x++) {
        pw[x][0] = 1;
        for (int j = 1; j <= 11; j++) pw[x][j] = pw[x][j - 1] * x % MOD;
    }
    for (int j = 0; j <= 11; j++) {
        ll s = 0;
        for (int i = 0; i <= 12; i++) { s = (s + pw[i][j]) % MOD; Y[j][i] = s; }
    }
    fact_[0] = 1;
    for (int i = 1; i <= 15; i++) fact_[i] = fact_[i - 1] * i % MOD;
    invfact_[15] = modpow(fact_[15], MOD - 2);
    for (int i = 14; i >= 0; i--) invfact_[i] = invfact_[i + 1] * (i + 1) % MOD;
}

// sum_{x=0}^{Q} x^j, Q>=0
ll powerSum(int j, ll Q) {
    int m = j + 1; // 节点 0..m
    if (Q <= m) return Y[j][(int)Q];
    ll pre[14], suf[14];
    pre[0] = 1;
    for (int i = 0; i <= m; i++) { ll t = (Q - i) % MOD; if (t < 0) t += MOD; pre[i + 1] = pre[i] * t % MOD; }
    suf[m + 1] = 1;
    for (int i = m; i >= 0; i--) { ll t = (Q - i) % MOD; if (t < 0) t += MOD; suf[i] = suf[i + 1] * t % MOD; }
    ll res = 0;
    for (int i = 0; i <= m; i++) {
        ll num = pre[i] * suf[i + 1] % MOD;
        ll den = invfact_[i] * invfact_[m - i] % MOD;
        ll term = num * den % MOD * Y[j][i] % MOD;
        if ((m - i) & 1) term = (MOD - term) % MOD;
        res += term; if (res >= MOD) res -= MOD;
    }
    return res;
}

ll Fv; // 当前 r 的 q-sum 值

void recompute() {
    bool ok = true;
    ll Q = LLONG_MAX;
    for (int i = 0; i < k; i++) {
        if (A[i] < 1) { ok = false; break; }
        if (E[i] > 0) { ll q = (A[i] - 1) / E[i]; if (q < Q) Q = q; }
    }
    if (!ok || Q == LLONG_MAX) { Fv = 0; return; } // Q==LLONG_MAX 只会在全零位移且未判 -1 时出现
    ll c[12] = {0};
    c[0] = 1; int deg = 0;
    for (int i = 0; i < k; i++) {
        if (E[i] == 0) {
            ll ai = A[i] % MOD;
            for (int t = deg; t >= 0; t--) c[t] = c[t] * ai % MOD;
        } else {
            ll ai = A[i] % MOD, ei = E[i] % MOD;
            ll nc[12] = {0};
            for (int t = 0; t <= deg; t++) {
                nc[t] = (nc[t] + c[t] * ai) % MOD;
                nc[t + 1] = (nc[t + 1] - c[t] * ei) % MOD;
            }
            deg++;
            for (int t = 0; t <= deg; t++) { c[t] = nc[t]; if (c[t] < 0) c[t] += MOD; }
        }
    }
    ll F = 0;
    for (int j = 0; j <= deg; j++) {
        if (c[j]) F = (F + c[j] * powerSum(j, Q)) % MOD;
    }
    Fv = F;
}

int main() {
    n = readInt(); k = readInt();
    if (n < 1 || n > 500000 || k < 1 || k > 10) abort();
    for (int i = 0; i < k; i++) w[i] = readInt();
    for (int i = 0; i < k; i++) if (w[i] < 1) abort();
    for (int t = 1; t <= n; t++) {
        cc[t] = readInt() - 1; dd[t] = readInt();
        if (cc[t] < 0 || cc[t] >= k || (dd[t] != 1 && dd[t] != -1)) abort();
    }
    initTables();

    // 第一遍：整周期位移与前缀极值（含 t=n）
    {
        ll p[MAXK] = {0};
        for (int i = 0; i < k; i++) { Mx[i] = 0; Mn[i] = 0; }
        for (int t = 1; t <= n; t++) {
            int i = cc[t];
            p[i] += dd[t];
            if (p[i] > Mx[i]) Mx[i] = p[i];
            if (p[i] < Mn[i]) Mn[i] = p[i];
        }
        for (int i = 0; i < k; i++) {
            D[i] = p[i];
            E[i] = llabs(D[i]);
            C[i] = w[i] - (Mx[i] - Mn[i]);
        }
    }

    // -1：存在永远走不出去的起点 <=> 每维位移为 0 且每维都有永不越界的起点
    bool allZero = true, allAlive = true;
    for (int i = 0; i < k; i++) {
        if (D[i] != 0) allZero = false;
        if (C[i] < 1) allAlive = false;
    }
    if (allZero && allAlive) { printf("-1\n"); return 0; }

    // 第二遍：r=0..n-1 逐时刻累计
    ll ans = 0;
    {
        ll p[MAXK] = {0};
        for (int i = 0; i < k; i++) { curMx[i] = 0; curMn[i] = 0; A[i] = C[i]; }
        recompute();
        for (int r = 0; r < n; r++) {
            // 第一段：t=r 时仍在场内的起点数
            ll fac = 1;
            for (int i = 0; i < k; i++) {
                ll cnt = w[i] - (curMx[i] - curMn[i]);
                if (cnt <= 0) { fac = 0; break; }
                fac = fac * (cnt % MOD) % MOD;
            }
            ans += fac; if (ans >= MOD) ans -= MOD;
            // 第二段：t=qn+r, q>=1，每个 r 的贡献相同，直接加
            ans += Fv; if (ans >= MOD) ans -= MOD;

            if (r == n - 1) break;
            int t = r + 1;               // 应用第 t 步（1-indexed）
            int i = cc[t];
            p[i] += dd[t];
            bool mxCh = false, mnCh = false;
            if (p[i] > curMx[i]) { curMx[i] = p[i]; mxCh = true; }
            if (p[i] < curMn[i]) { curMn[i] = p[i]; mnCh = true; }
            // A[i] 只在 e_i 变化时变化；D_i>0 看前缀最大，D_i<0 看前缀最小
            ll ne = 0, olde = C[i] - A[i];
            if (D[i] > 0 && mxCh) ne = max(0LL, D[i] + curMx[i] - Mx[i]);
            else if (D[i] < 0 && mnCh) ne = max(0LL, Mn[i] - D[i] - curMn[i]);
            else ne = olde;
            if (ne != olde) { A[i] = C[i] - ne; recompute(); }
        }
    }
    printf("%lld\n", ans % MOD);
    return 0;
}
