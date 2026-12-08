// UOJ #426 【集训队作业2018】石像
// route: f(n)=d(n^3)^3, g=f*mu multiplicative, g(p^c)=81c^2-27c+9
//        answer = sum_d g(d) * R(floor(m/d))   [order-preserving map count]
//        洲阁筛 for prefix sums of g at S(m);  R(x)=sum_i A_i*C(x,i) via SOS-DP over ideals
#include <cstdio>
#include <cstring>
#include <cmath>
#include <cstdlib>

typedef unsigned int u32;
typedef long long ll;

static int n; static ll m; static int k;
static int ex[405], ey[405];

// ---------- graph / condensation ----------
static u32 reach[20], pre[20];
static int compOf[20];

// ---------- subset DP ----------
static int V, ALL;
static u32 *Darr, *Zarr;
static unsigned char *isIdealB;
static u32 A[24];
static u32 invod[24];

static u32 invodd(u32 a) { u32 x = a; for (int i = 0; i < 5; ++i) x *= 2u - a * x; return x; }

// ---------- sieve ----------
static const int MAXC = 200005;
static ll v_[MAXC];
static u32 g1[MAXC], f2[MAXC];
static int cnt, sq, pn, pr[10000];

static inline int ID(ll x) { return (int)(x <= sq ? x : (ll)cnt + 1 - m / x); }

static ll pnext;   /* smallest prime > sq */
static inline u32 sget(int id, int pid) {
	ll x = v_[id];
	if (pid < pn && x >= (ll)pr[pid] * pr[pid]) return f2[id];
	if (x < (pid < pn ? (ll)pr[pid] : pnext)) return 1u;
	return 1u + 63u * (g1[id] - 1u - (u32)pid);
}
static inline u32 gp(int c) { return 9u * (u32)((3ll * c - 1) * (3ll * c) + 1); }

static u32 poly(ll x) {
	u32 ret = 0, C = 1; int d = 0;
	for (int i = 1; i <= V; ++i) {
		ll t = x - i + 1;
		if (t <= 0) break;
		int b = __builtin_ctzll((unsigned long long)t); t >>= b;
		C *= (u32)t * invod[i];
		d += b - __builtin_ctz((unsigned)i);
		if (d < 32) ret += (u32)((A[i] * C) << d);
	}
	return ret;
}

int main() {
	if (scanf("%d %lld %d", &n, &m, &k) != 3) return 0;
	if (n < 1 || n > 20 || m < 1 || m > 10000000000LL || k < 0 || k > n * (n - 1)) abort();
	for (int i = 0; i < k; ++i) { if (scanf("%d %d", &ex[i], &ey[i]) != 2) return 0; --ex[i]; --ey[i]; }

	// transitive closure (reflexive)
	for (int u = 0; u < n; ++u) reach[u] = 1u << u;
	for (int i = 0; i < k; ++i) reach[ex[i]] |= 1u << ey[i];
	for (int it = 0; it < n; ++it)
		for (int u = 0; u < n; ++u) {
			u32 t = reach[u], s = 0;
			while (t) { int b = __builtin_ctz(t); t &= t - 1; s |= reach[b]; }
			reach[u] |= s;
		}
	// SCC = mutual reachability
	memset(compOf, -1, sizeof compOf);
	V = 0;
	for (int u = 0; u < n; ++u) if (compOf[u] < 0) {
		for (int w = 0; w < n; ++w)
			if (compOf[w] < 0 && (reach[u] >> w & 1) && (reach[w] >> u & 1)) compOf[w] = V;
		++V;
	}
	// condensation edges (direct), then closure on comps
	u32 creach[20]; memset(creach, 0, sizeof creach);
	for (int c = 0; c < V; ++c) creach[c] = 1u << c;
	for (int i = 0; i < k; ++i) { int a = compOf[ex[i]], b = compOf[ey[i]]; if (a != b) creach[a] |= 1u << b; }
	for (int it = 0; it < V; ++it)
		for (int c = 0; c < V; ++c) {
			u32 t = creach[c], s = 0;
			while (t) { int b = __builtin_ctz(t); t &= t - 1; s |= creach[b]; }
			creach[c] |= s;
		}
	for (int c = 0; c < V; ++c) pre[c] = 0;
	for (int c = 0; c < V; ++c) for (int w = 0; w < V; ++w) if (creach[c] >> w & 1) pre[w] |= 1u << c;

	// A[i] = # surjective order-preserving maps onto [i]
	ALL = (1 << V) - 1;
	size_t sz = (size_t)1 << V;
	Darr = (u32*)malloc(sz * 4); Zarr = (u32*)malloc(sz * 4);
	u32 *clos = (u32*)malloc(sz * 4);
	isIdealB = (unsigned char*)malloc(sz);
	memset(Darr, 0, sz * 4); Darr[0] = 1;
	isIdealB[0] = 1; clos[0] = 0;
	for (size_t S = 1; S < sz; ++S) {
		int b = __builtin_ctzll((unsigned long long)S);
		clos[S] = clos[S & (S - 1)] | pre[b];
		isIdealB[S] = (unsigned char)(clos[S] == (u32)S);
	}
	free(clos);
	for (int i = 1; i <= V; ++i) {
		memcpy(Zarr, Darr, sz * 4);
		for (int b = 0; b < V; ++b) {
			u32 bit = 1u << b;
			for (size_t S = 0; S < sz; ++S) if (S & bit) Zarr[S] += Zarr[S ^ bit];
		}
		for (size_t S = 0; S < sz; ++S)
			Darr[S] = isIdealB[S] ? (u32)(Zarr[S] - Darr[S]) : 0u;
		A[i] = Darr[ALL];
	}
	invod[1] = 1;
	for (int i = 2; i <= V; ++i) invod[i] = invodd((u32)(i >> __builtin_ctz((unsigned)i)));

	// ---- 洲阁筛 for prefix sums of g ----
	sq = (int)sqrtl((long double)m);
	while ((ll)(sq + 1) * (sq + 1) <= m) ++sq;
	while (sq > 1 && (ll)sq * sq > m) --sq;
	cnt = 2 * sq - ((ll)sq * (sq + 1) > m ? 1 : 0);
	for (int i = 1; i <= sq; ++i) v_[i] = i;
	for (int i = 1; i <= sq; ++i) v_[cnt - i + 1] = m / i;
	pn = 0;
	{
		static unsigned char sv[100005];
		memset(sv, 0, sizeof sv);
		for (int i = 2; i <= sq; ++i) if (!sv[i]) { pr[pn++] = i; for (ll j = (ll)i * i; j <= sq; j += i) sv[j] = 1; }
	}
	{	/* next prime strictly greater than sq */
		ll q = (ll)sq + 1;
		for (;; ++q) {
			bool ok = true;
			for (int t = 0; t < pn && (ll)pr[t] * pr[t] <= q; ++t) if (q % pr[t] == 0) { ok = false; break; }
			if (ok) break;
		}
		pnext = q;
	}
	for (int j = 1; j <= cnt; ++j) g1[j] = (u32)v_[j];
	for (int pid = 0; pid < pn; ++pid) {
		ll p = pr[pid];
		for (int j = cnt; j >= 1; --j) {
			if (v_[j] < p * p) break;
			g1[j] -= g1[ID(v_[j] / p)] - g1[p - 1];
		}
	}
	memset(f2, 0, sizeof(u32) * (cnt + 1));
	for (int i = pn - 1; i >= 0; --i) {
		ll p = pr[i];
		for (int j = cnt; j >= 1; --j) {
			if (v_[j] < p * p) break;
			u32 s = sget(j, i + 1);
			ll K = v_[j] / p; int c = 1;
			while (K) { s += gp(c) * sget(ID(K), i + 1); K /= p; ++c; }
			f2[j] = s;
		}
	}
	for (int j = 1; j <= cnt; ++j) if (v_[j] < 4) f2[j] = 1u + 63u * (u32)(v_[j] - 1);

	u32 ans = 0;
	for (int i = 1; i <= cnt; ++i) ans += (f2[i] - f2[i - 1]) * poly(v_[cnt + 1 - i]);
	printf("%u\n", ans);
	return 0;
}
