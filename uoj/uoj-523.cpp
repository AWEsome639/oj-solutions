// UOJ #523 【美团杯2020】半前缀计数
// 标准 IO（附件只有样例 in/out，无 xxx.h + grader.cpp），必须有 main。
//
// 记 n=|s|，suffix p 指 s[p..n]。
// 半前缀集合 = 并集 over i in [0,n-1] of A_i，A_i = { s[1..i] + t : t 为 s[i+1..n] 的子串 } ∪ {s[1..i]}。
// 推得  answer = n + 1 + F - H，其中对「所有不同非空子串 u」求和：
//   设 M(u) = u 在 s 中出现的最靠右的起始位置（maxStart），
//   F = Σ_u M(u)，        H = Σ_u cnt(s[M(u)], M(u))，cnt(ch,k)=ch 在 s[1..k] 中的出现次数。
// SAM 上按状态聚合 O(1) 出：
//   状态 v 掌管长度 L∈(len[link],len[v]] 的子串，它们 maxEnd 相同，M = maxEnd[v]-L+1，
//   F 项 = Σ_L (maxEnd-L+1)（等差），H 项 = Σ_L D[maxEnd-L+1] = PS[maxEnd-lo+1]-PS[maxEnd-hi]，
//   其中 D[p]=cnt(s[p],p)，PS 为 D 的前缀和。
#include <cstdio>
#include <cstring>
#include <algorithm>

typedef long long ll;

static const int MAXN = 1000005;
static const int MAXS = 2000005;

static int nxt[MAXS][26];          // 转移（BSS 零初始化=无转移；0 号状态为根，转移不指向根）
static int slen[MAXS], slink[MAXS], maxEnd_[MAXS];
static char s[MAXN];
static int D_[MAXN];
static ll PS_[MAXN];
static int cntLen[MAXN], ord_[MAXS];

int main() {
    int n = (int)fread(s, 1, MAXN - 2, stdin);
    while (n > 0 && (unsigned char)s[n - 1] <= 32) --n;   // 去掉文末空白/回车
    if (n <= 0) return 0;

    // ---------- 后缀自动机 ----------
    int size = 1, last = 0;          // 0 号为根
    slen[0] = 0; slink[0] = -1; maxEnd_[0] = 0;
    for (int i = 0; i < n; ++i) {
        int c = s[i] - 'a';
        int cur = size++;
        slen[cur] = i + 1;
        maxEnd_[cur] = i + 1;
        slink[cur] = 0;
        int p = last;
        while (p != -1 && nxt[p][c] == 0) { nxt[p][c] = cur; p = slink[p]; }
        if (p == -1) {
            slink[cur] = 0;
        } else {
            int q = nxt[p][c];
            if (slen[p] + 1 == slen[q]) {
                slink[cur] = q;
            } else {
                int clone = size++;
                slen[clone] = slen[p] + 1;
                slink[clone] = slink[q];
                maxEnd_[clone] = 0;
                memcpy(nxt[clone], nxt[q], sizeof(int) * 26);
                while (p != -1 && nxt[p][c] == q) { nxt[p][c] = clone; p = slink[p]; }
                slink[q] = clone;
                slink[cur] = clone;
            }
        }
        last = cur;
    }

    // ---------- 按 len 计数排序，沿后缀链接上传 maxEnd ----------
    memset(cntLen, 0, sizeof(int) * (n + 1));
    for (int v = 0; v < size; ++v) ++cntLen[slen[v]];
    for (int i = 1; i <= n; ++i) cntLen[i] += cntLen[i - 1];
    for (int v = size - 1; v >= 0; --v) ord_[--cntLen[slen[v]]] = v;   // 升序
    for (int idx = size - 1; idx >= 1; --idx) {
        int v = ord_[idx], l = slink[v];
        if (l >= 0 && maxEnd_[l] < maxEnd_[v]) maxEnd_[l] = maxEnd_[v];
    }

    // ---------- D[p] = s[p] 在 s[1..p] 中的出现次数，PS 为前缀和 ----------
    int cc[26] = {0};
    PS_[0] = 0;
    for (int p = 1; p <= n; ++p) {
        int c = s[p - 1] - 'a';
        ++cc[c];
        D_[p] = cc[c];
        PS_[p] = PS_[p - 1] + D_[p];
    }

    // ---------- 按状态聚合 ----------
    ll F = 0, H = 0;
    for (int v = 1; v < size; ++v) {
        int hi = slen[v], lo = slen[slink[v]] + 1;
        ll c = hi - lo + 1;
        ll sumL = (ll)(lo + hi) * c / 2;               // (lo+hi)*c 必为偶数
        F += c * (ll)(maxEnd_[v] + 1) - sumL;
        H += PS_[maxEnd_[v] - lo + 1] - PS_[maxEnd_[v] - hi];
    }

    ll ans = F + (ll)n - H + 1;
    printf("%lld\n", ans);
    return 0;
}
