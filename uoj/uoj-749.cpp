// UOJ #749 【UNR #6】稳健型选手
// 朴素解：每询问一次 O(m log m) 贪心。复杂度 O(sum m log m)。
// 覆盖子任务 1(n,q<=20) + 2(n,q<=500) + 3(n<=2e5,q=1) = 40 分。
//
// 推导（自己推，不抄题解）：
//  hehe 取剩余最小*编号*卡 => 区间内从左往右取。设 hehe 取的为 p_1<...<p_t (t=m/2 下取整)。
//  QAQ 先手，故 hehe 第 k 次取之前 QAQ 恰好取了 k 张。
//  卡片 p_k 被 hehe 取走 <=> 此刻 p_k 左侧全部卡已被取走；其中非 hehe 的 (p_k-1)-(k-1)=p_k-k 张必须由 QAQ 的 k 次出手覆盖
//  => p_k - k <= k => p_k <= 2k。
//  令 U=[1,2t]，S=hehe 集合，则 S ⊆ U, |S|=t, 且 |S∩[1,2k]|>=k  <==>  T=U\S 满足 |T|=t, |T∩[1,x]| <= ceil(x/2)。
//  这是前缀（层状）上界族 => 最大权基可贪心：x=1..2t 逐个 push，超过 cap=ceil(x/2) 就弹最小值。
//  QAQ 得分 = sum(T) + sum(a[l+2t .. r])（m 为奇数时会多出最右一张 a_r）。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static const int MAXN = 200000;

int n, q;
vector<ll> a;

// 硬闸：绝不静默 clamp，超限直接 abort 并打 stderr
static void fail(const char *msg) {
    fprintf(stderr, "FATAL: %s\n", msg);
    fflush(stderr);
    abort();
}

int main() {
    if (scanf("%d %d", &n, &q) != 2) fail("bad header");
    if (n < 1 || n > MAXN) fail("n out of range");
    if (q < 1 || q > MAXN) fail("q out of range");
    a.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        if (scanf("%lld", &a[i]) != 1) fail("bad a_i");
        if (a[i] < 1 || a[i] > 1000000000LL) fail("a_i out of range");
    }
    string out;
    out.reserve((size_t)q * 16);
    char buf[32];
    for (int qi = 0; qi < q; qi++) {
        int l, r;
        if (scanf("%d %d", &l, &r) != 2) fail("bad query");
        if (l < 1 || r > n || l > r) fail("bad query range");
        int m = r - l + 1;
        int t = m >> 1;
        int upto = l + 2 * t - 1;              // U = [l, l+2t-1]
        ll base = 0;
        for (int p = upto + 1; p <= r; p++) base += a[p];   // m 奇数时恰为 a_r
        priority_queue<ll, vector<ll>, greater<ll> > h;     // 小根堆存 T（QAQ 的牌）
        ll sum = 0;
        for (int x = 1; x <= 2 * t; x++) {
            ll v = a[l + x - 1];
            h.push(v); sum += v;
            int cap = (x + 1) >> 1;            // ceil(x/2)
            if ((int)h.size() > cap) { sum -= h.top(); h.pop(); }
        }
        snprintf(buf, sizeof buf, "%lld\n", base + sum);
        out += buf;
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
