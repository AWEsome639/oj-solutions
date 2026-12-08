// NOI2007 Day2T3  追捕盗贼 (Vijos P1830)
//
// Frank (thief) is invisible and moves arbitrarily fast; he may be on any
// city or any road.  Officers stand on cities.  Per step:
//   L x   : air-drop an officer at city x   (catches Frank if he is at x)
//   B x   : recall an officer standing at x
//   M x y : walk an officer from x to y     (catches Frank if he is on x-y)
//
// Optimal number of officers: root the tree at r and let
//     g(v) = 1                                          if v is a leaf,
//     g(v) = max_c g(c) + [that max is attained >= 2x]
// (keep the remaining officers standing at v as a gate while child c is being
//  swept with g(c) officers; the unique deepest child is swept last, so v may
//  be emptied then).  S* = min over roots of g(root).
//
// Plan: drop g(r) officers on r, then run the DFS of that recursion; officers
// walk down into a child (sweeping the road) and back up.  T = S + 2*sum g(c)
// over all edges, and no B operations are needed.
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
using namespace std;

static const int MAXN = 100005;   // statement says N<=1000; headroom is free

int n;
vector<int> adj[MAXN];

int par_[MAXN], ord_[MAXN];
int g_[MAXN], ms_[MAXN];   // g value, "deepest child" (0 = none)
long long cost_;           // sum of g(child) over edges

static void compute(int root) {
	int cnt = 0;
	ord_[cnt++] = root;
	par_[root] = 0;
	for (int i = 0; i < cnt; i++) {
		int v = ord_[i];
		for (size_t k = 0; k < adj[v].size(); k++) {
			int w = adj[v][k];
			if (w != par_[v]) { par_[w] = v; ord_[cnt++] = w; }
		}
	}
	cost_ = 0;
	for (int i = cnt - 1; i >= 0; i--) {
		int v = ord_[i];
		int mx = 0, extra = 0, who = 0;
		for (size_t k = 0; k < adj[v].size(); k++) {
			int w = adj[v][k];
			if (par_[w] != v) continue;
			if (g_[w] > mx) { mx = g_[w]; extra = 0; who = w; }
			else if (g_[w] == mx) extra++;
		}
		g_[v] = mx + (extra > 0 ? 1 : 0);
		if (g_[v] == 0) g_[v] = 1;
		ms_[v] = who;
	}
	for (int i = 0; i < cnt; i++) {
		int v = ord_[i];
		for (size_t k = 0; k < adj[v].size(); k++) {
			int w = adj[v][k];
			if (par_[w] == v) cost_ += g_[w];
		}
	}
}

static string out;
static int rootId;

static void appInt(int v) {
	char t[12];
	int len = 0;
	if (v == 0) t[len++] = '0';
	while (v > 0) { t[len++] = (char)('0' + v % 10); v /= 10; }
	while (len > 0) out += t[--len];
}
static void emitL(int x) {
	out += 'L'; out += ' ';
	appInt(x);
	out += '\n';
}
static void emitM(int x, int y) {
	out += 'M'; out += ' ';
	appInt(x); out += ' '; appInt(y);
	out += '\n';
}

static void solve(int x, int fa) {
	for (size_t k = 0; k < adj[x].size(); k++) {
		int c = adj[x][k];
		if (c == fa || c == ms_[x]) continue;
		for (int i = 0; i < g_[c]; i++) emitM(x, c);
		solve(c, x);
	}
	if (ms_[x] != 0) {
		int c = ms_[x];
		for (int i = 0; i < g_[c]; i++) emitM(x, c);
		solve(c, x);
	}
	if (x != rootId) {
		for (int i = 0; i < g_[x]; i++) emitM(x, fa);
	}
}

int main() {
	if (scanf("%d", &n) != 1) return 0;
	for (int i = 0; i < n - 1; i++) {
		int x, y;
		if (scanf("%d %d", &x, &y) != 2) return 0;
		adj[x].push_back(y);
		adj[y].push_back(x);
	}

	int bestS = 0; long long bestT = 0, bestCost = 0;
	int bestRoot = 1;
	for (int r = 1; r <= n; r++) {
		compute(r);
		int S = g_[r];
		long long T = (long long)S + 2LL * cost_;
		if (bestS == 0 || S < bestS || (S == bestS && T < bestT)) {
			bestS = S; bestT = T; bestCost = cost_; bestRoot = r;
		}
	}
	rootId = bestRoot;
	compute(rootId);   // leave g_ / ms_ of the chosen rooting
	(void)bestCost;

	// build the plan
	out.reserve(64 + (size_t)(bestT + bestS) * 12);
	for (int i = 0; i < bestS; i++) emitL(rootId);
	solve(rootId, 0);

	// count emitted M lines
	long long cnt = 0;
	for (size_t i = 0; i < out.size(); i++) if (out[i] == '\n') cnt++;
	long long T = cnt;
	printf("%d\n%lld\n", bestS, T);
	fwrite(out.data(), 1, out.size(), stdout);
	return 0;
}
