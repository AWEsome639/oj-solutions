// UOJ #480 【NOI2019】序列
// 做法：模拟费用流（@_rqy 贪心），五个大根堆，O(n log n)
// 形态：标准 IO（附件只有 sequence1~3.in/.ans，无 xxx.h / grader.cpp）→ 必须有 main
#include <cstdio>
#include <cstring>
#include <algorithm>
#include <queue>
#include <vector>

using namespace std;
typedef long long ll;

static const int MAXN = 1000005;

static int A[MAXN], B[MAXN];
static int st_[MAXN];      // bit0: 被选入 c(A序列)  bit1: 被选入 d(B序列)
static int ids[MAXN];

struct Nd {
    ll v;
    int id;
};
static inline bool operator<(const Nd &x, const Nd &y) { return x.v < y.v; }

static char ibuf[1 << 20];
static int ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return ibuf[ipos++];
}
static inline int rd() {
    int c = gc();
    while (c != -1 && c != '-' && (c < '0' || c > '9')) c = gc();
    if (c == -1) return 0;
    int sg = 1;
    if (c == '-') { sg = -1; c = gc(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x * sg;
}

int main() {
    int T = rd();
    while (T-- > 0) {
        int n = rd(), K = rd(), L = rd();
        for (int i = 0; i < n; ++i) A[i] = rd();
        for (int i = 0; i < n; ++i) B[i] = rd();

        memset(st_, 0, sizeof(int) * (size_t)n);
        ll ans = 0;
        const int t = K - L;   // 自由流容量

        // 先把自由流 K-L 灌满：A 侧取 a 最大的 K-L 个，B 侧取 b 最大的 K-L 个
        for (int i = 0; i < n; ++i) ids[i] = i;
        if (t > 0) {
            sort(ids, ids + n, [](int x, int y) { return A[x] > A[y]; });
            for (int i = 0; i < t; ++i) { st_[ids[i]] |= 1; ans += A[ids[i]]; }
            sort(ids, ids + n, [](int x, int y) { return B[x] > B[y]; });
            for (int i = 0; i < t; ++i) { st_[ids[i]] |= 2; ans += B[ids[i]]; }
        }

        priority_queue<Nd> HA, HB, HAB, FA, FB;
        int now = 0;   // 剩余可用的自由流（CD 弧）流量
        for (int i = 0; i < n; ++i) {
            int s = st_[i];
            Nd nd;
            if (s == 0) {
                nd.id = i; nd.v = A[i]; HA.push(nd);
                nd.v = B[i]; HB.push(nd);
                nd.v = (ll)A[i] + B[i]; HAB.push(nd);
            } else if (s == 1) {
                nd.id = i; nd.v = B[i]; HB.push(nd); FB.push(nd);
            } else if (s == 2) {
                nd.id = i; nd.v = A[i]; HA.push(nd); FA.push(nd);
            } else {
                ++now;
            }
        }

        for (int it = 0; it < L; ++it) {
            // 惰性清理
            while (!HA.empty() && (st_[HA.top().id] & 1)) HA.pop();
            while (!HB.empty() && (st_[HB.top().id] & 2)) HB.pop();
            while (!HAB.empty() && st_[HAB.top().id] != 0) HAB.pop();
            while (!FA.empty() && st_[FA.top().id] != 2) FA.pop();
            while (!FB.empty() && st_[FB.top().id] != 1) FB.pop();

            int i, j;
            if (now > 0) {
                // 用一格自由流：A 侧未选的最大 a，B 侧未选的最大 b
                --now;
                i = HA.top().id;
                j = HB.top().id;
                ans += (ll)A[i] + B[j];
                st_[i] |= 1;
                st_[j] |= 2;
                Nd nd;
                if (st_[i] != 3) { nd.id = i; nd.v = B[i]; FB.push(nd); }
                if (st_[j] != 3) { nd.id = j; nd.v = A[j]; FA.push(nd); }
                if (i == j) ++now;
                else {
                    if (st_[i] == 3) ++now;
                    if (st_[j] == 3) ++now;
                }
                continue;
            }

            ll v1 = 0, v2 = 0, v3 = 0;
            int c1 = 0, c2 = 0;
            if (!FB.empty()) {          // 给已选 A 的补一个 B，再补一个未选的 A
                i = HA.top().id; j = FB.top().id;
                v1 = (ll)A[i] + B[j];
                c1 = (st_[i] != 2) ? 1 : 0;
            }
            if (!FA.empty()) {          // 给已选 B 的补一个 A，再补一个未选的 B
                i = FA.top().id; j = HB.top().id;
                v2 = (ll)A[i] + B[j];
                c2 = (st_[j] != 3) ? 1 : 0;
            }
            if (!HAB.empty()) {         // 直接新起一对 A+B
                i = HAB.top().id;
                v3 = (ll)A[i] + B[i];
            }

            ll vmx = v1;
            if (v2 > vmx) vmx = v2;
            if (v3 > vmx) vmx = v3;
            ans += vmx;
            Nd nd;

            if (v1 == v2 && v1 == vmx) {
                if (c1 >= c2) {
                    i = HA.top().id; j = FB.top().id;
                    st_[i] |= 1; st_[j] |= 2;
                    if (st_[i] != 3) { nd.id = i; nd.v = B[i]; FB.push(nd); }
                    else ++now;
                } else {
                    i = FA.top().id; j = HB.top().id;
                    st_[i] |= 1; st_[j] |= 2;
                    if (st_[j] != 3) { nd.id = j; nd.v = A[j]; FA.push(nd); }
                    else ++now;
                }
                continue;
            }
            if (v1 == vmx) {
                i = HA.top().id; j = FB.top().id;
                st_[i] |= 1; st_[j] |= 2;
                if (st_[i] != 3) { nd.id = i; nd.v = B[i]; FB.push(nd); }
                else ++now;
                continue;
            }
            if (v2 == vmx) {
                i = FA.top().id; j = HB.top().id;
                st_[i] |= 1; st_[j] |= 2;
                if (st_[j] != 3) { nd.id = j; nd.v = A[j]; FA.push(nd); }
                else ++now;
                continue;
            }
            // v3 == vmx
            i = HAB.top().id;
            HAB.pop();
            st_[i] = 3;
        }

        printf("%lld\n", ans);
    }
    return 0;
}
