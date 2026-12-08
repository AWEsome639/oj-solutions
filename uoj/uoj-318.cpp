// UOJ #318 【NOI2017】蔬菜
// 标准 IO（附件无 .h / grader.cpp）=> 必须有 main
//
// 做法：时光倒流 + 贪心 + 前缀和
//  令第 i 种菜中"在 d 天结束时变质"的那些单位具有截止日 d（可在第 1..d 天卖出）。
//  截止日 >= t 的单位数 A_i(t) = max(0, c_i-(t-1)*x_i)（x_i=0 时恒为 c_i）。
//  倒着从第 P 天推到第 1 天：第 t 天"回收到"所有截止日 >= t 的菜，每天挑当前
//  价值最大的 m 个单位卖掉（反悔不可能，因为越往前可用集合只增不减）。
//  由拟阵（transversal matroid）截断性质：只用 p 天的最优解 = 上述 P 天最优
//  卖掉的价值多重集里最大的 m*p 个，故排序后前缀和即可回答所有询问。
//
// 复杂度：O(P*(m+1)*log n + n log n)，P = max p_j，m ≤ 10（官方大样例 m=10）。

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <queue>
#include <algorithm>
#include <utility>

typedef long long ll;
typedef __int128 lll;

static const int MAXN = 100005;

static int n, k;
static ll m;
static ll a[MAXN], s[MAXN], c[MAXN], x[MAXN];
static int soldBonus[MAXN];
static ll soldNorm[MAXN];

static char *ibuf;
static size_t ipos, isize;

static void initIO(void) {
    ibuf = (char *)malloc(1 << 26);
    isize = fread(ibuf, 1, 1 << 26, stdin);
    ipos = 0;
}

static ll readInt(void) {
    while (ipos < isize && (ibuf[ipos] < '0' || ibuf[ipos] > '9') && ibuf[ipos] != '-') ipos++;
    if (ipos >= isize) return 0;
    int neg = 0;
    if (ibuf[ipos] == '-') { neg = 1; ipos++; }
    ll v = 0;
    while (ipos < isize && ibuf[ipos] >= '0' && ibuf[ipos] <= '9') {
        v = v * 10 + (ll)(ibuf[ipos] - '0');
        ipos++;
    }
    return neg ? -v : v;
}

// 截止日 >= t 的单位数
static inline ll Aval(int i, int t) {
    if (x[i] == 0) return c[i];
    ll d = (ll)(t - 1) * x[i];
    if (d >= c[i]) return 0;
    return c[i] - d;
}

typedef std::pair<ll, std::pair<int, int> > Node;  // (价值, (种类, 阶段)) 阶段1=首卖加成单位

static void printInt128(lll v) {
    if (v == 0) { putchar('0'); putchar('\n'); return; }
    char buf[64];
    int p = 0;
    while (v > 0) { buf[p++] = (char)('0' + (int)(v % 10)); v /= 10; }
    while (p > 0) putchar(buf[--p]);
    putchar('\n');
}

int main(void) {
    initIO();
    n = (int)readInt();
    m = readInt();
    k = (int)readInt();
    for (int i = 0; i < n; i++) {
        a[i] = readInt();
        s[i] = readInt();
        c[i] = readInt();
        x[i] = readInt();
    }
    std::vector<int> q(k);
    int P = 0;
    for (int i = 0; i < k; i++) {
        q[i] = (int)readInt();
        if (q[i] > P) P = q[i];
    }
    if (P < 1) P = 1;

    // 每种菜"开始有菜可卖"的最晚一天（倒序时第一次出现的那天）
    std::vector<std::vector<int> > bucket((size_t)P + 2);
    for (int i = 0; i < n; i++) {
        ll t;
        if (x[i] == 0) {
            t = P;
        } else {
            t = (c[i] + x[i] - 1) / x[i];  // ceil(c_i / x_i)
            if (t > P) t = P;
            if (t < 1) t = 1;
        }
        bucket[(size_t)t].push_back(i);
    }

    std::priority_queue<Node> pq;
    std::vector<int> pending;
    pending.reserve(1024);

    for (int t = P; t >= 1; t--) {
        const std::vector<int> &bk = bucket[(size_t)t];
        for (size_t j = 0; j < bk.size(); j++) {
            int i = bk[j];
            pq.push(Node(a[i] + s[i], std::make_pair(i, 1)));
        }
        for (size_t j = 0; j < pending.size(); j++) {
            int i = pending[j];
            ll av = Aval(i, t) - (ll)soldBonus[i] - soldNorm[i];
            if (av > 0) pq.push(Node(a[i], std::make_pair(i, 0)));
        }
        pending.clear();

        ll rem = m;
        while (rem > 0 && !pq.empty()) {
            Node nd = pq.top();
            pq.pop();
            int i = nd.second.first;
            int ph = nd.second.second;
            if (ph == 1) {
                // 首卖加成单位，截止日 = 该菜最晚变质日
                if (soldBonus[i]) continue;
                ll avAll = Aval(i, t);
                if (avAll - soldNorm[i] <= 0) continue;
                soldBonus[i] = 1;
                rem -= 1;
                ll av = avAll - 1 - soldNorm[i];
                if (av > 0) pq.push(Node(a[i], std::make_pair(i, 0)));
                else pending.push_back(i);  // 今天已无余量可卖，明天的"新菜"要靠重查补回堆
            } else {
                ll av = Aval(i, t) - (ll)soldBonus[i] - soldNorm[i];
                if (av <= 0) continue;
                ll take = av < rem ? av : rem;
                soldNorm[i] += take;
                rem -= take;
                if (av - take > 0) {
                    pq.push(Node(a[i], std::make_pair(i, 0)));
                } else {
                    pending.push_back(i);
                }
            }
        }
    }

    // 卖掉的价值多重集（(价值, 个数)），降序前缀和
    std::vector<std::pair<ll, ll> > items;
    items.reserve((size_t)2 * n);
    for (int i = 0; i < n; i++) {
        if (soldBonus[i]) items.push_back(std::make_pair(a[i] + s[i], 1LL));
        if (soldNorm[i] > 0) items.push_back(std::make_pair(a[i], soldNorm[i]));
    }
    std::sort(items.begin(), items.end(), std::greater<std::pair<ll, ll> >());

    int sz = (int)items.size();
    std::vector<ll> cntPre((size_t)sz + 1, 0);
    std::vector<lll> valPre((size_t)sz + 1, 0);
    for (int j = 0; j < sz; j++) {
        cntPre[j + 1] = cntPre[j] + items[j].second;
        valPre[j + 1] = valPre[j] + (lll)items[j].first * (lll)items[j].second;
    }

    std::vector<lll> answers(k);
    for (int qi = 0; qi < k; qi++) {
        ll X = m * (ll)q[qi];
        if (X <= 0) { answers[qi] = 0; continue; }
        if (X >= cntPre[sz]) { answers[qi] = valPre[sz]; continue; }
        int lo = 1, hi = sz;  // 找第一个 cntPre[j] > X
        while (lo < hi) {
            int mid = (lo + hi) >> 1;
            if (cntPre[mid] > X) hi = mid; else lo = mid + 1;
        }
        int j = lo;
        ll extra = X - cntPre[j - 1];
        answers[qi] = valPre[j - 1] + (lll)extra * (lll)items[j - 1].first;
    }
    for (int qi = 0; qi < k; qi++) printInt128(answers[qi]);
    return 0;
}
