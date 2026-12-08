// UOJ #700 【候选队互测2022】可爱多的字符串
// 朴素版：按左端点 l 分组；同组内 fail/dep 只依赖前缀，KMP 一次算到 maxr_l，
// 再用前缀和 O(1) 回答该组全部询问。
// 复杂度 O( sum_l (maxr_l - l + 1) + m )，最坏 O(n^2)，必然通过 subtask 1 (n,m<=1e4)。
// 答案对 2^32 取模：全程 unsigned 累加，用 u64 中转后掩码。
#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 200005;
static char buf[MAXN];
static int fail_[MAXN], dep_[MAXN];
static unsigned int pref_[MAXN];
static unsigned int w_[MAXN];
static unsigned int ans_[MAXN];
static char S_[MAXN];

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    if (scanf("%s", buf + 1) != 1) return 0;
    memcpy(S_ + 1, buf + 1, (size_t)n);
    for (int i = 1; i <= n; i++) scanf("%u", &w_[i]);

    // 每个左端点的询问（数组链表，避免 vector 反复分配）
    static int head[MAXN], nxt[MAXN * 2], qr[MAXN * 2], qid[MAXN * 2];
    int ec = 0;
    for (int i = 0; i <= n; i++) head[i] = -1;
    for (int k = 0; k < m; k++) {
        int l, r;
        scanf("%d %d", &l, &r);
        qr[ec] = r; qid[ec] = k; nxt[ec] = head[l]; head[l] = ec++;
    }

    for (int l = 1; l <= n; l++) {
        if (head[l] < 0) continue;
        int maxr = 0;
        for (int e = head[l]; e >= 0; e = nxt[e]) if (qr[e] > maxr) maxr = qr[e];
        int L = maxr - l + 1;
        const char *T = S_ + l;             // T[0..L-1]

        fail_[0] = 0; dep_[0] = 1;
        pref_[0] = 0;
        pref_[1] = (unsigned int)((unsigned long long)w_[l] & 0xffffffffULL);
        for (int j = 1; j < L; j++) {
            int k = fail_[j - 1];
            char cj = T[j];
            while (k > 0 && cj != T[k]) k = fail_[k - 1];
            if (cj == T[k]) k++;
            fail_[j] = k;
            dep_[j] = (k > 0 ? dep_[k - 1] : 0) + 1;
            unsigned long long add = (unsigned long long)w_[l + j] * (unsigned int)dep_[j];
            pref_[j + 1] = (unsigned int)(((unsigned long long)pref_[j] + add) & 0xffffffffULL);
        }
        for (int e = head[l]; e >= 0; e = nxt[e])
            ans_[qid[e]] = pref_[qr[e] - l + 1];
    }
    for (int k = 0; k < m; k++) printf("%u\n", ans_[k]);
    return 0;
}
