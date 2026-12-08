// LOJ-6035 「雅礼集训 2017 Day4」洗衣服
// 题意：l 件衣服、n 台洗衣机（第 i 台单件耗时 w_i）、m 台烘干机（第 i 台单件耗时 d_i），
//       每台机器同一时刻只能处理一件；洗完的衣服可以等待再烘干。
//       求全部衣服洗完并烘干的最短总时间。
// 做法：两种机器都化成「若干条等差数列的归并」：把每台机器的下一次完成时刻放进小根堆，
//       取出最小的 l 个即为「只考虑该道工序时，第 1..l 件的最早完成时刻」（贪心，交换论证）。
//       设洗衣完成 a[0..l-1]、烘干完成 b[0..l-1]（均升序）。答案是 max_i a[i] + b[l-1-i]：
//       时间轴上把烘干段整体翻转后，每台机器上「第几件」的对应关系不变，故这个配对是最优的。
#include <cstdio>
#include <queue>
#include <vector>
using namespace std;

typedef long long ll;
typedef pair<ll, int> P;   // (该机器下一次完成时刻, 机器编号)

static const int MAXN = 100005;
static const int MAXL = 1000005;
static int w[MAXN], d[MAXN];
static ll a[MAXL], b[MAXL];

int main() {
    int l, n, m;
    if (scanf("%d %d %d", &l, &n, &m) != 3) return 0;
    for (int i = 0; i < n; i++) scanf("%d", &w[i]);
    for (int i = 0; i < m; i++) scanf("%d", &d[i]);

    priority_queue<P, vector<P>, greater<P> > q;
    for (int i = 0; i < n; i++) q.push(P((ll)w[i], i));
    for (int k = 0; k < l; k++) {
        P cur = q.top(); q.pop();
        a[k] = cur.first;
        q.push(P(cur.first + w[cur.second], cur.second));
    }

    while (!q.empty()) q.pop();
    for (int i = 0; i < m; i++) q.push(P((ll)d[i], i));
    for (int k = 0; k < l; k++) {
        P cur = q.top(); q.pop();
        b[k] = cur.first;
        q.push(P(cur.first + d[cur.second], cur.second));
    }

    ll ans = 0;
    for (int i = 0; i < l; i++) {
        ll t = a[i] + b[l - 1 - i];
        if (t > ans) ans = t;
    }
    printf("%lld\n", ans);
    return 0;
}
