// LOJ-138 类欧几里得算法
// 求 sum_{x=0}^{n} x^{k1} * floor((a x + b)/c)^{k2} mod 1e9+7。
// T <= 1000，n,a,c <= 1e9，0 <= b <= 1e9，k1+k2 <= 10。
//
// 做法：万能欧几里得（universal Euclidean algorithm）。
//   把 x=1..N 每一步写成 "R  U^{d_x}" 的连乘，其中 d_x = y(x)-y(x-1)，y(x)=floor((a x+b)/c)。
//   元素取 (dx, dy, S[i][j]) 三元组：dx/dy 是这一段里 R/U 的个数，
//   S[i][j] = 该段内所有“标记点”的 x^i y^j 之和（x,y 相对该段起点的全局坐标）。
//   R 上挂标记（标记点就是它末尾那个位置），U 不挂。
//   合并：S = A.S + Σ_{p<=i,q<=j} C(i,p)C(j,q) A.dx^{i-p} A.dy^{j-q} B.S[p][q]。
//   递归（a>=c 时把 U^{a/c} 折进 R；a<c 时按“转置”把 (a,c) 换成 (c mod a, a)，同时对调 R/U）。
//   最后把标记点 (x, y(x-1)) 用二项式还原成 sum_{t=0}^{n} t^{k1} y(t)^{k2}。
#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;

typedef long long ll;
static const int MOD = 1000000007;
static const int MAXK = 11;

static int K1, K2;
static ll Cbin[MAXK][MAXK];

struct Node {
    ll dx, dy;
    ll s[MAXK][MAXK];
};

static Node identNode() {
    Node a;
    a.dx = a.dy = 0;
    memset(a.s, 0, sizeof(a.s));
    return a;
}

static Node mulNode(const Node& A, const Node& B) {
    Node C;
    C.dx = A.dx + B.dx;
    C.dy = A.dy + B.dy;
    ll px[MAXK], py[MAXK];
    ll ax = A.dx % MOD, ay = A.dy % MOD;
    px[0] = 1; for (int i = 1; i <= K1; i++) px[i] = px[i - 1] * ax % MOD;
    py[0] = 1; for (int j = 1; j <= K2; j++) py[j] = py[j - 1] * ay % MOD;
    for (int i = 0; i <= K1; i++) {
        for (int j = 0; j <= K2; j++) {
            ll sum = A.s[i][j];
            for (int p = 0; p <= i; p++) {
                for (int q = 0; q <= j; q++) {
                    ll b = B.s[p][q];
                    if (!b) continue;
                    ll t = Cbin[i][p] * Cbin[j][q] % MOD;
                    t = t * px[i - p] % MOD;
                    t = t * py[j - q] % MOD;
                    t = t * b % MOD;
                    sum += t;
                }
            }
            C.s[i][j] = sum % MOD;
        }
    }
    return C;
}

static bool isPureAxis(const Node& a) {
    // 没有标记点、只沿一个方向走的元素（U^k / R^k），幂可以 O(1)
    if (a.dx != 0 && a.dy != 0) return false;
    for (int i = 0; i <= K1; i++)
        for (int j = 0; j <= K2; j++)
            if (a.s[i][j]) return false;
    return true;
}

static Node powerNode(const Node& a, ll e) {
    if (e <= 0) return identNode();
    if (e == 1) return a;
    if (isPureAxis(a)) {
        Node r = identNode();
        r.dx = a.dx * e;
        r.dy = a.dy * e;
        return r;
    }
    Node r = identNode();
    Node base = a;
    while (e > 0) {
        if (e & 1) r = mulNode(r, base);
        e >>= 1;
        if (e) base = mulNode(base, base);
    }
    return r;
}

static Node solve(ll n, ll a, ll b, ll c, const Node& R, const Node& U) {
    if (n <= 0) return identNode();
    b %= c; if (b < 0) b += c;
    if (a >= c) {
        ll q = a / c;
        Node R2 = mulNode(R, powerNode(U, q));
        return solve(n, a - q * c, b, c, R2, U);
    }
    if (a == 0) return powerNode(R, n);
    ll m = (a * n + b) / c;               // 总 U 数
    if (m <= 0) return powerNode(R, n);
    ll c1 = (c - b + a - 1) / a;          // 最小 x>=1 使 y(x)>=1
    ll cm = (c * m - b + a - 1) / a;      // 最小 x 使 y(x)>=m
    Node res = powerNode(R, c1);
    if (m - 1 > 0) {
        Node mid = solve(m - 1, c, c - b - 1, a, U, R);   // 转置后子问题（R/U 对调）
        res = mulNode(res, mid);
    }
    res = mulNode(res, U);
    ll tail = n - cm;
    if (tail > 0) res = mulNode(res, powerNode(R, tail));
    return res;
}

int main() {
    for (int i = 0; i < MAXK; i++) {
        Cbin[i][0] = Cbin[i][i] = 1;
        for (int j = 1; j < i; j++) Cbin[i][j] = (Cbin[i - 1][j - 1] + Cbin[i - 1][j]) % MOD;
    }
    ll inv2 = (MOD + 1) / 2;
    (void)inv2;

    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        ll n, a, b, c, k1, k2;
        if (scanf("%lld %lld %lld %lld %lld %lld", &n, &a, &b, &c, &k1, &k2) != 6) break;
        K1 = (int)k1; K2 = (int)k2;

        ll y0 = b / c;            // y(x) = y0 + z(x)
        ll bb = b % c;

        Node R = identNode();
        R.dx = 1;
        for (int i = 0; i <= K1; i++) R.s[i][0] = 1;     // 标记点在相对坐标 (1,0)
        Node U = identNode();
        U.dy = 1;

        ll N = n + 1;
        Node W = solve(N, a, bb, c, R, U);
        // W.s[i][j] = sum_{x=1}^{N} x^i z(x-1)^j = sum_{t=0}^{n} (t+1)^i z(t)^j

        ll ans = 0;
        for (int j = 0; j <= K2; j++) {
            ll Aj = 0;
            for (int i = 0; i <= K1; i++) {
                ll coef = Cbin[K1][i];
                if ((K1 - i) & 1) coef = (MOD - coef) % MOD;   // (-1)^{K1-i}
                Aj = (Aj + coef * W.s[i][j]) % MOD;
            }
            // 乘 C(k2,j) * y0^{k2-j}
            ll cy = 1;
            ll yy = y0 % MOD;
            for (int t = 0; t < K2 - j; t++) cy = cy * yy % MOD;
            ll term = Cbin[K2][j] * cy % MOD * Aj % MOD;
            ans = (ans + term) % MOD;
        }
        printf("%lld\n", ans);
    }
    return 0;
}
