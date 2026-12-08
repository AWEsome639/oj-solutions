// LOJ 2031 「SDOI2016」数字配对
// a_i/a_j 为质数 -> 质因子个数奇偶性翻转 => 二分图。
// 最大费用流（每次沿最长路增广），总价值 >= 0 约束下最大化配对数。
#include <cstdio>
#include <cstring>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;
typedef long long ll;

static const int MAXE = 200 * 200 * 2 + 401 * 2 + 10;
static int head[405], nxt[MAXE], to[MAXE], capArr[MAXE];
static ll costArr[MAXE], dist_[405];
static int pre_[405], preE[405], nE;
static bool inq[405];
static const ll INF = (ll)1 << 60;

static void addEdge(int u, int v, int cap, ll cost) {
    to[nE] = v; capArr[nE] = cap; costArr[nE] = cost; nxt[nE] = head[u]; head[u] = nE++;
    to[nE] = u; capArr[nE] = 0; costArr[nE] = -cost; nxt[nE] = head[v]; head[v] = nE++;
}

static bool isPrime(ll x) {
    if (x < 2) return false;
    for (ll d = 2; d * d <= x; d++)
        if (x % d == 0) return false;
    return true;
}
static int omega(ll x) {
    int c = 0;
    for (ll d = 2; d * d <= x; d++)
        while (x % d == 0) { x /= d; c++; }
    if (x > 1) c++;
    return c;
}

int main() {
    int n;
    scanf("%d", &n);
    vector<ll> a(n), c(n);
    vector<int> b(n);
    for (int i = 0; i < n; i++) scanf("%lld", &a[i]);
    for (int i = 0; i < n; i++) scanf("%d", &b[i]);
    for (int i = 0; i < n; i++) scanf("%lld", &c[i]);
    // 奇偶分组
    vector<int> L, R;
    for (int i = 0; i < n; i++) {
        if (omega(a[i]) % 2 == 0) L.push_back(i);
        else R.push_back(i);
    }
    int S = n, T = n + 1;
    memset(head, -1, sizeof(head));
    nE = 0;
    const int BIG = 1 << 29;
    for (int i : L) addEdge(S, i, b[i], 0);
    for (int i : R) addEdge(i, T, b[i], 0);
    for (int i : L)
        for (int j : R) {
            ll x = a[i], y = a[j];
            if (x > y) swap(x, y);
            if (y % x == 0 && isPrime(y / x)) addEdge(i, j, BIG, c[i] * c[j]);
        }
    ll totalVal = 0;
    ll pairs = 0;
    while (true) {
        for (int i = 0; i <= T; i++) { dist_[i] = -INF; pre_[i] = -1; inq[i] = false; }
        dist_[S] = 0;
        deque<int> q;
        q.push_back(S);
        inq[S] = true;
        while (!q.empty()) {
            int u = q.front(); q.pop_front();
            inq[u] = false;
            for (int e = head[u]; e != -1; e = nxt[e]) {
                if (capArr[e] <= 0) continue;
                int v = to[e];
                if (dist_[v] < dist_[u] + costArr[e]) {
                    dist_[v] = dist_[u] + costArr[e];
                    pre_[v] = u; preE[v] = e;
                    if (!inq[v]) {
                        inq[v] = true;
                        if (!q.empty() && dist_[v] > dist_[q.front()]) q.push_front(v);
                        else q.push_back(v);
                    }
                }
            }
        }
        if (dist_[T] == -INF) break;
        // 沿路最小容量
        int f = BIG;
        for (int v = T; v != S; v = pre_[v]) f = min(f, capArr[preE[v]]);
        ll gain = dist_[T];
        if (gain >= 0) {
            for (int v = T; v != S; v = pre_[v]) {
                capArr[preE[v]] -= f;
                capArr[preE[v] ^ 1] += f;
            }
            totalVal += gain * f;
            pairs += f;
        } else {
            // 只在不把总价值拉成负数的范围内尽量多做
            ll budget = totalVal / (-gain);  // totalVal >= 0
            int k = (int)min((ll)f, budget);
            if (k <= 0) break;
            for (int v = T; v != S; v = pre_[v]) {
                capArr[preE[v]] -= k;
                capArr[preE[v] ^ 1] += k;
            }
            totalVal += gain * k;
            pairs += k;
            break;
        }
    }
    printf("%lld\n", pairs);
    return 0;
}
