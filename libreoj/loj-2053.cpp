// loj-2053 「HNOI2016」大数
// 题意：给出素数 P 和长度 N 的数字串 S，M 次询问：S[fr..to] 有多少个子串是 P 的倍数。
// 做法：
//   1) P == 2 或 5：子串 S[l..r] 能被 P 整除当且仅当 S[r] 是 P 的倍数。
//      询问 [fr,to] 的答案 = sum_{r=fr..to, P|digit[r]} (r - fr + 1)，
//      用“个数前缀和 + 下标和前缀和” O(1) 回答。
//   2) 否则 10 与 P 互质：令 suf[i] = (S[i..N] 作为整数) mod P（suf[N+1]=0），
//      S[l..r] ≡ (suf[l] - suf[r+1]) * 10^{-(N-r)} (mod P)，
//      故 P | S[l..r]  <=>  suf[l] == suf[r+1]。
//      询问 [fr,to] 变成：在区间 [fr, to+1] 里数“值相同的下标对 (i<j)”的个数。
//      用莫队维护“当前区间内相同值对数”：加入 x 时 ans += cnt[x]；删除 x 时 ans -= --cnt[x]。
//   复杂度：O(N sqrt(M))。
#include <cstdio>
#include <cstring>
#include <cmath>
#include <algorithm>
using namespace std;

static const int MAXN = 100005;

int N, M;
char S[MAXN];
int fr[MAXN], to[MAXN];
long long ansv[MAXN];

int Pval;

// ---------- P == 2 / 5 ----------
int dcnt[MAXN];       // 前缀：digit 能被 P 整除的个数
long long dsum[MAXN]; // 前缀：这些下标的和

void solveSpecial() {
    dcnt[0] = 0;
    dsum[0] = 0;
    for (int i = 1; i <= N; i++) {
        int d = S[i] - '0';
        bool div = (d % Pval == 0);
        dcnt[i] = dcnt[i - 1] + (div ? 1 : 0);
        dsum[i] = dsum[i - 1] + (div ? i : 0LL);
    }
    for (int i = 1; i <= M; i++) {
        int l = fr[i], r = to[i];
        int c = dcnt[r] - dcnt[l - 1];
        long long s = dsum[r] - dsum[l - 1];
        ansv[i] = s - (long long)(l - 1) * c;
    }
}

// ---------- 一般情况：后缀余数 + 莫队 ----------
int suf[MAXN];      // 按位置 1..N+1 的压缩值
int val[MAXN];      // 压缩 id
int cnt[MAXN];
int qL[MAXN], qR[MAXN], qid[MAXN];
int blockSize;

bool cmpQuery(int a, int b) {
    int ba = qL[a] / blockSize, bb = qL[b] / blockSize;
    if (ba != bb) return ba < bb;
    if (ba & 1) return qR[a] > qR[b];
    return qR[a] < qR[b];
}

void solveMo() {
    // 计算后缀余数：suf[i] = (S[i..N]) mod P
    static int raw[MAXN];
    raw[N + 1] = 0;
    long long pw = 1;
    for (int i = N; i >= 1; i--) {
        long long d = S[i] - '0';
        raw[i] = (int)((d * pw + raw[i + 1]) % Pval);
        pw = pw * 10 % Pval;
    }
    // 压缩
    static int tmp[MAXN];
    for (int i = 1; i <= N + 1; i++) tmp[i] = raw[i];
    sort(tmp + 1, tmp + N + 2);
    int uniq = (int)(unique(tmp + 1, tmp + N + 2) - (tmp + 1));
    for (int i = 1; i <= N + 1; i++)
        val[i] = (int)(lower_bound(tmp + 1, tmp + uniq + 1, raw[i]) - tmp);

    // 询问 [fr, to] -> [fr, to+1]，共 N+1 个位置
    for (int i = 1; i <= M; i++) {
        qL[i] = fr[i];
        qR[i] = to[i] + 1;
        qid[i] = i;
    }
    blockSize = (int)((N + 1) / sqrt((double)M));
    if (blockSize < 1) blockSize = 1;
    sort(qid + 1, qid + M + 1, cmpQuery);

    int curL = 1, curR = 0;
    long long cur = 0;
    for (int k = 1; k <= M; k++) {
        int id = qid[k];
        int L = qL[id], R = qR[id];
        while (curR < R) {
            int v = val[++curR];
            cur += cnt[v]++;
        }
        while (curL > L) {
            int v = val[--curL];
            cur += cnt[v]++;
        }
        while (curR > R) {
            int v = val[curR--];
            cur -= --cnt[v];
        }
        while (curL < L) {
            int v = val[curL++];
            cur -= --cnt[v];
        }
        ansv[id] = cur;
    }
}

int main() {
    if (scanf("%d", &Pval) != 1) return 0;
    scanf("%s", S + 1);
    N = (int)strlen(S + 1);
    scanf("%d", &M);
    for (int i = 1; i <= M; i++) scanf("%d %d", &fr[i], &to[i]);
    if (Pval == 2 || Pval == 5) {
        solveSpecial();
    } else {
        solveMo();
    }
    for (int i = 1; i <= M; i++) printf("%lld\n", ansv[i]);
    return 0;
}
