// LOJ 2082 「JSOI2016」炸弹攻击 2
// 计数：对每个发射源 S 单独统计。对塔对 {A,B}，线段 SD 与 AB 相交 <=>
// 从 S 看，D 的方向落在 A、B 张成的角锥内（角锥宽度 < pi，由 orient(S,A,B) 定方向）。
// 于是把塔与敌人按极角排序后，对每个塔 i 用双指针取逆时针张角 < pi 的塔 j，
// 前缀和 O(1) 累加区间内的敌人数。总复杂度 O(S*(T+D) log(T+D))。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;

struct Pt { ll x, y; };

static inline int halfPlane(const Pt& a) {
    return (a.y > 0 || (a.y == 0 && a.x > 0)) ? 0 : 1;
}
static inline int crossSign(const Pt& a, const Pt& b) {
    __int128 c = (__int128)a.x * b.y - (__int128)a.y * b.x;
    return c > 0 ? 1 : (c < 0 ? -1 : 0);
}

struct Item { Pt v; int type; }; // 0 tower, 1 enemy

int main() {
    int D, S, T;
    if (scanf("%d", &D) != 1) return 0;
    vector<Pt> en(D);
    for (int i = 0; i < D; i++) { long long a, b; scanf("%lld %lld", &a, &b); en[i] = {a, b}; }
    scanf("%d", &S);
    vector<Pt> src(S);
    for (int i = 0; i < S; i++) { long long a, b; scanf("%lld %lld", &a, &b); src[i] = {a, b}; }
    scanf("%d", &T);
    vector<Pt> tw(T);
    for (int i = 0; i < T; i++) { long long a, b; scanf("%lld %lld", &a, &b); tw[i] = {a, b}; }

    ll ans = 0;
    vector<Item> it;
    it.reserve(T + D);
    for (int si = 0; si < S; si++) {
        it.clear();
        const Pt& s = src[si];
        for (int i = 0; i < T; i++) it.push_back({ {tw[i].x - s.x, tw[i].y - s.y}, 0 });
        for (int i = 0; i < D; i++) it.push_back({ {en[i].x - s.x, en[i].y - s.y}, 1 });
        sort(it.begin(), it.end(), [](const Item& a, const Item& b) {
            int ha = halfPlane(a.v), hb = halfPlane(b.v);
            if (ha != hb) return ha < hb;
            return crossSign(a.v, b.v) > 0;
        });
        int m = (int)it.size();
        // doubled arrays
        vector<Item> a(2 * m);
        for (int i = 0; i < 2 * m; i++) a[i] = it[i % m];
        vector<int> prefD(2 * m + 1, 0);
        for (int i = 0; i < 2 * m; i++) prefD[i + 1] = prefD[i] + (a[i].type == 1);
        vector<int> twcnt(2 * m + 1, 0);
        vector<ll> twsum(2 * m + 1, 0);
        for (int i = 0; i < 2 * m; i++) {
            twcnt[i + 1] = twcnt[i] + (a[i].type == 0);
            twsum[i + 1] = twsum[i] + (a[i].type == 0 ? (ll)prefD[i] : 0LL);
        }
        int jmax = 0;
        for (int i = 0; i < m; i++) {
            if (a[i].type != 0) continue;
            if (jmax < i + 1) jmax = i + 1;
            while (jmax < i + m && crossSign(a[i].v, a[jmax % m].v) > 0) jmax++;
            int hi = jmax - 1;
            if (hi <= i) continue;
            ll sumPref = twsum[hi + 1] - twsum[i + 1];
            int cntTw = twcnt[hi + 1] - twcnt[i + 1];
            ans += sumPref - (ll)cntTw * prefD[i + 1];
        }
    }
    printf("%lld\n", ans);
    return 0;
}
